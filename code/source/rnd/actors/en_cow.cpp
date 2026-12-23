#include "rnd/actors/en_cow.h"

namespace rnd {
  // Both cow grottos are the same room. The hole's data byte tells them apart, and stays with the grotto when
  // entrances are shuffled.
  static const CowEntry cowTable[] = {
      {(u8)game::SceneId::Barn, 0x00, COW_ANY_GROTTO, -311, 0, -97, (u8)game::SceneId::Barn, 0},
      //{(u8)game::SceneId::Barn, 0x00, COW_ANY_GROTTO, -82, 0, -127, (u8)game::SceneId::Barn, 1},
      {(u8)game::SceneId::Barn, 0x00, COW_ANY_GROTTO, -83, 0, -32, (u8)game::SceneId::Barn, 1},
      {(u8)game::SceneId::BeneathTheWell, 0x09, COW_ANY_GROTTO, 2890, 0, -195, (u8)game::SceneId::BeneathTheWell, 3},
      {(u8)game::SceneId::Grottos, 0x0A, 0x1F, 2394, 0, 907, (u8)game::SceneId::TerminaField, 4},
      {(u8)game::SceneId::Grottos, 0x0A, 0x1F, 2466, 0, 952, (u8)game::SceneId::TerminaField, 5},
      {(u8)game::SceneId::Grottos, 0x0A, 0xFF, 2394, 0, 907, (u8)game::SceneId::GreatBayCoast, 6},
      {(u8)game::SceneId::Grottos, 0x0A, 0xFF, 2466, 0, 952, (u8)game::SceneId::GreatBayCoast, 7},
  };
  static_assert(sizeof(cowTable) / sizeof(CowEntry) <= 7, "cowTable outgrew CowMilkedRegister");

  static const u8 cowTableCount = sizeof(cowTable) / sizeof(CowEntry);
  static const CowEntry* En_Cow_FindEntry(game::act::Actor* actor, game::SceneId scene) {
    if (actor == NULL || actor->id != game::act::Id::EnCow)
      return NULL;
    const u8 grottoData = (u8)game::GetCommonData().sub13s[3].data;
    s16 x = (s16)actor->initial_pos.pos.x;
    s16 y = (s16)actor->initial_pos.pos.y;
    s16 z = (s16)actor->initial_pos.pos.z;
    for (u8 i = 0; i < cowTableCount; i++) {
      const CowEntry& entry = cowTable[i];
      if (entry.gameScene != (u8)scene || entry.room != actor->room_number)
        continue;
      if (entry.grottoData != COW_ANY_GROTTO && entry.grottoData != grottoData)
        continue;
      if (entry.x != x || entry.y != y || entry.z != z)
        continue;
      return &entry;
    }
    return NULL;
  }

  bool En_Cow_FillSearchKey(game::act::Actor* actor, game::SceneId scene, ItemOverride_Key* key) {
    const CowEntry* entry = En_Cow_FindEntry(actor, scene);
    if (entry == NULL)
      return false;
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
    rnd::util::Print("%s: Cow index is %u\n", __func__, entry->index);
#endif
    key->scene = entry->keyScene;
    key->type = ItemOverride_Type::OVR_COW;
    key->flag = entry->index;
    return true;
  }

  bool En_Cow_IsMilked(u8 cowIndex) {
    return cowIndex < 8 && (gExtSaveData.cowMilked.raw & 1 << (cowIndex & 0x7)) != 0;
  }

  void En_Cow_SetMilked(u8 cowIndex) {
    if (cowIndex < 8)
      gExtSaveData.cowMilked.raw |= 1 << (cowIndex & 0x7);
  }
}  // namespace rnd