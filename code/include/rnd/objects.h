#pragma once

#define noop (void)0
#include "common/advanced_context.h"
#include "game/actor.h"
#include "game/actorresource.h"
#include "game/common_data.h"
#include "game/objectbankarchive.h"
#include "rnd/custom_models.h"
#include "z3d/z3DVec.h"

namespace rnd {
  // Extended Object to deal with spawning multiple actors without running out of standard game space.
  typedef game::ActorResource::ObjectContext ExtendedObjectContext;
  extern "C" ExtendedObjectContext rExtendedObjectCtx;
  extern "C" s32 rStoredObjId;

  s32 Object_SpawnPersistent(void* objectCtx, s16 objectId);
  s32 Object_GetSlot(void* objectCtx, s16 objectId);
  // Frees every loaded object in one of our own contexts (rExtendedObjectCtx, the tunic context).
  // Do not use the game's single-slot frees (0x1F51C0, 0x1FC524) on them: those move a loaded slot
  // into the retired-archive list that only GlobalContext::object_context has.
  void Object_Clear(game::ActorResource::ObjectContext* objectCtx);
  bool Object_IsLoaded(game::ActorResource::ObjectContext* objectCtx, s16 bankIdx);
  void Object_UpdateBank(game::ActorResource::ObjectContext* objectCtx);
  void* GAR_GetCMABByIndex(game::ObjectBank::ObjectBankArchive* objBankArchive, u32 objectAnimIdx);

  s32 ExtendedObject_Spawn(game::ActorResource::ObjectContext* objectCtx, s16 objectId);
  game::ActorResource::ActorResource* Object_GetEntry(s16 slot);
  s32 Object_FindSlotOrSpawn(s16 objectId);
  s32 ExtendedObject_GetIndex(game::ActorResource::ObjectContext* objectCtx, s16 objectId);
  s32 ExtendedObject_IsLoaded(game::ActorResource::ObjectContext* objectCtx, s16 bankIndex);
  void* ExtendedObject_GetCMABByIndex(s16 objectId, u32 objectAnimIdx);
  extern "C" {
  game::ActorResource::ActorResource* ExtendedObject_GetStatus();
  void ExtendedObject_Clear(game::ActorResource::ObjectContext* objectCtx);
  void ExtendedObject_AfterObjectListCommand();
  void ExtendedObject_InvalidateRoomObjects();
  void ObjectContext_FreeSlots(game::ActorResource::ObjectContext* objectCtx);
  }
}  // namespace rnd
