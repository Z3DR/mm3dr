#pragma once

#include "common/advanced_context.h"
#include "game/common_data.h"
#include "rnd/savefile.h"

namespace rnd {
#define ENTRANCE_OVERRIDES_MAX_COUNT 256
  // Indexes the game doesn't have. Add a grotto's number to enter it or to return to its hole.
#define GROTTO_INDEX 0xE000
#define GROTTO_RETURN_INDEX 0xE100
#define TRIAL_EXIT_INDEX 0xE200

  struct EntranceOverride {
    u16 index;       // Vanilla entrance
    u16 override;    // Entrance to use instead
    u16 flags;       // Reserved for one-way / alias handling.
    u16 trackerRow;  // Row of gEntranceTracker this door reveals, counted from 1. 0 for none.
  };
  static_assert(sizeof(EntranceOverride) == 0x08);

#define GROTTO_OVERRIDES_MAX_COUNT 32
  struct GrottoOverride {
    u16 entrance;
    u16 override;
    u8 data;
    u8 overrideData;
    u16 trackerRow;
  };
  static_assert(sizeof(GrottoOverride) == 0x08);

#define GROTTOS_COUNT 32
  struct GrottoDestination {
    u16 entrance;
    u16 exit;  // Used when a door led to the grotto. 0 returns to the hole.
    u16 data;
  };
  static_assert(sizeof(GrottoDestination) == 0x06);

  struct GrottoReturn {
    u16 entrance;
    s16 pos[3];
    s16 yaw;
    u16 room;
  };
  static_assert(sizeof(GrottoReturn) == 0x0C);

#define ENTRANCE_TRACKER_STRING_SIZE 8192
  struct EntranceTrackerRow {
    u16 doorStrOffset;
    u16 leadsToStrOffset;
  };
  struct EntranceTracker {
    u16 rowCount;
    EntranceTrackerRow rows[SAVEFILE_ENTRANCES_MAX];
    char stringData[ENTRANCE_TRACKER_STRING_SIZE];
  };

  extern "C" {
  extern EntranceOverride rEntranceOverrides[ENTRANCE_OVERRIDES_MAX_COUNT];
  extern GrottoOverride rGrottoOverrides[GROTTO_OVERRIDES_MAX_COUNT];
  extern GrottoDestination rGrottos[GROTTOS_COUNT];
  extern GrottoReturn rGrottoReturns[GROTTOS_COUNT];
  extern EntranceTracker gEntranceTracker;

#define BLUE_WARP_OVERRIDES_COUNT 4
  extern u16 rBlueWarpOverrides[BLUE_WARP_OVERRIDES_COUNT];

  void Entrance_Init(void);
  u16 Entrance_OverrideNextIndex(u16 nextEntranceIndex);
  u16 Entrance_OverrideExitList(u16 nextEntranceIndex);
  void Entrance_EnteredLocation(u16);
  void Entrance_Update(game::GlobalContext* gctx);
  void Entrance_OverrideGrotto(game::act::Actor* hole, game::GlobalContext* gctx);
  void Entrance_OverrideBlueWarp(void);
  s32 Entrance_OverrideGiantsChamberExit(s32 lairScene);
  s32 Entrance_KeepRidingEpona(s32 isRiding);
  }
}  // namespace rnd
