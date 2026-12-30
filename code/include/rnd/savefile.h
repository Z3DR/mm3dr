#pragma once

#include "common/bitfield.h"
#include "game/common_data.h"
#include "game/ui/screens/gearscreen.h"
#include "rnd/extdata.h"
#include "z3d/z3DVec.h"

// Increment the version number whenever the ExtSaveData structure is changed
#define EXTSAVEDATA_VERSION 34
#define SAVEFILE_SCENES_DISCOVERED_IDX_COUNT 4
#define SAVEFILE_SPOILER_ITEM_MAX 512
#define SAVEFILE_ENTRANCES_MAX 160

namespace rnd {
  // Inventory slot 10 holds the Magic Bean item; its stack count lives in item_counts[15].
  constexpr u8 kMagicBeanItemSlot = 10;
  constexpr u8 kMagicBeanCountSlot = 15;
  // Vanilla sells beans one at a time and wipes them every cycle. A shuffled bean check is a
  // one-time pickup, so it hands over a full stack instead.
  constexpr u8 kMagicBeanPackSize = 20;

  void SaveFile_MaintainMagicBeans();
  void SaveFile_SkipMinorCutscenes();
  void SaveFile_SetFastAnimationFlags();
  void SaveFile_SetStartingOwlStatues();
  void SaveFile_SetComfortOptions();
  void SaveFile_SetIngameOptions();
  void SaveFile_FillOverWorldMapData();
  u8 SaveFile_GetMedallionCount(void);
  u8 SaveFile_GetStoneCount(void);
  u8 SaveFile_GetDungeonCount(void);
  void SaveFile_SetStartingInventory(void);
  void SaveFile_SetTradeItemAsOwned(u8 itemId);
  void SaveFile_UnsetTradeItemAsOwned(u8 itemId);
  u32 SaveFile_TradeItemIsOwned(u8 itemId);
  void SaveFile_SetOwnedTradeItemEquipped(void);
  void SaveFile_ResetItemSlotsIfMatchesID(u8 itemSlot);
  bool SaveFile_IsValidSettingsHealth(void);
  void SaveFile_InitExtSaveData(u32 fileBaseIndex);
  void SaveFile_SetSceneDiscovered(u16 sceneNum);
  void SaveFile_LoadExtSaveData(u32 saveNumber);
  u8 SaveFile_GetIsSceneDiscovered(u8 sceneNum);
  void SaveFile_SetEntranceDiscovered(u16 row);
  bool SaveFile_GetIsEntranceDiscovered(u16 row);
  extern "C" {
  void SaveFile_Init(game::GlobalContext*, game::SaveFile*);
  void SaveFile_SaveExtSaveData();
  bool SoundEffectsMuted();
  void SaveFile_UpdateBossExtData();
  void SaveFile_RefillPowderKeg();
  }

  typedef struct {
    u32 version;  // Needs to always be the first field of the structure
    u32 playtimeSeconds;
    u32 isNewFile;
    u8 playedSosOnce;
    u8 playedElegyOnce;
    union GivenItemRegister {
      u64 raw;

      BitField<0, 1, u64> enNbGivenItem;
      BitField<1, 1, u64> enAlGivenItem;
      BitField<2, 1, u64> enBabaGivenItem;
      BitField<3, 1, u64> enStoneHeishiGivenItem;
      BitField<4, 1, u64> mummyDaddyGivenItem;
      BitField<5, 1, u64> enGuruGuruGivenItem;
      BitField<6, 1, u64> enYbGivenItem;
      BitField<7, 1, u64> enGegGivenItem;
      BitField<8, 1, u64> enZogGivenItem;
      BitField<9, 1, u64> enGgGivenItem;
      BitField<10, 1, u64> enOsnGivenMask;
      BitField<11, 1, u64> enOsnGivenNotebook;
      BitField<12, 1, u64> enFsnGivenItem;
      BitField<13, 1, u64> enPmGivenItem;
      BitField<14, 1, u64> enSshGivenItem;
      BitField<15, 1, u64> enDnoGivenItem;
      BitField<16, 1, u64> bgDyYoseizoGivenItem;
      BitField<17, 1, u64> enInGivenItem;
      BitField<18, 1, u64> kafeiGivenItem;
      BitField<19, 1, u64> enHgoGivenItem;
      BitField<20, 1, u64> enTruGivenItem;
      BitField<21, 1, u64> enHsGivenItem;
      BitField<22, 1, u64> enMaYtoGivenItem;
      BitField<23, 1, u64> enOskGivenItem;
      BitField<24, 1, u64> enPstGivenItem;
      BitField<25, 2, u64> enKgyGivenItem;
      BitField<27, 1, u64> enGmGivenItem;
      BitField<28, 1, u64> enFsnANMGivenItem;
      BitField<29, 1, u64> enOshGivenItem;
      BitField<30, 1, u64> enGoGivenItem;
      BitField<31, 1, u64> enBoss02GivenItem;
      BitField<32, 2, u64> enGinkoManGivenItem;
      BitField<34, 1, u64> enShnGivenItem;
      BitField<35, 1, u64> enObjMoonStoneGivenItem;
      BitField<36, 1, u64> enTownDeedGivenItem;
      BitField<37, 1, u64> enSwampDeedGivenItem;
      BitField<38, 1, u64> enMtnDeedGivenItem;
      BitField<39, 1, u64> enOcnDeedGivenItem;
      BitField<40, 1, u64> bottleMilkGiven;
      BitField<41, 1, u64> bottleGoldDustGiven;
      BitField<42, 1, u64> bottleChateuGiven;
      BitField<43, 1, u64> bottleRedPotionGiven;
      BitField<44, 1, u64> bottleMysteryGivenToEnGm;
      BitField<45, 3, u64> progressiveSwordUpgrade;
      BitField<48, 1, u64> enInMysteryMilkGiven;
      BitField<49, 1, u64> roomKeyGiven;
      BitField<50, 1, u64> letterToKafeiGiven;
      BitField<51, 1, u64> letterToMamaGiven;
      BitField<52, 1, u64> pendantGiven;
      BitField<53, 1, u64> enJsGivenItem;
      BitField<54, 1, u64> odolwaDefeated;
      BitField<55, 1, u64> gohtDefeated;
      BitField<56, 1, u64> gyorgDefeated;
      BitField<57, 1, u64> twinmoldDefeated;
      BitField<58, 1, u64> ocarinaOfTimeGiven;
      BitField<59, 1, u64> clockTownFairyGiven;
      BitField<60, 1, u64> clockTownStrayFairyCollected;
      BitField<61, 1, u64> stolenBombBagTaken;
      BitField<62, 1, u64> beanDaddyGivenFreeBean;
      BitField<63, 1, u64> enAkindonutsBombBagGiven;
    };
    GivenItemRegister givenItemChecks;
    union GivenSongRegister {
      u16 raw;

      BitField<0, 1, u16> sonataGiven;
      BitField<1, 1, u16> goronLullabyIntroGiven;
      BitField<2, 1, u16> goronLullabyGiven;
      BitField<3, 1, u16> newWaveBossaNovaGiven;
      BitField<4, 1, u16> elegyOfEmptinessGiven;
      BitField<5, 1, u16> oathToOrderGiven;
      BitField<6, 1, u16> songOfTimeGiven;
      BitField<7, 1, u16> songOfHealingGiven;
      BitField<8, 1, u16> eponasSongGiven;
      BitField<9, 1, u16> songOfSoaringGiven;
      BitField<10, 1, u16> songOfStormsGiven;
      BitField<11, 5, u16> unused;
    };
    GivenSongRegister givenSongChecks;
    union FairyCollectRegister {
      u8 raw;

      BitField<0, 2, u8> nct;
      BitField<2, 1, u8> woodfall;
      BitField<3, 1, u8> snowhead;
      BitField<4, 1, u8> great_bay;
      BitField<5, 1, u8> ikana;
      BitField<6, 2, u8> unused;
    };
    FairyCollectRegister fairyRewards;
    union TingleCollectRegister {
      u8 raw;

      BitField<0, 1, u8> clock_town_map_get;
      BitField<1, 1, u8> woodfall_map_get;
      BitField<2, 1, u8> snowhead_map_get;
      BitField<3, 1, u8> romani_map_get;
      BitField<4, 1, u8> great_bay_map_get;
      BitField<5, 1, u8> stone_tower_map_get;
      BitField<6, 2, u8> unused;
    };
    TingleCollectRegister tingleMaps;
    union CowMilkedRegister {
      u8 raw;

      BitField<0, 1, u8> romani_ranch_one_milked;
      BitField<1, 1, u8> romani_ranch_two_milked;
      BitField<2, 1, u8> romani_ranch_three_milked;
      BitField<3, 1, u8> beneath_the_well_milked;
      BitField<4, 1, u8> termina_field_one_milked;
      BitField<5, 1, u8> termina_field_two_milked;
      BitField<6, 1, u8> great_bay_coast_one_milked;
      BitField<7, 1, u8> great_bay_coast_two_milked;
    };
    CowMilkedRegister cowMilked;
    u32 scenesDiscovered[SAVEFILE_SCENES_DISCOVERED_IDX_COUNT];
    u32 entrancesDiscovered[SAVEFILE_ENTRANCES_MAX / 32];
    u8 itemCollected[SAVEFILE_SPOILER_ITEM_MAX];
    u8 chestRewarded[116][32];  // Reward table that's stored by scene and chest param/flag.
    game::ItemId collectedTradeItems[9];
    u32 dungeonFairyBitfields[4];
    union OptionsRegister {
      u16 raw;
      BitField<0, 2, u16> skipSongReplays;
      BitField<2, 1, u16> muteSoundEffects;
      BitField<3, 1, u16> muteBackgroundMusic;
      BitField<4, 2, u16> shuffleMusic;
      BitField<6, 2, u16> shuffleSFX;
      BitField<8, 1, u16> shuffleFootsteps;
      BitField<9, 1, u16> shuffleLinkVoice;
      BitField<10, 5, u16> tunicColor;
      BitField<15, 1, u16> showSpoilers;
    };
    OptionsRegister options;
    // Beans are wiped from the inventory on every cycle reset. Mirroring the stack here lets
    // SaveFile_MaintainMagicBeans put it back, and keeps planted beans spent.
    u8 magicBeanCount;
    // One bit per global kShopSlots index: the shelf has been bought out. Shop items are
    // repeatable by default, so this is what makes a one-time purchase stay sold out.
    u32 shopSlotsPurchased;
    u8 formTunicColors[3];
    union MiniGameDayRegister {
      u16 raw;
      BitField<0, 1, u16> dayOneHoneyAndDarlingCompleted;
      BitField<1, 1, u16> dayTwoHoneyAndDarlingCompleted;
      BitField<2, 1, u16> dayOneDekuPlaygroundCompleted;
      BitField<3, 1, u16> dayTwoDekuPlaygroundCompleted;
      BitField<4, 1, u16> dayOneLotteryRevealed;
      BitField<5, 1, u16> dayTwoLotteryRevealed;
      BitField<6, 1, u16> dayThreeLotteryRevealed;
      BitField<7, 1, u16> dayOneLotteryCompleted;
      BitField<8, 1, u16> dayTwoLotteryCompleted;
      BitField<9, 1, u16> dayThreeLotteryCompleted;
      BitField<10, 1, u16> zoraJarGameCompleted;
      BitField<11, 1, u16> zoraHallRehearsalCompleted;
      BitField<12, 1, u16> zoraHallLuluBadPhotoCompleted;
      BitField<13, 1, u16> zoraHallLuluGoodPhotoCompleted;
      BitField<14, 2, u16> unused;
    };
    MiniGameDayRegister miniGameCompletion;
    union MiscNpcRegister {
      u8 raw;
      BitField<0, 1, u8> enBjtGivenItem;
      BitField<1, 1, u8> seahorsePhotoGiven;
      BitField<2, 1, u8> rosaSistersHeartPieceGiven;
      BitField<3, 5, u8> unused;
    };
    MiscNpcRegister miscNpcGiven;
    union BoatRideRegister {
      u8 raw;
      // The first ride in each direction on the poisoned swamp's boat runs at a faster speed.
      BitField<0, 1, u8> swampBoatThereFastRideUsed;
      BitField<1, 1, u8> swampBoatBackFastRideUsed;
      BitField<2, 6, u8> unused;
    };
    BoatRideRegister boatRides;
    float storedCameraMultiplier;
    s32 bonkCounter;
    u32 hitCounter;         // Times user has been damaged.
    s32 dmgCounter;         // Amount of hearts damaged. Allows for a total heart down to the 16th.
    u32 moonMasksGiven[8];  // Masks each Moon child was given in any cycle.
  } ExtSaveData;

  extern "C" ExtSaveData gExtSaveData;
}  // namespace rnd
