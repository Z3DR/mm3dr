#include "rnd/actors/en_elforg.h"
#include "rnd/overrides/override_policy.h"
#include "rnd/overrides/override_state.h"

namespace rnd {
  u16 sElforgItemObjectId = 0;
  int En_Elforg_getFairyIndex(game::SceneId scene) {
    switch (scene) {
    case game::SceneId::WoodfallTemple:
      return 0;
      break;
    case game::SceneId::SnowheadTemple:
      return 1;
      break;
    case game::SceneId::GreatBayTemple:
      return 2;
    case game::SceneId::StoneTowerTemple:
    case game::SceneId::StoneTowerTempleInverted:
      return 3;
    default:
      return -1;
    }
  }

  void En_Elforg_Init(game::act::Actor* actor, game::GlobalContext* gctx) {
    util::GetPointer<void(game::act::Actor*, game::GlobalContext*)>(0x3CD9D0)(actor, gctx);
    if (actor->calc_fn == NULL) {
      return;
    }
    Model_SpawnByActor(actor, gctx, 0xBB);
  }

  void En_Elforg_Draw(game::act::Actor* actor, game::GlobalContext* gctx) {
    if (!Model_DrawByActor(actor)) {
      util::GetPointer<void(game::act::Actor*)>(0x424BC0)(actor);
    }
  }

  void En_Elforg_Calc(game::act::Actor* actor, game::GlobalContext* gctx) {
    // Fix for TrappedByEnemy - avoids going down a hard-coded path for drawing
    // once and enemy is destroyed and the fairy spawns.
    if (actor->draw_fn != NULL && actor->draw_fn != En_Elforg_Draw) {
      actor->draw_fn = En_Elforg_Draw;
    }
    util::GetPointer<void(game::act::Actor*, game::GlobalContext*)>(0x424BF0)(actor, gctx);
  }

  bool En_Elforg_IsFairyCollected(const ItemOverride& override) {
    if (override.key.type != ItemOverride_Type::OVR_STRAY_FAIRY)
      return false;

    bool collected;
    if (override.key.scene == (u8)game::SceneId::LaundryPool ||
        override.key.scene == (u8)game::SceneId::EastClockTown) {
      collected = gExtSaveData.givenItemChecks.clockTownStrayFairyCollected != 0;
    } else {
      int fairyIdx = En_Elforg_getFairyIndex((game::SceneId) override.key.scene);
      if (fairyIdx == -1)
        return false;
      collected = (gExtSaveData.dungeonFairyBitfields[fairyIdx] & 1 << (override.key.flag & 0x1F)) != 0;
    }

    return collected;
  }

  void En_Elforg_SetFairyCollected(game::SceneId scene, u32 flag) {
    int fairyIdx = En_Elforg_getFairyIndex(scene);
    if (fairyIdx != -1)
      gExtSaveData.dungeonFairyBitfields[fairyIdx] |= 1 << (flag & 0x1F);
  }

  extern "C" {
  s32 En_Elforg_OverrideModelDraw(game::act::SkeletonAnimationModel* saModel, game::act::Actor* actor) {
    return Model_DrawByActor(actor, &saModel->mtx);
  }

  bool En_Elforg_Chest_IsFairyObtained(u32 param, game::GlobalContext* gctx) {
    int bitIndex = ((param << 0x10) >> 0x19);
    int fairyIdx = En_Elforg_getFairyIndex(gctx->scene);
    if (fairyIdx != -1)
      return (gExtSaveData.dungeonFairyBitfields[fairyIdx] & 1 << (bitIndex & 0x1F));
    return false;
  }

  u16 En_Elforg_CheckHeartPieceCount(u16 origTextId) {
    game::SaveData& save = game::GetCommonData().save;
    const u32 pieces = save.inventory.collect_register.heart_container_pieces.Value();
    const bool isStrayFairy = rActiveItemOverride.key.type == ItemOverride_Type::OVR_STRAY_FAIRY;
    const bool givenBeforeText = rHeartPieceGivenBeforeText || (isStrayFairy && rActiveItemRow != NULL);
    rHeartPieceGivenBeforeText = false;

    if (givenBeforeText) {
      // The piece is already counted: no pieces means it completed a Heart Container, and one piece is the first
      // (0xC3 + 1 == 0xC4, which keeps the 0xC text).
      return pieces == 0 ? 0xC7 : 0xC3 + pieces;
    }

    if (isStrayFairy) {
      return origTextId;
    }

    if (origTextId == 0xC4)
      return 0xC4 + pieces;
    else
      return origTextId;
  }
  }

  void En_Elforg_Destroy(game::act::Actor* self, game::GlobalContext*) {
    Model_DestroyByActor(self);
    util::GetPointer<void(game::act::Actor*)>(0x3CDF20)(self);
  }

  void En_Elforg_ConfigureItemRows(game::act::ActorOverlayInfo* overlayTable) {
    sElforgItemObjectId = overlayTable[0x145].info->object_id;
    float fairyScale = *util::GetPointer<float>(0x3CDCBC) / 0.3f;
    // Rows 0xBB (Clock Town) and 0xBC-0xBF (the four temples).
    for (u32 i = 0; i < 5; ++i) {
      ItemRow* row = ItemTable_GetItemRowFromIndex(0xBB + i);
      row->objectId = sElforgItemObjectId;
      row->objectModelIdx = 0x1E;  // fairy CMB index, hardcoded in En_Elforg::Init
      row->cmabIndex = (s8)0xFF;   // colours are applied in En_Elforg_InitItemModel
      row->objectModelIdx2 = (s8)0xFF;
      row->cmabIndex2 = (s8)0xFF;
      row->scale = fairyScale;
    }
  }

  u16 En_Elforg_GetItemObjectId() {
    return sElforgItemObjectId;
  }

  void En_Elforg_InitItemModel(Model* model, game::GlobalContext* gctx,
                               game::ActorResource::ActorResource* objectEntry) {
    game::ObjectBank::CmbMan* cmbMan = reinterpret_cast<game::ObjectBank::CmbMan*>(
        getCMBManByIndex(&objectEntry->archive, model->itemRow->objectModelIdx, 1));
    if (cmbMan == NULL) {
      return;
    }
    // Fallback to static if the skeleton would not fit our per-slot bone buffer
    u32 boneCount = cmbMan->skeleton->skl->boneCount;
    if (boneCount * sizeof(game::as::BoneMatrix) > sizeof(model->boneMtxBuf)) {
      return;
    }

    game::as::ActorUtil_Construct(&objectEntry->archive, gctx, &model->actorUtil, cmbMan, 0xD, model->boneMtxBuf);
    if (model->actorUtil.field_34 == NULL) {
      game::as::ActorUtil_Destroy(&model->actorUtil);
      return;
    }
    model->saModel = model->actorUtil.field_34;
    model->actorUtil.state.speed = *util::GetPointer<float>(0x3CDCC4);
    model->useActorUtil = 1;

    s32 dungeonIdx = model->itemRow->special;
    if (dungeonIdx >= 0 && dungeonIdx <= 4) {
      const ElforgColorData* colorData = *util::GetPointer<const ElforgColorData*>(0x3CDCD0);
      u16 area;
      if (dungeonIdx < 4) {
        area = colorData->dungeonAreas[dungeonIdx];
      } else {
        bool areaUsed[5] = {false, false, false, false, false};
        for (u32 i = 0; i < 4; ++i) {
          u16 dungeonArea = colorData->dungeonAreas[i];
          if (dungeonArea < 5) {
            areaUsed[dungeonArea] = true;
          }
        }
        area = 0;
        while (area < 4 && areaUsed[area]) {
          ++area;
        }
      }
      u32 cmabIdx = colorData->cmabIndexByArea[area];

      // Wing color - attach the CMAB through the texanim's function table and activate it
      void* colorCmab = GAR_GetCMABByIndex(&objectEntry->archive, cmabIdx);
      game::act::SA_TextureAnimation* texAnim = model->saModel->texAnim;
      if (colorCmab != NULL && texAnim != NULL) {
        texAnim->field_00->attach_cmab(texAnim, colorCmab);
        texAnim->field_00->set_active(texAnim, 1);
      }

      // Body color
      util::GetPointer<void(void*, game::as::ActorUtil*, u16, u16, u16)>(0x609C3C)(
          model->texAnimCtrl, &model->actorUtil, 0xB, 0xFFFF, 0xFFFF);
      util::GetPointer<void(void*, s32, s32)>(0x21B334)(model->texAnimCtrl, 0, area);
      util::GetPointer<void(void*, game::GlobalContext*)>(0x21B2A8)(model->texAnimCtrl, gctx);
    }

    //   mesh 0 = outer glow quad, mesh 1 = body + head + wings (one skinned mesh),
    //   mesh 2 = inner glow quad (NOT covered by GetMeshCount, which reports 2 - hiding "all but
    //   mesh 1" via a count-bound loop left it visible).
    SkeletonAnimationModel_HideNextMesh(model->saModel);  // mesh 0: outer glow
    SkeletonAnimationModel_ShowMesh(model->saModel, 1);   // mesh 1: body/head/wings
    SkeletonAnimationModel_HideNextMesh(model->saModel);  // mesh 2: inner glow
  }

  void En_Elforg_TickItemModel(Model* model) {
    util::GetPointer<void(game::as::ActorUtil*)>(0x4E77B8)(&model->actorUtil);
  }

  void En_Elforg_DestroyItemModel(Model* model) {
    // calling SkeletonAnimationModel_Destroy on saModel as well would double-free.
    game::as::ActorUtil_Destroy(&model->actorUtil);
    model->saModel = NULL;
    model->useActorUtil = 0;
    memset(&model->actorUtil, 0, sizeof(model->actorUtil));
    memset(model->texAnimCtrl, 0, sizeof(model->texAnimCtrl));
    memset(model->boneMtxBuf, 0, sizeof(model->boneMtxBuf));
  }

  s16 ItemOverride_GetFairyGetItemFromScene(game::SceneId scene) {
    s16 getItemId = (s16)GetItemID::GI_STRAY_FAIRY_CLOCK_TOWN;
    switch (scene) {
    case game::SceneId::WoodfallTemple:
      getItemId = (s16)GetItemID::GI_STRAY_FAIRY_WOODFALL;
      break;
    case game::SceneId::SnowheadTemple:
      getItemId = (s16)GetItemID::GI_STRAY_FAIRY_SNOWHEAD;
      break;
    case game::SceneId::GreatBayTemple:
      getItemId = (s16)GetItemID::GI_STRAY_FAIRY_GREAT_BAY;
      break;
    case game::SceneId::StoneTowerTemple:
      getItemId = (s16)GetItemID::GI_STRAY_FAIRY_STONE_TOWER;
      break;
    case game::SceneId::StoneTowerTempleInverted:
      getItemId = (s16)GetItemID::GI_STRAY_FAIRY_STONE_TOWER;
    default:
      break;
    }
    return getItemId;
  }

  extern "C" {
  static game::act::Actor* sQueuedFairies[4] = {NULL, NULL, NULL, NULL};

  static bool ItemOverride_TakeQueuedFairy(game::act::Actor* actor) {
    for (u32 i = 0; i < ARR_SIZE(sQueuedFairies); ++i) {
      if (sQueuedFairies[i] == actor) {
        sQueuedFairies[i] = NULL;
        return true;
      }
    }
    return false;
  }

  u8 ItemOverride_OverrideStrayFairy(game::act::Actor* actor) {
    game::GlobalContext* gctx = GetContext().gctx;
    s16 getItemId = (s16)GetItemID::GI_STRAY_FAIRY_CLOCK_TOWN;  // Default case.
    ItemOverride override = ItemOverride_Lookup(actor, (u16)gctx->scene, (s16)GetItemID::GI_STRAY_FAIRY_CLOCK_TOWN);
    if (override.key.all == 0) {
      return false;
    }
    ItemOverride_TakeQueuedFairy(actor);  // A stale entry from a fairy that never got to show its message.

    if (rActiveItemRow != NULL) {
      for (u32 i = 0; i < ARR_SIZE(sQueuedFairies); ++i) {
        if (sQueuedFairies[i] == NULL) {
          sQueuedFairies[i] = actor;
          break;
        }
      }
      // Another fairy is being applied. If a queue is full, then fallback to a regular get item with the
      // overhead model.
      if (!ItemOverride_DeferTouchPickup(override)) {
        ItemOverride_PushPendingOverride(override);
      }
      return true;
    }

    getItemId = ItemOverride_GetFairyGetItemFromScene(gctx->scene);
    ItemOverride_GetItem(gctx, actor, gctx->GetPlayerActor(), getItemId);
    if (rActiveItemRow != NULL) {
      ItemOverride_HoldTouchPickup();
      return true;
    }
    return false;
  }

  u16 ItemOverride_GetStrayFairyMessageId(game::act::Actor* actor) {
    game::GlobalContext* gctx = GetContext().gctx;
    if (ItemOverride_TakeQueuedFairy(actor)) {
      return 0;  // No message: the item comes from the pending queue with its own get-item box.
    }
    ItemOverride override = ItemOverride_Lookup(actor, (u16)gctx->scene, (s16)GetItemID::GI_STRAY_FAIRY_CLOCK_TOWN);
    if (override.key.all == 0) {
      return 0x11;  // Vanilla "You found a Stray Fairy" text, as a safe fallback.
    }
    u16 resolvedGetItemId = ItemTable_ResolveUpgrades(override.value.getItemId);

    ItemRow* row = ItemTable_GetItemRowFromIndex(resolvedGetItemId);
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
    rnd::util::Print("%s: Item text ID is %#08x\n", __func__, row->textId);
#endif
    rStoredTextId = row->textId;
    ItemOverride_GetItemTextAndItemID(gctx->GetPlayerActor());
    return rStoredTextId;
  }

  u8 ItemOverride_GetClockTownFairyGiven() {
    if (gExtSaveData.givenItemChecks.clockTownFairyGiven == 1) {
      return 1;
    }
    if (gExtSaveData.givenItemChecks.clockTownStrayFairyCollected == 1) {
      return 0;
    }
    return game::GetCommonData().save.week_event_reg_08.WEEKEVENTREG_08_80 == 1 ? 1 : 0;
  }
  }
}  // namespace rnd