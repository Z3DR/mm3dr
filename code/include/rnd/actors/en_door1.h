#pragma once

#include "common/utils.h"
#include "game/context.h"
#include "game/player.h"

namespace rnd {
  class En_Door1;

  using NextFunc = void(En_Door1* actor, game::GlobalContext* gctx);

  struct En_Door1 : public game::act::Actor {
    u8 gap_1F8[160];
    game::act::SkeletonAnimationModel* skel_anime;
    u8 gap_29C[12];
    game::as::ActorUtil actor_util;
    void* actor_lists;
    u8 gap_338[32];
    float scale;
    s16 rise_timer;
    s16 spin_speed;
    s16 warp_countdown;
    s16 rise_frames;
    u8 gap_364[4];
    NextFunc* next_fn;
    u8 gap_36C[56];
    u8 gives_item;
    u8 inactive;
    u8 gap_3A6[2];
    float some_float;
    u8 gap_3AC[12];
  };
  static_assert(offsetof(En_Door1, skel_anime) == 0x298);
  static_assert(offsetof(En_Door1, actor_util) == 0x2A8);
  static_assert(offsetof(En_Door1, scale) == 0x358);
  static_assert(offsetof(En_Door1, rise_timer) == 0x35C);
  static_assert(offsetof(En_Door1, warp_countdown) == 0x360);
  static_assert(offsetof(En_Door1, next_fn) == 0x368);
  static_assert(offsetof(En_Door1, gives_item) == 0x3A4);
  static_assert(offsetof(En_Door1, some_float) == 0x3A8);
  static_assert(sizeof(En_Door1) == 0x3B8);
  extern "C" {
  void En_Door1_WaitForPlayerFree(En_Door1* actor, game::GlobalContext* gctx);
  }
}  // namespace rnd
