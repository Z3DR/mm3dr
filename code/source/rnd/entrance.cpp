#include "rnd/entrance.h"

#if defined ENABLE_DEBUG || defined DEBUG_PRINT
#include "common/debug.h"
#endif

namespace rnd {
  static constexpr u16 GENERIC_GROTTO = 0x1440;
  static constexpr u16 CLOCK_TOWER_DOOR = 0xC010;
  static constexpr u16 CLOCK_TOWER_EXIT = 0xD800;
  static constexpr u16 THE_MOON = 0xC800;
  static constexpr u16 PIRATE_ROOM_FIRST_DOOR = 0x4000;
  static constexpr u16 PIRATE_ROOM_LAST_DOOR = 0x4070;
  static constexpr u16 PIRATE_ROOM_FIRST_EXIT = 0x2210;
  static constexpr u16 PIRATE_CAUGHT_EXIT = 0x7040;
  static constexpr u16 WOODFALL_FROM_SWAMP = 0x8600;
  static constexpr u16 WOODFALL_FROM_TEMPLE = 0x8610;

  // Exits the player can only reach with an item. Without it, swimming into the area takes the exit.
  struct SwimExit {
    game::SceneId scene;
    game::ItemId item;
    s16 minX, maxX;
    s16 minZ, maxZ;
    u16 entrance;
  };
  static constexpr SwimExit swimExits[] = {
      {game::SceneId::GreatBayTemple, game::ItemId::Hookshot, -450, 450, 3400, 4400, 0x6A70},
      {game::SceneId::PirateFortressExterior, game::ItemId::ZoraMask, -3600, -2790, 2080, 2690, 0x6850},
      {game::SceneId::GreatBayCoast, game::ItemId::ZoraMask, -302, -70, -3436, -3150, 0x7000},
      {game::SceneId::PinnacleRock, game::ItemId::ZoraMask, 6240, 9799, -600, 600, 0x6830},
      {game::SceneId::PirateFortressInterior, game::ItemId::ZoraMask, -940, 0, 1920, 2200, 0x7020},
  };

  static bool enteredClockTowerByDoor = false;
  static bool isReturningToHole = false;
  static u16 grottoDoorExit = 0;

  extern "C" {
  EntranceOverride rEntranceOverrides[ENTRANCE_OVERRIDES_MAX_COUNT] = {0};
  GrottoOverride rGrottoOverrides[GROTTO_OVERRIDES_MAX_COUNT] = {0};
  GrottoDestination rGrottos[GROTTOS_COUNT] = {0};
  GrottoReturn rGrottoReturns[GROTTOS_COUNT] = {0};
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

  static u16 Entrance_ReturnToHole(const GrottoReturn& hole) {
    game::CommonData& cdata = game::GetCommonData();
    game::RespawnData& grottoReturn = cdata.sub13s[3];
    grottoReturn = {};
    grottoReturn.pos.x = hole.pos[0];
    grottoReturn.pos.y = hole.pos[1];
    grottoReturn.pos.z = hole.pos[2];
    grottoReturn.yaw = hole.yaw;
    grottoReturn.player_params = 0x4FF;
    grottoReturn.entrance_index = hole.entrance;
    grottoReturn.room_index = hole.room;
    cdata.field_13624 = 4;  // Respawn from sub13s[3].
    isReturningToHole = true;
    return hole.entrance;
  }

  // All four trials exit to THE_MOON, so the scene tells them apart.
  static u16 Entrance_GetTrialExit(game::SceneId scene) {
    switch (scene) {
    case game::SceneId::DekuTrial:
      return TRIAL_EXIT_INDEX;
    case game::SceneId::GoronTrial:
      return TRIAL_EXIT_INDEX + 0x10;
    case game::SceneId::ZoraTrial:
      return TRIAL_EXIT_INDEX + 0x20;
    case game::SceneId::LinkTrial:
      return TRIAL_EXIT_INDEX + 0x30;
    default:
      return THE_MOON;
    }
  }

  // Converts GROTTO_INDEX, GROTTO_RETURN_INDEX and TRIAL_EXIT_INDEX values to game entrances.
  static u16 Entrance_Resolve(u16 entrance) {
    enteredClockTowerByDoor = entrance == CLOCK_TOWER_DOOR;
    if (entrance >= GROTTO_RETURN_INDEX && entrance < GROTTO_RETURN_INDEX + GROTTOS_COUNT)
      return Entrance_ReturnToHole(rGrottoReturns[entrance - GROTTO_RETURN_INDEX]);

    if (entrance >= GROTTO_INDEX && entrance < GROTTO_INDEX + GROTTOS_COUNT) {
      const GrottoDestination& grotto = rGrottos[entrance - GROTTO_INDEX];
      game::GetCommonData().sub13s[3].data = grotto.data;
      grottoDoorExit = grotto.exit;
      return grotto.entrance;
    }

    if (entrance >= TRIAL_EXIT_INDEX && entrance < TRIAL_EXIT_INDEX + 0x40)
      return THE_MOON;

    // The temple is under the poison water until the player raises it.
    if (entrance == WOODFALL_FROM_TEMPLE &&
        !game::GetCommonData().save.week_event_reg_20.WEEKEVENTREG_WOODFALL_TEMPLE_RAISED)
      return WOODFALL_FROM_SWAMP;
    return entrance;
  }

  bool Entrance_IsShuffled(u16 entrance) {
    for (const EntranceOverride& entry : rEntranceOverrides) {
      if (Entrance_IsListEnd(entry))
        return false;
      if (entry.index == entrance)
        return true;
    }
    return false;
  }

  // In a shuffled pirate room, pirates throw the player out of the door they came in by.
  static u16 Entrance_GetPirateCaughtExit() {
    const u16 entrance = game::GetCommonData().sub1.entrance & 0xFFF0;
    if (entrance < PIRATE_ROOM_FIRST_DOOR || entrance > PIRATE_ROOM_LAST_DOOR)
      return PIRATE_CAUGHT_EXIT;
    const u16 exit = PIRATE_ROOM_FIRST_EXIT + (entrance - PIRATE_ROOM_FIRST_DOOR);
    return Entrance_IsShuffled(exit) ? exit : PIRATE_CAUGHT_EXIT;
  }

  u16 Entrance_OverrideNextIndex(u16 nextEntranceIndex) {
    isReturningToHole = false;
    const bool isInGrotto = GetContext().gctx->scene == game::SceneId::Grottos;
    if (nextEntranceIndex == 0xFFFF && isInGrotto && grottoDoorExit != 0)
      return Entrance_Resolve(grottoDoorExit);

    // 0xFFFF (respawn) and 0xFE00+ (indirect exit codes) are resolved by the game later.
    if (nextEntranceIndex >= 0xFE00)
      return nextEntranceIndex;

    u16 base = nextEntranceIndex & 0xFFF0;
    if (base == THE_MOON)
      base = Entrance_GetTrialExit(GetContext().gctx->scene);
    if (base == PIRATE_CAUGHT_EXIT)
      base = Entrance_GetPirateCaughtExit();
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
      u16 replacement = Entrance_Resolve(entry.override);
      if ((replacement >> 9) == (nextEntranceIndex >> 9))
        replacement |= nextEntranceIndex & 0xF;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
      rnd::util::Print("%s: %#06x -> %#06x\n", __func__, nextEntranceIndex, replacement);
#endif
      return replacement;
    }
    return nextEntranceIndex;
  }

  u16 Entrance_OverrideExitList(u16 nextEntranceIndex) {
    const u16 entrance = Entrance_OverrideNextIndex(nextEntranceIndex);
    return isReturningToHole ? 0xFFFF : entrance;
  }

  void Entrance_Update(game::GlobalContext* gctx) {
    const game::act::Player* player = gctx->GetPlayerActor();
    if (gctx->field_C529_one_to_clear_input != 0 || !player->flags1.IsSet(game::act::Player::Flag1::InWater))
      return;

    for (const SwimExit& exit : swimExits) {
      const auto& pos = player->pos.pos;
      if (gctx->scene != exit.scene || pos.x < exit.minX || pos.x > exit.maxX || pos.z < exit.minZ || pos.z > exit.maxZ)
        continue;

      const bool hasItem = exit.item == game::ItemId::ZoraMask ? game::HasMask(exit.item) : game::HasItem(exit.item);
      if (hasItem)
        return;

      gctx->next_entrance = Entrance_OverrideNextIndex(exit.entrance);
      gctx->field_C529_one_to_clear_input = 0x14;
      game::TriggerCutsceneChange(gctx);
      return;
    }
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
    grottoDoorExit = 0;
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
      game::SetSub13sRespawn(gctx, 3, 0x4FF);
      returnPoint.pos = hole->pos.pos;
      returnPoint.yaw = hole->initial_pos.rot.y;
    }
    returnPoint.data = grotto->overrideData;
    gctx->next_entrance = Entrance_Resolve(grotto->override);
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

    gctx->next_entrance = Entrance_Resolve(rBlueWarpOverrides[boss]);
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

    gctx->next_entrance = Entrance_Resolve(rBlueWarpOverrides[boss]);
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
