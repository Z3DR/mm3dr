#include "rnd/entrance.h"

#if defined ENABLE_DEBUG || defined DEBUG_PRINT
#include "common/debug.h"
#endif

namespace rnd {
  extern "C" {
  EntranceOverride rEntranceOverrides[ENTRANCE_OVERRIDES_MAX_COUNT] = {0};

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

  void Entrance_EnteredLocation(u16 sceneNum) {
    auto* gctx = rnd::GetContext().gctx;
    if (!gctx || gctx->type != game::StateType::Play)
      return;

    SaveFile_SetSceneDiscovered(sceneNum);
  }
  }
}  // namespace rnd
