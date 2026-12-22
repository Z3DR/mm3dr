#include "rnd/entrance.h"

#if defined ENABLE_DEBUG || defined DEBUG_PRINT
#include "common/debug.h"
#endif

namespace rnd {
  extern "C" {
  EntranceOverride rEntranceOverrides[ENTRANCE_OVERRIDES_MAX_COUNT] = {0};
  u16 rBlueWarpOverrides[BLUE_WARP_OVERRIDES_COUNT] = {0};

  // Odolwa's warp to the Deku Princess's room is kept; the room's own exit is shuffled instead.
  static constexpr u16 rDekuPrincessRoomEntrance = 0x3010;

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

  u16 Entrance_OverrideNextIndex(u16 nextEntranceIndex) {
    // 0xFFFF (respawn) and 0xFE00+ (indirect exit codes) are resolved by the game later.
    if (nextEntranceIndex >= 0xFE00)
      return nextEntranceIndex;

    const u16 base = nextEntranceIndex & 0xFFF0;
    for (u32 i = 0; i < ENTRANCE_OVERRIDES_MAX_COUNT; i++) {
      const EntranceOverride& entry = rEntranceOverrides[i];
      if (Entrance_IsListEnd(entry))
        break;
      if (entry.index != base)
        continue;

      u16 replacement = entry.override;
      if ((replacement >> 9) == (nextEntranceIndex >> 9))
        replacement |= nextEntranceIndex & 0xF;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
      rnd::util::Print("%s: %#06x -> %#06x\n", __func__, nextEntranceIndex, replacement);
#endif
      return replacement;
    }
    return nextEntranceIndex;
  }

  static s32 Entrance_GetBossIndex(game::SceneId scene) {
    switch (scene) {
    case game::SceneId::OdolwaLair:
      return 0;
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

  // Repeat clears only. A first clear goes to the Giants' Chamber (0xCC00), and its destination is
  // picked when that cutscene ends, see Entrance_OverrideGiantsChamberExit.
  void Entrance_OverrideBlueWarp(void) {
    game::GlobalContext* gctx = GetContext().gctx;
    const s32 boss = Entrance_GetBossIndex(gctx->scene);
    if (boss < 0 || rBlueWarpOverrides[boss] == 0)
      return;
    if (gctx->next_entrance == 0xCC00 || gctx->next_entrance == rDekuPrincessRoomEntrance)
      return;

    gctx->next_entrance = rBlueWarpOverrides[boss];
    game::CommonData& cdata = game::GetCommonData();
    // The vanilla destination may have queued its region's clear cutscene.
    cdata.next_cutscene_index = 0xFFEF;
    // Woodfall's cutscene is what cleans the swamp, the other regions are already cleared by now.
    if (boss == 0)
      cdata.save.week_event_reg_20.WEEKEVENTREG_20_02 = 1;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
    rnd::util::Print("%s: boss %d warp -> %#06x\n", __func__, boss, gctx->next_entrance);
#endif
  }

  // Called when the Giants' Chamber cutscene ends, before the game picks the destination from the
  // lair the player warped from. Returns the lair to let the game do that, or 0 (no lair) if the
  // scene change was set up here.
  s32 Entrance_OverrideGiantsChamberExit(s32 lairScene) {
    const game::SceneId lair = (game::SceneId)lairScene;
    const s32 boss = Entrance_GetBossIndex(lair);
    if (boss < 0 || rBlueWarpOverrides[boss] == 0 || lair == game::SceneId::OdolwaLair)
      return lairScene;

    game::GlobalContext* gctx = GetContext().gctx;
    game::CommonData& cdata = game::GetCommonData();
    // The regions still have to clear. Mountain Village's flag is normally set by the thaw cutscene
    // on arrival there, and Great Bay's by the code this skips.
    if (lair == game::SceneId::GohtLair)
      cdata.save.week_event_reg_33.WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE = 1;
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
