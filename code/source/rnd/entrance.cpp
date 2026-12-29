#include "rnd/entrance.h"

#if defined ENABLE_DEBUG || defined DEBUG_PRINT
#include "common/debug.h"
#endif

namespace rnd {
  static constexpr u16 GENERIC_GROTTO = 0x1440;
  static constexpr u16 CLOCK_TOWER_DOOR = 0xC010;
  static constexpr u16 CLOCK_TOWER_EXIT = 0xD800;

  static bool enteredClockTowerByDoor = false;

  extern "C" {
  EntranceOverride rEntranceOverrides[ENTRANCE_OVERRIDES_MAX_COUNT] = {0};
  GrottoOverride rGrottoOverrides[GROTTO_OVERRIDES_MAX_COUNT] = {0};
  GrottoReturn rGrottoReturns[GROTTO_RETURNS_COUNT] = {0};
  EntranceTracker gEntranceTracker = {0};
  u16 rBlueWarpOverrides[BLUE_WARP_OVERRIDES_COUNT] = {0};

  void Entrance_Init(void) {
#if ENTRANCE_TEST == 1
    // Hard-coded test for the plumbing (make entrance_test=1):
    // Woodfall -> Woodfall Temple door leads to Snowhead Temple,
    // Snowhead Temple's exit leads back out to Woodfall.
    rEntranceOverrides[0] = {0x3000, 0x3C00, 0, 0};
    rEntranceOverrides[1] = {0xB210, 0x8610, 0, 0};
#elif ENTRANCE_TEST == 2
    // Small scenes (make entrance_test=2):
    // South Clock Town -> North Clock Town leads to Laundry Pool,
    // Laundry Pool -> South Clock Town leads out to North Clock Town.
    rEntranceOverrides[0] = {0xD620, 0xDA00, 0, 0};
    rEntranceOverrides[1] = {0xD860, 0xD840, 0, 0};
#endif
  }

  static bool Entrance_IsListEnd(const EntranceOverride& entry) {
    return entry.index == 0 && entry.override == 0;
  }

  static bool Entrance_SetGrottoReturn(u16 exit) {
    for (const GrottoReturn& entry : rGrottoReturns) {
      if (entry.exit == 0 || entry.exit != exit)
        continue;

      game::RespawnData& grottoReturn = game::GetCommonData().sub13s[3];
      grottoReturn = {};
      grottoReturn.pos.x = entry.pos[0];
      grottoReturn.pos.y = entry.pos[1];
      grottoReturn.pos.z = entry.pos[2];
      grottoReturn.yaw = entry.yaw;
      grottoReturn.player_params = 0x4FF;
      grottoReturn.entrance_index = entry.entrance;
      grottoReturn.room_index = entry.room;
      SaveFile_SetEntranceDiscovered(entry.trackerRow);
      return true;
    }
    return false;
  }

  u16 Entrance_OverrideNextIndex(u16 nextEntranceIndex) {
    // 0xFFFF (respawn) and 0xFE00+ (indirect exit codes) are resolved by the game later.
    if (nextEntranceIndex >= 0xFE00)
      return nextEntranceIndex;

    const u16 base = nextEntranceIndex & 0xFFF0;
    if (GetContext().gctx->scene == game::SceneId::Grottos && Entrance_SetGrottoReturn(base))
      return 0xFFFF;

    // Song of Time and new cycles also lead here, and have to stay in South Clock Town. So does
    // leaving the tower after waking up inside it.
    if (base == CLOCK_TOWER_EXIT &&
        (GetContext().gctx->scene != game::SceneId::ClockTowerInterior || !enteredClockTowerByDoor))
      return nextEntranceIndex;

    for (u32 i = 0; i < ENTRANCE_OVERRIDES_MAX_COUNT; i++) {
      const EntranceOverride& entry = rEntranceOverrides[i];
      if (Entrance_IsListEnd(entry))
        break;
      if (entry.index != base)
        continue;

      SaveFile_SetEntranceDiscovered(entry.trackerRow);
      u16 replacement = entry.override;
      enteredClockTowerByDoor = replacement == CLOCK_TOWER_DOOR;
      if ((replacement >> 9) == (nextEntranceIndex >> 9))
        replacement |= nextEntranceIndex & 0xF;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
      rnd::util::Print("%s: %#06x -> %#06x\n", __func__, nextEntranceIndex, replacement);
#endif
      return replacement;
    }
    return nextEntranceIndex;
  }

  static const GrottoOverride* Entrance_FindGrotto(u16 entrance, u8 data) {
    for (const GrottoOverride& entry : rGrottoOverrides) {
      if (entry.entrance == 0)
        break;
      // The upper bits of a generic grotto only pick the vanilla item, and vary with the day.
      const u8 mask = entrance == GENERIC_GROTTO ? 0x1F : 0xFF;
      if (entry.entrance == entrance && (entry.data & mask) == (data & mask))
        return &entry;
    }
    return nullptr;
  }

  void Entrance_OverrideGrotto(game::act::Actor* hole, game::GlobalContext* gctx) {
    // These holes take their destination from the scene's exit list, such as the Deku Playground's.
    const bool isSceneExit = (hole->params & 0x300) == 0x300;
    const u16 entrance = gctx->next_entrance;
    const GrottoOverride* grotto = Entrance_FindGrotto(entrance, isSceneExit ? 0 : hole->params & 0xFF);
    if (grotto == nullptr) {
      if (isSceneExit)
        gctx->next_entrance = Entrance_OverrideNextIndex(entrance);
      return;
    }

    game::RespawnData& returnPoint = game::GetCommonData().sub13s[3];
    if (isSceneExit) {
      // Sets sub13 respawn points.
      util::GetPointer<void(game::GlobalContext*, int, int)>(0x226EA8)(gctx, 3, 0x4FF);
      returnPoint.pos = hole->pos.pos;
      returnPoint.yaw = hole->initial_pos.rot.y;
    }
    returnPoint.data = grotto->overrideData;
    gctx->next_entrance = grotto->override;
    SaveFile_SetEntranceDiscovered(grotto->trackerRow);
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
    rnd::util::Print("%s: %#06x -> %#06x\n", __func__, entrance, gctx->next_entrance);
#endif
  }

  static bool Entrance_CanArriveOnEpona(u16 entrance) {
    switch (entrance & 0xFFF0) {
    // Termina Field
    case 0x5410:
    case 0x5420:
    case 0x5430:
    case 0x5440:
    case 0x5450:
    // Road to Southern Swamp and Southern Swamp
    case 0x7A00:
    case 0x7A10:
    case 0x8400:
    case 0x0C00:
    // Path to Mountain Village
    case 0x3200:
    // Great Bay Coast and Zora Cape
    case 0x6800:
    case 0x6810:
    case 0x6A00:
    // Road to Ikana
    case 0xA000:
    // Milk Road, Romani Ranch and Gorman Track
    case 0x3E00:
    case 0x3E10:
    case 0x3E20:
    case 0x3E30:
    case 0x3E50:
    case 0x3E60:
    case 0x6400:
    case 0xCE00:
    case 0xCE10:
    case 0xCE20:
    case 0xCE30:
    case 0xCE40:
    case 0xCE50:
      return true;
    default:
      return false;
    }
  }

  // The game puts Link back on Epona in any scene, even those that don't support her.
  s32 Entrance_KeepRidingEpona(s32 isRiding) {
    if (isRiding == 0 || Entrance_IsListEnd(rEntranceOverrides[0]) ||
        Entrance_CanArriveOnEpona(game::GetCommonData().sub1.entrance))
      return isRiding;

    s32& gHorseIsMounted = *util::GetPointer<s32>(0x68853C);
    gHorseIsMounted = 0;
    return 0;
  }

  static s32 Entrance_GetBossIndex(game::SceneId scene) {
    switch (scene) {
    case game::SceneId::GohtLair:
      return 1;
    case game::SceneId::TwinmoldLair:
      return 2;
    case game::SceneId::GyorgLair:
      return 3;
    default:
      return -1;
    }
  }

  void Entrance_OverrideBlueWarp(void) {
    game::GlobalContext* gctx = GetContext().gctx;
    const s32 boss = Entrance_GetBossIndex(gctx->scene);
    if (boss < 0 || rBlueWarpOverrides[boss] == 0 || gctx->next_entrance == 0xCC00)
      return;

    gctx->next_entrance = rBlueWarpOverrides[boss];
    // The vanilla destination may have queued its region's clear cutscene.
    game::GetCommonData().next_cutscene_index = 0xFFEF;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
    rnd::util::Print("%s: boss %d warp -> %#06x\n", __func__, boss, gctx->next_entrance);
#endif
  }

  s32 Entrance_OverrideGiantsChamberExit(s32 lairScene) {
    const game::SceneId lair = (game::SceneId)lairScene;
    const s32 boss = Entrance_GetBossIndex(lair);
    if (boss < 0 || rBlueWarpOverrides[boss] == 0)
      return lairScene;

    game::GlobalContext* gctx = GetContext().gctx;
    game::CommonData& cdata = game::GetCommonData();
    if (lair == game::SceneId::GohtLair)
      cdata.save.week_event_reg_33.WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE = 1;
    else if (lair == game::SceneId::TwinmoldLair)
      cdata.save.week_event_reg_52.WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE = 1;
    else if (lair == game::SceneId::GyorgLair)
      cdata.save.week_event_reg_55.WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE = 1;

    gctx->next_entrance = rBlueWarpOverrides[boss];
    cdata.next_cutscene_index = 0;
    gctx->field_C529_one_to_clear_input = 0x14;
    gctx->transitionType = 3;
    gctx->field_C535 = 0;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
    rnd::util::Print("%s: boss %d warp -> %#06x\n", __func__, boss, gctx->next_entrance);
#endif
    return 0;
  }

  void Entrance_EnteredLocation(u16 sceneNum) {
    auto* gctx = rnd::GetContext().gctx;
    if (!gctx || gctx->type != game::StateType::Play)
      return;

    SaveFile_SetSceneDiscovered(sceneNum);
  }
  }
}  // namespace rnd
