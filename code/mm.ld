OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(loader_patch)
SECTIONS{

  . = 0x100000;

  .patch_loader 0x100000 : {
    *(.patch_loader)
  }

  .patch_startHeap 0x10001C : {
    *(.patch_startHeap)
  }

  .patch_MainLoop 0x10676C : {
    *(.patch_MainLoop)
  }

  .patch_DecoupleZlZr 0x1166C8 : {
    *(.patch_DecoupleZlZr)
  }

  .patch_DecoupleStartSelect 0x121EE8 : {
    *(.patch_DecoupleStartSelect)
  }

  .patch_AwakeCallback 0x124DE8 : {
    *(.patch_AwakeCallback)
  }

  .patch_SleepQueryCallback 0x124DF0 : {
    *(.patch_SleepQueryCallback)
  }

  .patch_DontSetNextCsIdInGreatBayUntilMikauSaved 0x12A934 : {
    *(.patch_DontSetNextCsIdInGreatBayUntilMikauSaved)
  }

  .patch_EnsureTerminaIsNotFirstCycle 0x12A954 : {
    *(.patch_EnsureTerminaIsNotFirstCycle)
  }

  .patch_MuteOcarinaNotes 0x12B7C0 : {
    *(.patch_MuteOcarinaNotes)
  }

  .patch_Gfx_Update 0x1376DC : {
    *(.patch_Gfx_Update)
  }

  .patch_FixSurroundSound 0x1404E8 : {
    *(.patch_FixSurroundSound)
  }

  .patch_ExtendedObjectClear 0x14CB14 : {
    *(.patch_ExtendedObjectClear)
  }

  .patch_KeepRidingEpona 0x15E334 : {
    *(.patch_KeepRidingEpona)
  }

  .patch_PostActorCalc 0x174E08 : {
    *(.patch_PostActorCalc)
  }

  .patch_ResetCycleFlagOnMoonCrash 0x1851C0 : {
    *(.patch_ResetCycleFlagOnMoonCrash)
  }

  .patch_GiantsChamberExit 0x185EA4 : {
    *(.patch_GiantsChamberExit)
  }

  .patch_RemoveCouplesMaskMessage 0x1867C4 : {
    *(.patch_RemoveCouplesMaskMessage)
  }

  .patch_OverrideSoHAndSongText 0x186810 : {
    *(.patch_OverrideSoHAndSongText)
  }

  .patch_OverrideBombersNotebook 0x186ACC : {
    *(.patch_OverrideBombersNotebook)
  }

  .patch_KeepBowOnEpona 0x188794 : {
    *(.patch_KeepBowOnEpona)
  }

  .patch_SoundEffectFilterOne 0x197FC8 : {
    *(.patch_SoundEffectFilterOne)
  }

  .patch_UseFDAnywhere 0x1B1244 : {
    *(.patch_UseFDAnywhere)
  }

  .patch_OverrideCutsceneNextEntrance 0x1B1834 : {
    *(.patch_OverrideCutsceneNextEntrance)
  }

  .patch_RemoveMysteryMilkTimer 0x1B7A54 : {
    *(.patch_RemoveMysteryMilkTimer)
  }

  .patch_GetCustomText 0x1BDE78 : {
    *(.patch_GetCustomText)
  }

  .patch_RemoveMysteryMilkFlagCheck 0x1C987C : {
    *(.patch_RemoveMysteryMilkFlagCheck)
  }

  .patch_DoNotGiveSwordBackOnReset 0x1C98DC : {
    *(.patch_DoNotGiveSwordBackOnReset)
  }

  .patch_DoNotRemoveTradeItems 0x1C9AA8 : {
    *(.patch_DoNotRemoveTradeItems)
  }

  .patch_DoNotRemoveSkulltulaTokens 0x1C9B60 : {
    *(.patch_DoNotRemoveSkulltulaTokens)
  }

  .patch_DoNotRemoveKeys 0x1C9B94 : {
    *(.patch_DoNotRemoveKeys)
  }

  .patch_AdjustFairyHeartText 0x1CEF54 : {
    *(.patch_AdjustFairyHeartText)
  }

  .patch_OverrideBomberTextID 0x1D2764 : {
    *(.patch_OverrideBomberTextID)
  }

  .patch_DisableBomberNotebookAnimations 0x1D2860 : {
    *(.patch_DisableBomberNotebookAnimations)
  }

  .patch_ISGCrouchStabOne 0x1D32E0 : {
    *(.patch_ISGCrouchStabOne)
  }

  .patch_RemoveMysteryMilkSoSCheck 0x1D79F8 : {
    *(.patch_RemoveMysteryMilkSoSCheck)
  }

  .patch_CheckExtForSongOfTime 0x1D7FEC : {
    *(.patch_CheckExtForSongOfTime)
  }

  .patch_RemoveDekuMaskCheckSoT 0x1D8008 : {
    *(.patch_RemoveDekuMaskCheckSoT)
  }

  .patch_DoNotForceMaskChange 0x1DB314 : {
    *(.patch_DoNotForceMaskChange)
  }

  .patch_HandleFastMaskTransforms 0x1DB744 : {
    *(.patch_HandleFastMaskTransforms)
  }

  .patch_ISGCrouchStabTwo 0x1DBEA4 : {
    *(.patch_ISGCrouchStabTwo)
  }

  .patch_MusicOverridePlay 0x1DC950 : {
    *(.patch_MusicOverridePlay)
  }

  .patch_RemoveMysteryMilkUsabilityCheck 0x1E04D8 : {
    *(.patch_RemoveMysteryMilkUsabilityCheck)
  }

  .patch_SfxStopById 0x1E1288 : {
    *(.patch_SfxStopById)
  }

  .patch_OcarinaDive 0x1E1F0C : {
    *(.patch_OcarinaDive)
  }

  .patch_BypassMaskEquipmentChecks 0x1E770C : {
    *(.patch_BypassMaskEquipmentChecks)
  }

  .patch_SpawnFastElegyStatues 0x1E9FB8 : {
    *(.patch_SpawnFastElegyStatues)
  }

  .patch_FastTransformPatchOne 0x1EB3B8 : {
    *(.patch_FastTransformPatchOne)
  }

  .patch_FastTransformPatchTwo 0x1EB488 : {
    *(.patch_FastTransformPatchTwo)
  }

  .patch_FastTransformPatchThree 0x1EB510 : {
    *(.patch_FastTransformPatchThree)
  }

  .patch_RemoveFastTransformSound 0x1EB588 : {
    *(.patch_RemoveFastTransformSound)
  }

  .patch_FastTransformCutsceneSkipBtns 0x1EB660 : {
    *(.patch_FastTransformCutsceneSkipBtns)
  }

  .patch_FastTransformPatchFour 0x1EC420 : {
    *(.patch_FastTransformPatchFour)
  }

  .patch_FastTransformPatchFive 0x1EC524 : {
    *(.patch_FastTransformPatchFive)
  }

  .patch_BypassFirstPersonModeChecks 0x1EDFB4 : {
    *(.patch_BypassFirstPersonModeChecks)
  }

  .patch_ZoraInWaterFastSwim 0x1F0C78 : {
    *(.patch_ZoraInWaterFastSwim)
  }

  .patch_CheckCurrentInventoryOverrideItem 0x1F3D5C : {
    *(.patch_CheckCurrentInventoryOverrideItem)
  }

  .patch_LinkEditAndRetrieveCMB 0x1F61C0 : {
    *(.patch_LinkEditAndRetrieveCMB)
  }

  .patch_RemoveGoronRollChecksWithoutMask 0x1F78CC : {
    *(.patch_RemoveGoronRollChecksWithoutMask)
  }

  .patch_SoundEffectFilterThree 0x1FDE34 : {
    *(.patch_SoundEffectFilterThree)
  }

  .patch_EditDrawGetItemBeforeModelSpawn 0x1FF044 : {
    *(.patch_EditDrawGetItemBeforeModelSpawn)
  }

  .patch_EditDrawGetItemAfterModelSpawn 0x1FF130 : {
    *(.patch_EditDrawGetItemAfterModelSpawn)
  }

  .patch_FifthZoraSwimCheck 0x1FFA84 : {
    *(.patch_FifthZoraSwimCheck)
  }

  .patch_UseZoraASwimSecond 0x1FFD74 : {
    *(.patch_UseZoraASwimSecond)
  }

  .patch_ThirdZoraSwimCheck 0x1FFDBC : {
    *(.patch_ThirdZoraSwimCheck)
  }

  .patch_CheckMagicForZoraFastSwim 0x1FFDE8 : {
    *(.patch_CheckMagicForZoraFastSwim)
  }

  .patch_FixRemovingOcarinaFromInventory 0x201064 : {
    *(.patch_FixRemovingOcarinaFromInventory)
  }

  .patch_storeObjectIdForExtendedObject 0x203C44 : {
    *(.patch_storeObjectIdForExtendedObject)
  }

  .patch_ModelSpawnGetObjectStatus 0x203CF8 : {
    *(.patch_ModelSpawnGetObjectStatus)
  }

  .patch_BlastMaskCooldown 0x2047FC : {
    *(.patch_BlastMaskCooldown)
  }

  .patch_ZoraBarrierCheckMagicAcquired 0x207230 : {
    *(.patch_ZoraBarrierCheckMagicAcquired)
  }

  .patch_RemoveRSHealthOne 0x20826C : {
    *(.patch_RemoveRazordSwordHealth)
  }

  .patch_RemoveRSHealthTwo 0x20843C : {
    *(.patch_RemoveRazordSwordHealthTwo)
  }

  .patch_PlayerCountBonks 0x20FC34 : {
    *(.patch_PlayerCountBonks)
  }

  .patch_AfterPlayerFaceTexAnims 0x216FA4 : {
    *(.patch_AfterPlayerFaceTexAnims)
  }

  .patch_FixOcarinaStandingIssue 0x21CBC4 : {
    *(.patch_FixOcarinaStandingIssue)
  }

  .patch_OverrideItemIdIndex 0x21D124 : {
    *(.patch_OverrideItemIdIndex)
  }

  .patch_ApplyDamageMultiplier 0x21E528 : {
    *(.patch_ApplyDamageMultiplier)
  }

  .patch_ChangeTriggerAandRToA 0x220EFC : {
    *(.patch_ChangeTriggerAandRToA)
  }

  .patch_FourthZoraSwimCheck 0x220F2C : {
    *(.patch_FourthZoraSwimCheck)
  }

  .patch_FirstZoraSwimCheck 0x220F60 : {
    *(.patch_FirstZoraSwimCheck)
  }

  .patch_SecondZoraSwimCheck 0x2210DC : {
    *(.patch_SecondZoraSwimCheck)
  }

  .patch_MuteSoundEffectTwo 0x22621C : {
    *(.patch_MuteSoundEffectTwo)
  }

  .patch_RemoveRemainsStateCheck 0x22B7BC : {
    *(.patch_RemoveRemainsStateCheck)
  }

  .patch_ChangeDrawItemIndex 0x22F24C : {
    *(.patch_ChangeDrawItemIndex)
  }

  .patch_ChangeDrawItemIndexSecond 0x22F474 : {
    *(.patch_ChangeDrawItemIndexSecond)
  }

  .patch_FastChestOne 0x22F524 : {
    *(.patch_FastChestOne)
  }

  .patch_OverrideTextID 0x2310FC : {
    *(.patch_OverrideTextID)
  }

  .patch_OverrideItemID 0x231108 : {
    *(.patch_OverrideItemID)
  }

  .patch_SongOfTimeCheckExtData 0x2311A4 : {
    *(.patch_SongOfTimeCheckExtData)
  }

  .patch_ForceSwordUpgradeOnHuman 0x233D88 : {
    *(.patch_ForceSwordUpgradeOnHuman)
  }

  .patch_CheckDungeonItems 0x233F30 : {
    *(.patch_CheckDungeonItems)
  }

  .patch_CheckDungeonSmallKeys 0x233F4C : {
    *(.patch_CheckDungeonSmallKeys)
  }

  .patch_OverrideRemainGetItem 0x2347FC : {
    *(.patch_OverrideRemainGetItem)
  }

  .patch_DisableMilkTimer 0x234BFC : {
    *(.patch_DisableMilkTimer)
  }

  .patch_RemoveRSHealthThree 0x235800 : {
    *(.patch_RemoveRazordSwordHealthThree)
  }

  .patch_MuteStreamPlay 0x23922C : {
    *(.patch_MuteStreamPlay)
  }

  .patch_RemoveAddingSkulltulaTokenIfOverridden 0x23975C : {
    *(.patch_RemoveAddingSkulltulaTokenIfOverridden)
  }

  .patch_LinkIncreaseHitCounter 0x23986C : {
    *(.patch_LinkIncreaseHitCounter)
  }

  .patch_ExitListNextEntrance 0x23A9B4 : {
    *(.patch_ExitListNextEntrance)
  }

  .patch_ExitListIndirectEntrance 0x23A9F0 : {
    *(.patch_ExitListIndirectEntrance)
  }

  .patch_BlueWarpDestination 0x345DF0 : {
    *(.patch_BlueWarpDestination)
  }

  .patch_GreatBayTempleExitNextEntrance 0x343DBC : {
    *(.patch_GreatBayTempleExitNextEntrance)
  }

  .patch_PotionShopExit 0x26ADD0 : {
    *(.patch_PotionShopExit)
  }

  .patch_SmithyExit 0x286644 : {
    *(.patch_SmithyExit)
  }

  .patch_HoneyAndDarlingExit 0x2B513C : {
    *(.patch_HoneyAndDarlingExit)
  }

  .patch_EnteringLocation 0x23AA54 : {
    *(.patch_EnteringLocation)
  }

  .patch_EnJgHasMetGoronChild 0x24432C : {
    *(.patch_EnJgHasMetGoronChild)
  }

  .patch_LullabyIntroCheckEnJg 0x244378 : {
    *(.patch_LullabyIntroCheckEnJg)
  }

  .patch_LullabyCheckEnJg 0x244380 : {
    *(.patch_LullabyCheckEnJg)
  }

  .patch_AveilExit 0x258150 : {
    *(.patch_AveilExit)
  }

  .patch_StrayFairyCollectOverride 0x25A6E8 : {
    *(.patch_StrayFairyCollectOverride)
  }

  .patch_StrayFairyClockTownCollect 0x25A7A0 : {
    *(.patch_StrayFairyClockTownCollect)
  }

  .patch_EnOsnCheckSoHExtData 0x268030 : {
    *(.patch_EnOsnCheckSoHExtData)
  }

  .patch_TwinmoldConsistentDamage 0x28E544 : {
    *(.patch_TwinmoldConsistentDamage)
  }

  .patch_BeanDaddyCheckExtData 0x29A44C : {
    *(.patch_BeanDaddyCheckExtData)
  }

  .patch_UpdateBossLairExtData 0x29CF30 : {
    *(.patch_UpdateBossLairExtData)
  }

  /*2bec9c GOOD DREAM */
  /*
  .patch_RemoveMeetMaskCutScene 0x2bec9c : {
    *(.patch_RemoveMeetMaskCutScene)
  } */

  .patch_DekuPlaygroundExitNextEntrance 0x2AA3C4 : {
    *(.patch_DekuPlaygroundExitNextEntrance)
  }

  .patch_MoonChildExit 0x2ABE68 : {
    *(.patch_MoonChildExit)
  }

  .patch_FasterBlockMovement 0x2AC634 : {
    *(.patch_FasterBlockMovement)
  }

  .patch_EnInGormanMilkRaceChoice 0x2B068C : {
    *(.patch_EnInGormanMilkRaceChoice)
  }

  .patch_EnInGormanMilkFirstChoice 0x2B0C64 : {
    *(.patch_EnInGormanMilkFirstChoice)
  }

  .patch_EnInGormanMilkSecondChoice 0x2B104C : {
    *(.patch_EnInGormanMilkSecondChoice)
  }

  .patch_EnInGormanMilkRepeatChoice 0x2B13D0 : {
    *(.patch_EnInGormanMilkRepeatChoice)
  }

  .patch_GiveTempSwordForHandD 0x2B523C : {
    *(.patch_GiveTempSwordForHandD)
  }

  .patch_EnGirlA_Randomize 0x2B8204 : {
    *(.patch_EnGirlA_Randomize)
  }

  .patch_BeanDaddyCustomSoldOutText 0x2B9A04 : {
    *(.patch_BeanDaddyCustomSoldOutText)
  }

  .patch_KotakeMushroomSale 0x2BB380 : {
    *(.patch_KotakeMushroomSale)
  }

  .patch_PirateFighterExit 0x2C6D00 : {
    *(.patch_PirateFighterExit)
  }

  .patch_CheckIfLinkIsFD 0x2C91D4 : {
    *(.patch_CheckIfLinkIsFD)
  }

  .patch_GaboraCheckExtDataNotSword 0x2CBB14 : {
    *(.patch_GaboraCheckExtDataNotSword)
  }

  .patch_DoNotRemoveSwordGaboraOne 0x2CBCB0 : {
    *(.patch_DoNotRemoveSwordGabora)
  }

  .patch_DoNotRemoveSwordGaboraTwo 0x2CBCC0 : {
    *(.patch_DoNotRemoveSwordGaboraTwo)
  }

  .patch_DmSktOcarinaAnimationPatchOne 0x2CC87C : {
    *(.patch_DmSktOcarinaAnimationPatchOne)
  }

  .patch_DmSktOcarinaAnimationPatchTwo 0x2CC8B0 : {
    *(.patch_DmSktOcarinaAnimationPatchTwo)
  }

  .patch_DmSktOcarinaAnimationPatchThree 0x2CC8E4 : {
    *(.patch_DmSktOcarinaAnimationPatchThree)
  }

  .patch_DmSktOcarinaAnimationPatchFour 0x2CC904 : {
    *(.patch_DmSktOcarinaAnimationPatchFour)
  }

  .patch_FasterBlockMovementBack 0x2D0C0C : {
    *(.patch_FasterBlockMovementBack)
  }

  .patch_BusinessScrubBombBagPurchased 0x2D7D2C : {
    *(.patch_BusinessScrubBombBagPurchased)
  }

  .patch_BusinessScrubBombBagPurchasedTwo 0x2D7FFC : {
    *(.patch_BusinessScrubBombBagPurchasedTwo)
  }

  .patch_TingleCheckClocktownMap 0x2DABD0 : {
    *(.patch_TingleCheckClocktownMap)
  }

  .patch_TingleCheckWoodfallMap 0x2DABE4 : {
    *(.patch_TingleCheckWoodfallMap)
  }

  .patch_TingleCheckSnowheadMap 0x2DABF8 : {
    *(.patch_TingleCheckSnowheadMap)
  }

  .patch_TingleCheckRomaniMap 0x2DAC0C : {
    *(.patch_TingleCheckRomaniMap)
  }

  .patch_TingleCheckGreatBayMap 0x2DAC20 : {
    *(.patch_TingleCheckGreatBayMap)
  }

  .patch_TingleCheckStoneTowerMap 0x2DAC30 : {
    *(.patch_TingleCheckStoneTowerMap)
  }

  .patch_RemoveTempSwordForHandD 0x2DDAF0 : {
    *(.patch_RemoveTempSwordForHandD)
  }

  .patch_RemoveGoronMaskCheckDarmani 0x2DE788 : {
    *(.patch_RemoveGoronMaskCheckDarmani)
  }

  .patch_RemoveMoonChild 0x2E0ECC : {
    *(.patch_RemoveMoonChild)
  }

  .patch_KeepTrialChildMasks 0x2E1170 : {
    *(.patch_KeepTrialChildMasks)
  }

  .patch_EnMa4ExtDataCheckOne 0x2E3784 : {
    *(.patch_EnMa4ExtDataCheckOne)
  }

  .patch_EnMa4ExtDataCheckThree 0x2E3CD0 : {
    *(.patch_EnMa4ExtDataCheckThree)
  }

  .patch_EnMa4ExtDataCheckTwo 0x2E3D94 : {
    *(.patch_EnMa4ExtDataCheckTwo)
  }

  .patch_CountGivenMasks 0x2F217C : {
    *(.patch_CountGivenMasks)
  }

  .patch_FixFDObservatoryText 0x30A3B0 : {
    *(.patch_FixFDObservatoryText)
  }

  .patch_FixFDObservatoryTextTwo 0x30A4A0 : {
    *(.patch_FixFDObservatoryTextTwo)
  }

  .patch_GiveMaskToMoonChild 0x30F2C4 : {
    *(.patch_GiveMaskToMoonChild)
  }

  .patch_EnJsSoftlockOnCustomText 0x30FABC : {
    *(.patch_EnJsSoftlockOnCustomText)
  }

  .patch_SaveExtDataOnOwl 0x317004 : {
    *(.patch_SaveExtDataOnOwl)
  }

  /*We do not want to intersect with ext saves for moon edge cases.
  * So we will make a separate patch an instruction down.*/
  .patch_ObjWarpstoneExitMoon 0x317030 : {
    *(.patch_ObjWarpstoneExitMoon)
  }

  .patch_IceArrowsAnywhere 0x31874C : {
    *(.patch_IceArrowsAnywhere)
  }

  .patch_ClockTowerRooftopTimer 0x31AE94 : {
    *(.patch_ClockTowerRooftopTimer)
  }

  .patch_DmStkInitOcarinaPatch 0x31AEC4 : {
    *(.patch_DmStkInitOcarinaPatch)
  }

  .patch_changeChestTypeToMatchContents 0x31CE0C : {
    *(.patch_changeChestTypeToMatchContents)
  }

  .patch_AdjustMapAndCompassChests 0x31CE9C : {
    *(.patch_AdjustMapAndCompassChests)
  }

  .patch_EnMnkSongOverride 0x325D58 : {
    *(.patch_EnMnkSongOverride)
  }

  .patch_RemoveSongCheckKaepora 0x326ED0 : {
    *(.patch_RemoveSongCheckKaepora)
  }

  .patch_RemoveSoSCheckKaepora 0x326EF8 : {
    *(.patch_RemoveSoSCheckKaepora)
  }

  .patch_RemoveZoraMaskCheckMikau 0x32BBB8 : {
    *(.patch_RemoveZoraMaskCheckMikau)
  }

  .patch_EnPmOverrideHatModel 0x333100 : {
    *(.patch_EnPmOverrideHatModel)
  }

  .patch_PirateGuardExit 0x33FA0C : {
    *(.patch_PirateGuardExit)
  }

  .patch_PirateGuardChaseExit 0x33FC18 : {
    *(.patch_PirateGuardChaseExit)
  }

  .patch_EnRzHeartPieceFlag 0x33FD68 : {
    *(.patch_EnRzHeartPieceFlag)
  }

  .patch_BlueWarpResetPlayerForm 0x345D44 : {
    *(.patch_BlueWarpResetPlayerForm)
  }

  .patch_GiantChamberCutsceneOrder 0x345D78 : {
    *(.patch_GiantChamberCutsceneOrder)
  }

  .patch_AromaItemCheck 0x35091C : {
    *(.patch_AromaItemCheck)
  }

  .patch_CheckMoTRequirement 0x35C428 : {
    *(.patch_CheckMoTRequirement)
  }

  /* .patch_DmChar05GoronInit 0x3C6D70 : {
    *(.patch_DmChar05GoronInit)
  } */

  .patch_TrialChildExit 0x384CE0 : {
    *(.patch_TrialChildExit)
  }

  .patch_OverrideRemainSpawn 0x389E7C : {
    *(.patch_OverrideRemainSpawn)
  }

  .patch_RemoveWoodfallClearConditionFromBoatHouse 0x39655C : {
    *(.patch_RemoveWoodfallClearConditionFromBoatHouse)
  }

  .patch_DrawGiantAfterMoonCutscene 0x39A53C : {
    *(.patch_DrawGiantAfterMoonCutscene)
  }

  .patch_EnKujiyaSetLotteryBitRevealed 0x39D7D0 : {
    *(.patch_EnKujiyaSetLotteryBitRevealed)
  }

  .patch_MusicBoxHouseExit 0x3A30B8 : {
    *(.patch_MusicBoxHouseExit)
  }

  .patch_DmChar03ModelDraw 0x3B9254 : {
    *(.patch_DmChar03ModelDraw)
  }

  .patch_OverrideGreatFairySpawn 0x3BEC84 : {
    *(.patch_OverrideGreatFairySpawn)
  }

  .patch_OverrideFairyGiveItem 0x3BECAC : {
    *(.patch_OverrideFairyGiveItem)
  }

  .patch_OverrideWalletSpiderHouseTwo 0x3BF078 : {
    *(.patch_OverrideWalletSpiderHouseTwo)
  }

  .patch_CheckOshExtData 0x3BF224 : {
    *(.patch_CheckOshExtData)
  }

  .patch_OverrideWalletSpiderHouse 0x3BF2A8 : {
    *(.patch_OverrideWalletSpiderHouse)
  }

  .patch_DmSktOcarinaAnimationPatchFive 0x3C6780 : {
    *(.patch_DmSktOcarinaAnimationPatchFive)
  }

  .patch_RemainsModelDraw 0x3C7D7C : {
    *(.patch_RemainsModelDraw)
  }

  .patch_ClockTownFairyFountainCheck 0x3CD85C : {
    *(.patch_ClockTownFairyFountainCheck)
  }

  .patch_EnElfOrgChestCollect 0x3CDE0C : {
    *(.patch_EnElfOrgChestCollect)
  }

  .patch_OverrideItem00Init 0x3D018C : {
    *(.patch_OverrideItem00Init)
  }

  .patch_EnSyatekiManTownPerfectBonus 0x3E4FE0 : {
    *(.patch_EnSyatekiManTownPerfectBonus)
  }

  .patch_OverrideArcheryTownQuiverLimit 0x3E50B8 : {
    *(.patch_OverrideArcheryTownQuiverLimit)
  }

  .patch_OverrideQuiverArcheryTown 0x3E50E4 : {
    *(.patch_OverrideQuiverArchery)
  }

  .patch_EnSyatekiManSwampPerfectBonus 0x3EA214 : {
    *(.patch_EnSyatekiManSwampPerfectBonus)
  }

  .patch_OverrideArcheryTownQuiverLimitTwo 0x3EA278 : {
    *(.patch_OverrideArcheryTownQuiverLimitTwo)
  }

  .patch_OverrideQuiverArcherySwamp 0x3EA2B0 : {
    *(.patch_OverrideQuiverArcheryTwo)
  }

    .patch_DoNotDeleteKafeiGearItem 0x3EC6EC : {
    *(.patch_DoNotDeleteKafeiGearItem)
  }

  .patch_GiveMaskToTrialChild 0x3EB538 : {
    *(.patch_GiveMaskToTrialChild)
  }

  .patch_TingleCheckClocktownMapTwo 0x3F5F00 : {
    *(.patch_TingleCheckClocktownMapTwo)
  }

  .patch_TingleCheckWoodfallMapTwo 0x3F5F10 : {
    *(.patch_TingleCheckWoodfallMapTwo)
  }

  .patch_TingleCheckSnowheadMapTwo 0x3F5F20 : {
    *(.patch_TingleCheckSnowheadMapTwo)
  }

  .patch_TingleCheckRomaniMapTwo 0x3F5F30 : {
    *(.patch_TingleCheckRomaniMapTwo)
  }

  .patch_TingleCheckGreatBayMapTwo 0x3F5F40 : {
    *(.patch_TingleCheckGreatBayMapTwo)
  }

  .patch_TingleCheckStoneTowerMapTwo 0x3F5F50 : {
    *(.patch_TingleCheckStoneTowerMapTwo)
  }

  .patch_BlueWarpAfterItemUseFormReset 0x40DF1C : {
    *(.patch_BlueWarpAfterItemUseFormReset)
  }

  .patch_HMSGiveItem 0x41D018 : {
    *(.patch_HMSGiveItem)
  }

  .patch_GoronMaskModelDraw 0x41D380 : {
    *(.patch_GoronMaskModelDraw)
  }

  .patch_ZoraMaskModelDraw 0x41D4E8 : {
    *(.patch_ZoraMaskModelDraw)
  }

  .patch_GibdoMaskModelDraw 0x41D654 : {
    *(.patch_GibdoMaskModelDraw)
  }

  .patch_CoupleMaskModelDraw 0x41D7F4 : {
    *(.patch_CoupleMaskModelDraw)
  }

  .patch_BombersNotebookModelDraw 0x41D994 : {
    *(.patch_BombersNotebookModelDraw)
  }

  .patch_GoronMaskGiveItem 0x41DAB0 : {
    *(.patch_GoronMaskGiveItem)
  }

  .patch_ZoraMaskGiveItem 0x41DB80 : {
    *(.patch_ZoraMaskGiveItem)
  }

  .patch_GibdoMaskGiveItem 0x41DC48 : {
    *(.patch_GibdoMaskGiveItem)
  }

  .patch_BankTierTwoCurrent 0x426AD0 : {
    *(.patch_BankTierTwoCurrent)
  }

  .patch_BankTierTwoPrevious 0x426AE0 : {
    *(.patch_BankTierTwoPrevious)
  }

  .patch_BankTierThreeThreshold 0x426AF4 : {
    *(.patch_BankTierThreeThreshold)
  }

  .patch_OverrideItem00Draw 0x42886C : {
    *(.patch_OverrideItem00Draw)
  }

  .patch_OverrideSoSGiveItem 0x43FB64 : {
    *(.patch_OverrideSoSGiveItem)
  }

  .patch_FierceDeityArcheryFix 0x4427E8 : {
    *(.patch_FierceDeityArcheryFix)
  }

  .patch_EnZotJarGameTextIdSwitch 0x447408 : {
    *(.patch_EnZotJarGameTextIdSwitch)
  }

  .patch_EnZotJarGameTextIdCheckOne 0x447460 : {
    *(.patch_EnZotJarGameTextIdCheckOne)
  }

  .patch_EnZotJarGameTextIdCheckTwo 0x44747C : {
    *(.patch_EnZotJarGameTextIdCheckTwo)
  }

  .patch_EnZotJarGameTextIdNext 0x447504 : {
    *(.patch_EnZotJarGameTextIdNext)
  }

  .patch_EnZotJarGameRewardText 0x447514 : {
    *(.patch_EnZotJarGameRewardText)
  }

  .patch_EnZotJarGameReward 0x447574 : {
    *(.patch_EnZotJarGameReward)
  }

  .patch_EnZotJarGameRewardDoneText 0x447578 : {
    *(.patch_EnZotJarGameRewardDoneText)
  }

  .patch_OverrideBankerWalletReward 0x459044 : {
    *(.patch_OverrideProgessiveWalletTwo)
  }

  .patch_CheckMasksOnMoon 0x46AA48 : {
    *(.patch_CheckMasksOnMoon)
  }

  .patch_CountGiveableMasks 0x46AA50 : {
    *(.patch_CountGiveableMasks)
  }

  .patch_CouplesMaskGiveItem 0x46E228 : {
    *(.patch_CouplesMaskGiveItem)
  }

  .patch_CameraSpeedAdjustmentOne 0x46FC3C : {
    *(.patch_CameraSpeedAdjustmentOne)
  }

  .patch_CameraSpeedAdjustmentTwo 0x46FC68 : {
    *(.patch_CameraSpeedAdjustmentTwo)
  }

  .patch_DoNotDeleteOceanTitleDeed 0x477740 : {
    *(.patch_DoNotDeleteOceanTitleDeed)
  }

  .patch_LoadExtData 0x48C760 : {
    *(.patch_LoadExtData)
  }

  .patch_IncomingGetItemID 0x4B1394 : {
    *(.patch_IncomingGetItemID)
  }

  .patch_RemoveJimWhenExitingHideout 0x4B6964 : {
    *(.patch_RemoveJimWhenExitingHideout)
  }

  .patch_ObjMoonStoneDraw 0x4CEE88 : {
    *(.patch_ObjMoonStoneDraw)
  }

  .patch_FishHeartDraw 0x50C1E4 : {
    *(.patch_FishHeartDraw)
  }

  .patch_AfterInvalidatingRoomObjects 0x50E6CC : {
    *(.patch_AfterInvalidatingRoomObjects)
  }

  .patch_AfterObjectListCommand 0x50E73C : {
    *(.patch_AfterObjectListCommand)
  }

  .patch_SkulltulaOverrideOne 0x529F94 : {
    *(.patch_SkulltulaOverrideOne)
  }

  .patch_SkulltulaOverrideTwo 0x52A044 : {
    *(.patch_SkulltulaOverrideTwo)
  }

  .patch_ObjBoatTimeSpeedOne 0x52DBA4 : {
    *(.patch_ObjBoatTimeSpeedOne)
  }

  .patch_ObjBoatRideFinished 0x52DBD0 : {
    *(.patch_ObjBoatRideFinished)
  }

  .patch_ObjBoatTimeSpeedTwo 0x52DC0C : {
    *(.patch_ObjBoatTimeSpeedTwo)
  }

  .patch_EnTabGetSaleScript 0x52FA34 : {
    *(.patch_EnTabGetSaleScript)
  }

  .patch_EnBjtDoNotRemoveTradeItem 0x530C90 : {
    *(.patch_EnBjtDoNotRemoveTradeItem)
  }

  .patch_StrayFairyCollectMessage 0x5410C0 : {
    *(.patch_StrayFairyCollectMessage)
  }

  .patch_EnGkCheckLullabyRewardGiven 0x546294 : {
    *(.patch_EnGkCheckLullabyRewardGiven)
  }

  .patch_EnBoxCheckIfFairyObtained 0x5758E0 : {
    *(.patch_EnBoxCheckIfFairyObtained)
  }

  .patch_AdjustMoonEntryRequirements 0x576D48 : {
    *(.patch_AdjustMoonEntryRequirements)
  }

  .patch_EnJsVictoryCheck 0x57C178 : {
    *(.patch_EnJsVictoryCheck)
  }

  .patch_ClosingTimeExit 0x58681C : {
    *(.patch_ClosingTimeExit)
  }

  .patch_EnMkNWBNOverride 0x58722C : {
    *(.patch_EnMkNWBNOverride)
  }

  .patch_FastChestTwo 0x588030 : {
    *(.patch_FastChestTwo)
  }

  .patch_RemoveChestGlowFromNonOrnateChests 0x588068 : {
    *(.patch_RemoveChestGlowFromNonOrnateChests)
  }

  .patch_GrottoEntrance 0x58A93C : {
    *(.patch_GrottoEntrance)
  }

  .patch_EnGiantDrawGiantIfMoonRequirementsMet 0x58AB24 : {
    *(.patch_EnGiantDrawGiantIfMoonRequirementsMet)
  }

  .patch_UpdateOcarinaVisibility 0x59AA2C : {
    *(.patch_UpdateOcarinaVisibility)
  }

  .patch_ReadGamePad 0x59BA10 : {
    *(.patch_ReadGamePad)
  }

  .patch_DisableExistingTrigger 0x59BA14 : {
    *(.patch_DisableExistingTrigger)
  }

  .patch_FixOcarinaGearScreenDefault 0x5A5D74 : {
    *(.patch_FixOcarinaGearScreenDefault)
  }

  .patch_FixOcarinaGearScreenDeku 0x5A5DA0 : {
    *(.patch_FixOcarinaGearScreenDeku)
  }

  .patch_FixOcarinaGearScreenGoron 0x5A5DF0 : {
    *(.patch_FixOcarinaGearScreenGoron)
  }

  .patch_FixOcarinaGearScreenZora 0x5A5E40 : {
    *(.patch_FixOcarinaGearScreenZora)
  }

  .patch_FixOcarinaGearScreenZoraTwo 0x5A5E54 : {
    *(.patch_FixOcarinaGearScreenZoraTwo)
  }

  .patch_SwapStoredTradeItems 0x5A6B44 : {
    *(.patch_SwapStoredTradeItems)
  }

  .patch_ShorterAnimationOpen 0x5B1758 : {
    *(.patch_ShorterAnimationOpenOne)
  }

  .patch_ShorterAnimationNewTextOne 0x5B1780 : {
    *(.patch_ShorterAnimationOpenTwo)
  }

  .patch_ShorterAnimationFail 0x5B183C : {
    *(.patch_ShorterAnimationFail)
  }

  .patch_ShorterAnimationNewTextTwo 0x5B1A7C : {
    *(.patch_ShorterAnimationOpenThree)
  }

  .patch_ShorterAnimationUnk 0x5B1A80 : {
    *(.patch_ShorterAnimationOpenFour)
  }

  .patch_ShorterAnimationMainText 0x5B1A8C : {
    *(.patch_ShorterAnimationOpenFive)
  }

  .patch_ShorterAnimationStateFailed 0x5B1A90 : {
    *(.patch_ShorterAnimationOpenSix)
  }

  .patch_SfxIsPlayingById 0x5B4AD8 : {
    *(.patch_SfxIsPlayingById)
  }

  /*0x05ffc70*/ /*0x177ddc*/ /*0x5bbab8 */ /* 0x5b8b24 */
  .patch_SaveFile_init 0x5B8B24 : {
    *(.patch_SaveFile_init)
  }

  .patch_ItemCloseOnSelect 0x5C19E4 : {
    *(.patch_ItemCloseOnSelect)
  }

  .patch_HandleOcarinaHooks 0x604D8C : {
    *(.patch_HandleOcarinaHooks)
  }

  .patch_SkipSongReplayA 0x604ED4 : {
    *(.patch_SkipSongReplayA)
  }

  .patch_SkipSongReplayB 0x605074 : {
    *(.patch_SkipSongReplayB)
  }

  .patch_OverrideGetSongItem 0x60597C : {
    *(.patch_OverrideGetSongItem)
  }

  .patch_FDOpenDungeonDoors 0x68D9C0 : {
    *(.patch_FDOpenDungeonDoors)
  }

  .patch_FDClimbingAnimationFixOne 0x68DA90 : {
    *(.patch_FDClimbingAnimationFixOne)
  }

  .patch_FDClimbingAnimationFixTwo 0x68DAB4 : {
    *(.patch_FDClimbingAnimationFixTwo)
  }

  .patch_FDDoorCrashOne 0x68E0E4 : {
    *(.patch_FDDoorCrashOne)
  }

  .patch_FDDoorCrashTwo 0x68E0F0 : {
    *(.patch_FDDoorCrashTwo)
  }

  .patch_FDDoorCrashThree 0x68E114 : {
    *(.patch_FDDoorCrashThree)
  }

  .patch_FDDoorCrashFour 0x68E120 : {
    *(.patch_FDDoorCrashFour)
  }

  . = 0x61CD8C;
	/* Addr already 4 byte aligned! */
	/* . = ALIGN(4); */
	.loader : {
		*(.loader*)
	}

  . = 0x007D0000;
  _LD_SYMBOL_TEXT_START = . ;
  .text : {
    __text_start = . ;
		*(.text*)
		__text_end = . ;
		*(.rodata*)
		*(.data*)
		*(.bss*)
		*(COMMON)
}
  _LD_SYMBOL_TEXT_SIZE = __text_end - __text_start;
}