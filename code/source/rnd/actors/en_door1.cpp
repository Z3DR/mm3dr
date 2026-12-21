#include "rnd/actors/en_door1.h"

namespace rnd {
  extern "C" {
  void En_Door1_WaitForPlayerFree(En_Door1* actor, game::GlobalContext* gctx) {
    game::act::Player* player = gctx->GetPlayerActor();
    const auto talkStatus = util::GetPointer<int(game::MessageContext*)>(0x1C5018)(&gctx->msg_context);
    const auto stillState = util::GetPointer<void(game::act::Player*, game::GlobalContext*)>(0x1FCB34);
    if (talkStatus == 0 && player->state_handler_fn == stillState) {
      // Hide the HUD, as the other path does.
      util::GetPointer<void(int)>(0x1ADB08)(1);
      if (util::GetPointer<bool(game::GlobalContext*, game::act::Actor*, u8)>(0x20441C)(gctx, actor, 9)) {
        player->field_938.x = actor->pos.pos.x;
        player->field_938.z = actor->pos.pos.z;
        actor->next_fn = (NextFunc*)0x3B6918;
      }
    }
    util::GetPointer<void(game::as::ActorUtil*)>(0x4CF968)(&actor->actor_util);
  }
  }
}  // namespace rnd