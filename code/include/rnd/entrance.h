#pragma once

#include "common/advanced_context.h"
#include "game/common_data.h"
#include "rnd/savefile.h"

namespace rnd {
#define ENTRANCE_OVERRIDES_MAX_COUNT 256
  struct EntranceOverride {
    u16 index;     // Vanilla entrance
    u16 override;  // Entrance to use instead
    u16 flags;     // Reserved for one-way / alias handling.
    u16 reserved;  // Reserved for blue warp / boss room pairing.
  };
  static_assert(sizeof(EntranceOverride) == 8);

  extern "C" {
  extern EntranceOverride rEntranceOverrides[ENTRANCE_OVERRIDES_MAX_COUNT];

#define BLUE_WARP_OVERRIDES_COUNT 4
  extern u16 rBlueWarpOverrides[BLUE_WARP_OVERRIDES_COUNT];

  void Entrance_Init(void);
  u16 Entrance_OverrideNextIndex(u16 nextEntranceIndex);
  void Entrance_EnteredLocation(u16);
  void Entrance_OverrideBlueWarp(void);
  bool Entrance_OverrideGiantsChamberExit(void);
  void Entrance_UpdateGiantsChamberExit(void);
  }
}  // namespace rnd
