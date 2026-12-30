#include "rnd/actors/en_js.h"
#include "rnd/entrance.h"
namespace rnd {
  static constexpr u32 MOON_CHILDREN_COUNT = 8;
  static constexpr s32 MOON_MASKS_COUNT = 20;
  static constexpr u16 DEKU_TRIAL_DOOR = 0x4E00;

  static bool En_Js_RemembersMasks() {
    return Entrance_IsShuffled(DEKU_TRIAL_DOOR);
  }

  static u8* GetMaskOnMoonInfo(u32 childIdx) {
    return util::GetPointer<u8>(0x77887C) + childIdx * 3;
  }

  static s32 En_Js_IsChildDone(u32 childIdx) {
    return util::GetPointer<s32(u32)>(0x521C1C)(childIdx);
  }

  // Children 1-4 are on the Moon and 5-8 are in the trials. List 0 has every mask given this cycle.
  static u32 En_Js_GetMasks(u32 child) {
    u8* masks = GetMaskOnMoonInfo(child);
    return masks[0] | masks[1] << 8 | masks[2] << 16;
  }

  static void En_Js_SetMasks(u32 child, u32 given) {
    u8* masks = GetMaskOnMoonInfo(child);
    masks[0] = given;
    masks[1] = given >> 8;
    masks[2] = given >> 16;
  }

  static s32 En_Js_GetMasksNeeded(u32 child) {
    return child > 4 ? child - 4 : child;
  }

  static bool En_Js_AreAllChildrenDone() {
    for (u32 child = 1; child <= MOON_CHILDREN_COUNT; child++) {
      if (En_Js_CountGivenMasks(child) < En_Js_GetMasksNeeded(child))
        return false;
    }
    return true;
  }

  extern "C" {
  u16 En_Js_CurrentMasksInInventory() {
    // I can see why the original devs did this, because they did not want to count specific masks (transform + FD)
    u16 count = 0;
    if (game::HasMask(game::ItemId::MaskOfTruth))
      count += 1;
    if (game::HasMask(game::ItemId::KafeiMask))
      count += 1;
    if (game::HasMask(game::ItemId::AllNightMask))
      count += 1;
    if (game::HasMask(game::ItemId::BunnyHood))
      count += 1;
    if (game::HasMask(game::ItemId::KeatonMask))
      count += 1;
    if (game::HasMask(game::ItemId::GaroMask))
      count += 1;
    if (game::HasMask(game::ItemId::RomaniMask))
      count += 1;
    if (game::HasMask(game::ItemId::CircusLeaderMask))
      count += 1;
    if (game::HasMask(game::ItemId::PostmanHat))
      count += 1;
    if (game::HasMask(game::ItemId::CoupleMask))
      count += 1;
    if (game::HasMask(game::ItemId::GreatFairyMask))
      count += 1;
    if (game::HasMask(game::ItemId::GibdoMask))
      count += 1;
    if (game::HasMask(game::ItemId::DonGeroMask))
      count += 1;
    if (game::HasMask(game::ItemId::KamaroMask))
      count += 1;
    if (game::HasMask(game::ItemId::CaptainHat))
      count += 1;
    if (game::HasMask(game::ItemId::StoneMask))
      count += 1;
    if (game::HasMask(game::ItemId::BremenMask))
      count += 1;
    if (game::HasMask(game::ItemId::BlastMask))
      count += 1;
    if (game::HasMask(game::ItemId::MaskOfScents))
      count += 1;
    if (game::HasMask(game::ItemId::GiantMask))
      count += 1;
    return count;
  }

  u16 En_Js_CheckVictoryRequirements() {
    auto& cdata = game::GetCommonData();
    if (cdata.save.player_form != game::act::Player::Form::Human)
      return 0x220B;

    if (Settings_MetVictoryRequirements()) {
      if (rnd::util::GetPointer<u16(int)>(0x2F217C)(0) < 20)
        return 0x21FC;
      else
        return 0x2202;
    }
    return 0x6149;
  }

  bool En_Js_IsCustomTerminalText(game::GlobalContext* gctx) {
    if (gctx->msg_context.current_text_id != 0x6149)  // En_Js_CheckVictoryRequirements
      return false;
    return util::GetPointer<int(game::GlobalContext*)>(0x1c5018)(gctx) == 6;
  }

  s32 En_Js_CountGivenMasks(u32 child) {
    if (child > MOON_CHILDREN_COUNT)
      return 0;

    if (En_Js_RemembersMasks()) {
      if (child != 0)
        En_Js_SetMasks(child, En_Js_GetMasks(child) | gExtSaveData.moonMasksGiven[child - 1]);
      else if (En_Js_CurrentMasksInInventory() >= MOON_MASKS_COUNT && En_Js_AreAllChildrenDone())
        return MOON_MASKS_COUNT;
    }
    const u32 given = En_Js_GetMasks(child);
    s32 count = 0;
    for (s32 mask = 0; mask < MOON_MASKS_COUNT; mask++) {
      if (given & (1 << mask))
        count++;
    }
    return count;
  }

  // The game adds this to the masks already given, and only accepts masks if the sum is enough.
  s32 En_Js_CountGiveableMasks(s32 remaining, u32 child) {
    if (!En_Js_RemembersMasks() || child == 0 || child > MOON_CHILDREN_COUNT)
      return remaining;

    // A child who is done offers to let the player leave instead.
    if (En_Js_CountGivenMasks(child) < En_Js_GetMasksNeeded(child)) {
      const u32 unavailable = En_Js_GetMasks(0) | En_Js_GetMasks(child);
      for (s32 mask = 0; mask < MOON_MASKS_COUNT; mask++) {
        if (!(unavailable & (1 << mask)) && game::HasMask((game::ItemId)((s32)game::ItemId::MaskOfTruth + mask)))
          return MOON_MASKS_COUNT;
      }
    }
    return -MOON_MASKS_COUNT;
  }

  bool En_Js_GiveMask(u32 child, u32 mask) {
    if (!En_Js_RemembersMasks() || child == 0 || child > MOON_CHILDREN_COUNT)
      return true;

    u32& given = gExtSaveData.moonMasksGiven[child - 1];
    if (given & (1 << mask))
      return false;

    given |= 1 << mask;
    return true;
  }

  bool En_Js_ShouldRemoveMoonChild(u32 trialChild) {
    return !En_Js_RemembersMasks() && En_Js_IsChildDone(trialChild) != 0;
  }

  // The game takes back the masks of an unfinished trial child when the player leaves.
  bool En_Js_ShouldKeepMasks(u32 child) {
    return En_Js_RemembersMasks() || En_Js_IsChildDone(child) != 0;
  }
  }
}  // namespace rnd
