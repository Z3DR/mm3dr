#include "rnd/actors/dm_hina.h"

namespace rnd {
  // Get item ID of the remains given in each boss lair, 0 for any other scene.
  static u16 Dm_Hina_GetBaseItemId(game::SceneId scene) {
    switch (scene) {
    case game::SceneId::OdolwaLair:
      return 0x55;
    case game::SceneId::GohtLair:
      return 0x56;
    case game::SceneId::GyorgLair:
      return 0x57;
    case game::SceneId::TwinmoldLair:
      return 0x58;
    default:
      return 0;
    }
  }

  void Dm_Hina_Init(game::act::Actor* actor, game::GlobalContext* gctx) {
    util::GetPointer<void(game::act::Actor*, game::GlobalContext*)>(0x34F7A4)(actor, gctx);
    const u16 baseItemId = Dm_Hina_GetBaseItemId(gctx->scene);
    if (baseItemId != 0)
      Model_SpawnByActor(actor, gctx, baseItemId);
  }

  void Dm_Hina_Destroy(game::act::Actor* self, game::GlobalContext* gctx) {
    Model_DestroyByActor(self);
    util::GetPointer<void(game::act::Actor*)>(0x34F864)(self);
  }

  extern "C" s32 Remains_OverrideModelDraw(game::act::SkeletonAnimationModel* saModel, game::act::Actor* actor) {
    return Model_DrawByActor(actor, &saModel->mtx);
  }

}  // namespace rnd