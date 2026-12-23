#include "rnd/gfx.h"

namespace rnd {
  static u8 GfxInit = 0;
  static u32 closingButton = 0;
  static u8 currentSphere = 0;
  static s16 spoilerScroll = 0;

  static s16 allItemsScroll = 0;
  static s16 groupItemsScroll = 0;
  static s16 entrancesScroll = 0;
  static s8 currentItemGroup = 1;

  static s32 curMenuIdx = 0;
  static s16 optionsCursor = 0;
  // Tunic colours subpage on the options page.
  static bool tunicPageOpen = false;
  static s16 tunicCursor = 0;
  static bool showingLegend = false;
  static u64 lastTick = 0;
  static u64 ticksElapsed = 0;
  static bool isAsleep = false;
  static s64 playingOnCitra = 0;
  DungeonInfo rDungeonInfoData[10];

  u32 pressed;
  bool handledInput;
  const char* spoilerCollectionGroupNames[] = {
      "All Item Locations", "Clock Tower",      "South Clock Town",      "Laundry Pool",
      "East Clock Town",    "StockPotInn",      "West Clock Town",       "North Clock Town",
      "Termina Field",      "Southern Swamp",   "Deku Palace",           "Woodfall",
      "Snowhead",           "Mountain Village", "Twin Islands",          "Goron Village",
      "Milk Road",          "Romani Ranch",     "Great Bay Coast",       "Pinnacle Rock",
      "Zora Cape",          "Zora Hall",        "Ikana Canyon",          "Ikana Graveyard",
      "Stone Tower",        "Woodfall Temple",  "Snowhead Temple",       "Great Bay Temple",
      "Stone Tower Temple", "Pirate Fortress",  "Beneath the Well",      "Ikana Castle",
      "Secret Shrine",      "The Moon",         "Swamp Skulltula House", "Ocean Skulltula House",
  };

  static s8 spoilerGroupDungeonIds[] = {
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      DUNGEON_WOODFALL,
      DUNGEON_SNOWHEAD,
      DUNGEON_GREAT_BAY,
      DUNGEON_STONE_TOWER,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
      -1,
  };

  static bool IsDungeonDiscovered(s8 dungeonId) {
    game::SaveData& saveData = game::GetCommonData().save;
    u8 sceneId = 0x0;
    bool hasMap = 0;
    if (dungeonId == DUNGEON_THE_MOON) {
      return false;
    }
    // A dungeon is considered discovered if we've visited the dungeon or have the map,
    // Check for Woodfall Temple Map
    if (dungeonId == DUNGEON_WOODFALL) {
      hasMap = saveData.inventory.woodfall_dungeon_items.map.Value();
      sceneId = 0x1B;
    }
    // Check for Snowhead Temple Map
    else if (dungeonId == DUNGEON_SNOWHEAD) {
      hasMap = saveData.inventory.snowhead_dungeon_items.map.Value();
      sceneId = 0x21;
    }
    // Check for Great Bay Temple Map
    else if (dungeonId == DUNGEON_GREAT_BAY) {
      hasMap = saveData.inventory.great_bay_dungeon_items.map.Value();
      sceneId = 0x49;
    }
    // Check for Stone Tower Temple Map
    else if (dungeonId == DUNGEON_STONE_TOWER) {
      hasMap = saveData.inventory.stone_tower_dungeon_items.map.Value();
      sceneId = 0x16;
    }
    return hasMap == 1 || SaveFile_GetIsSceneDiscovered(sceneId);
  }

  static bool CanShowSpoilerGroup(SpoilerCollectionCheckGroup group) {
    s8 dungeonId = spoilerGroupDungeonIds[group];
    return dungeonId == -1 || IsDungeonDiscovered(dungeonId);
  }

  static bool CanShowShopLocations(u16 locIndex) {
    return gSettingsContext.ingameSpoilers ||
           SaveFile_GetIsSceneDiscovered(gSpoilerData.ItemLocations[locIndex].LocationScene);
  }

  static void Gfx_DrawScrollBar(u16 barX, u16 barY, u16 barSize, u16 currentScroll, u16 maxScroll, u16 pageSize) {
    Draw_DrawRect(barX, barY, SCROLL_BAR_THICKNESS, barSize, COLOR_SCROLL_BAR_BG);

    float thumbSizePercent = pageSize / (float)maxScroll;
    if (thumbSizePercent > 1.0f) {
      thumbSizePercent = 1.0f;
    }
    u16 thumbSize = (u16)(thumbSizePercent * barSize);
    if (thumbSize < SCROLL_BAR_MIN_THUMB_SIZE) {
      thumbSize = SCROLL_BAR_MIN_THUMB_SIZE;
    }
    float barThumbPosPercent = (float)currentScroll / (float)(maxScroll - pageSize);
    u16 barThumbPosY = (u16)(barThumbPosPercent * (barSize - thumbSize));
    Draw_DrawRect(barX, barY + barThumbPosY, SCROLL_BAR_THICKNESS, thumbSize, COLOR_WHITE);
  }

  static void NextItemGroup() {
    groupItemsScroll = 0;
    s8 prevGroup = currentItemGroup;
    do {
      ++currentItemGroup;
      if (currentItemGroup >= SPOILER_COLLECTION_GROUP_COUNT) {
        currentItemGroup = 1;
      }
    } while (gSpoilerData.GroupItemCounts[currentItemGroup] == 0 && currentItemGroup != prevGroup);
  }

  static void PrevItemGroup() {
    groupItemsScroll = 0;
    s8 prevGroup = currentItemGroup;
    do {
      --currentItemGroup;
      if (currentItemGroup < 1) {
        currentItemGroup = SPOILER_COLLECTION_GROUP_COUNT - 1;
      }
    } while (gSpoilerData.GroupItemCounts[currentItemGroup] == 0 && currentItemGroup != prevGroup);
  }

  static bool Gfx_OptionsCursorOpensSubpage(void);

  static void Gfx_DrawButtonPrompts(void) {
    u32 promptY = SCREEN_BOT_HEIGHT - 16;
    u32 textY = promptY - 1;
    // Close prompt, always shown. B goes back in a subpage.
    const bool inSubpage = curMenuIdx == PAGE_OPTIONS && tunicPageOpen;
    Draw_DrawIcon(SCREEN_BOT_WIDTH - 50, promptY, COLOR_BUTTON_B, ICON_BUTTON_B);
    Draw_DrawString(SCREEN_BOT_WIDTH - 38, textY, COLOR_TITLE, inSubpage ? "Back" : "Close");

    static const u8 buttonSpacing = 12;
    u16 offsetX = 10;
    const char* nextStr = NULL;

    if (curMenuIdx == PAGE_OPTIONS) {
      Draw_DrawIcon(offsetX, promptY, COLOR_WHITE, ICON_BUTTON_DPAD);
      offsetX += buttonSpacing;
      nextStr = "Select/Change";
      Draw_DrawString(offsetX, textY, COLOR_TITLE, nextStr);
      offsetX += (strlen(nextStr) + 1) * SPACING_X;
      Draw_DrawIcon(offsetX, promptY, COLOR_BUTTON_A, ICON_BUTTON_A);
      offsetX += buttonSpacing;
      const bool onSubpageRow = !inSubpage && Gfx_OptionsCursorOpensSubpage();
      Draw_DrawString(offsetX, textY, COLOR_TITLE, onSubpageRow ? "Open" : "Change");
    } else if (curMenuIdx == PAGE_DUNGEONITEMS) {
      Draw_DrawIcon(offsetX, promptY, COLOR_BUTTON_A, ICON_BUTTON_A);
      offsetX += buttonSpacing;
      Draw_DrawString(offsetX, textY, COLOR_TITLE, "Toggle Legend");
    } else if (curMenuIdx == PAGE_SPHERES) {
      Draw_DrawIcon(offsetX, promptY, COLOR_WHITE, ICON_BUTTON_DPAD);
      offsetX += buttonSpacing;
      Draw_DrawString(offsetX, textY, COLOR_TITLE, "Browse spoiler log");
    } else if (curMenuIdx == PAGE_ITEMTRACKER_ALL || curMenuIdx == PAGE_ITEMTRACKER_GROUPS ||
               curMenuIdx == PAGE_ENTRANCETRACKER_ALL || curMenuIdx == PAGE_ENTRANCETRACKER_GROUPS) {
      Draw_DrawIcon(offsetX, promptY, COLOR_WHITE, ICON_BUTTON_DPAD);
      offsetX += buttonSpacing;
      nextStr = "Browse entries";
      Draw_DrawString(offsetX, textY, COLOR_TITLE, nextStr);
      offsetX += (strlen(nextStr) + 1) * SPACING_X;
      if (curMenuIdx == PAGE_ITEMTRACKER_GROUPS || curMenuIdx == PAGE_ENTRANCETRACKER_GROUPS) {
        Draw_DrawIcon(offsetX, promptY, COLOR_BUTTON_Y, ICON_BUTTON_Y);
        offsetX += 8;
        Draw_DrawString(offsetX, textY, COLOR_TITLE, "/");
        offsetX += 8;
        Draw_DrawIcon(offsetX, promptY, COLOR_BUTTON_A, ICON_BUTTON_A);
        offsetX += buttonSpacing;
        nextStr = "Change group";
        Draw_DrawString(offsetX, textY, COLOR_TITLE, nextStr);
        offsetX += (strlen(nextStr) + 1) * SPACING_X;
      } else if (curMenuIdx == PAGE_ITEMTRACKER_ALL) {
        Draw_DrawIcon(offsetX, promptY, COLOR_BUTTON_A, ICON_BUTTON_A);
        offsetX += buttonSpacing;
        nextStr = "Toggle Legend";
        Draw_DrawString(offsetX, textY, COLOR_TITLE, nextStr);
        offsetX += (strlen(nextStr) + 1) * SPACING_X;
      }
    }
  }

  static void Gfx_UpdatePlayTime(void) {
    u64 currentTick = svcGetSystemTick();
    if (!isAsleep) {
      ticksElapsed += currentTick - lastTick;
      if (ticksElapsed > MAX_TICK_DELTA) {
        // Assume that if more ticks than MAX_TICK_DELTA have passed, it has been a long
        // time since we last checked, which means the the system may have been asleep or the home button pressed.
        // Reset the timer so we don't artificially inflate the play time.
        ticksElapsed = 0;
      } else {
        while (ticksElapsed >= TICKS_PER_SEC) {
          ticksElapsed -= TICKS_PER_SEC;
          ++gExtSaveData.playtimeSeconds;
        }
      }
    }
    lastTick = currentTick;
  }

  static void Gfx_DrawSeedHash(void) {
    u8 offsetY = 0;

    Draw_DrawString(10, 16 + (SPACING_Y * offsetY++), COLOR_TITLE, "Randomizer Version:");
    Draw_DrawFormattedString(10 + (SPACING_X * 4), 16 + (SPACING_Y * offsetY++), COLOR_WHITE, "%s",
                             gSpoilerData.randoVersion);
    offsetY++;

    Draw_DrawFormattedString(10, 16 + (SPACING_Y * offsetY++), COLOR_TITLE, "Seed Hash:");
    for (u32 hashIndex = 0; hashIndex < ARR_SIZE(gSettingsContext.hashIndexes); ++hashIndex) {
      Draw_DrawFormattedString(10 + (SPACING_X * 4), 16 + (SPACING_Y * offsetY++), COLOR_WHITE, "%s",
                               hashIconNames[gSettingsContext.hashIndexes[hashIndex]]);
    }
    offsetY++;

    Draw_DrawString(10, 16 + (SPACING_Y * offsetY++), COLOR_TITLE, "Play time:");
    u32 hours = gExtSaveData.playtimeSeconds / 3600;
    u32 minutes = (gExtSaveData.playtimeSeconds / 60) % 60;
    u32 seconds = gExtSaveData.playtimeSeconds % 60;
    Draw_DrawFormattedString(10 + (SPACING_X * 4), 16 + (SPACING_Y * offsetY++), COLOR_WHITE, "%02u:%02u:%02u", hours,
                             minutes, seconds);
    offsetY++;
  }

  static void Gfx_DrawDungeonItems(void) {
    static const u8 spacingY = 13;
    game::SaveData& saveData = game::GetCommonData().save;
    if (showingLegend) {
      u8 offsetY = 0;

      Draw_DrawString(10, 16 + (spacingY * offsetY++), COLOR_TITLE, "Dungeon Items Legend");
      offsetY++;
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_PINK, ICON_FAIRY);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Stray Fairies: Have / Total");
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_WHITE, ICON_SMALL_KEY);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Small Keys: Have / Found");
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_ICON_BOSS_KEY, ICON_BOSS_KEY);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Boss Key");
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_ICON_MAP, ICON_MAP);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Map");
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_ICON_COMPASS, ICON_COMPASS);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Compass");
      offsetY++;
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_ICON_WOTH, ICON_TRIFORCE);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Way of the Hero");
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_ICON_FOOL, ICON_FOOL);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Barren Location");
      Draw_DrawString(10, 16 + (spacingY * offsetY), COLOR_WHITE, "-");
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Non-WotH / Non-Barren Location");
      offsetY++;
      Draw_DrawIcon(10, 16 + (spacingY * offsetY), COLOR_YELLOW, ICON_SKULLTULA);
      Draw_DrawString(24, 16 + (spacingY * offsetY++), COLOR_WHITE, "Skulltula Token(s)");
      return;
    }
    Draw_DrawString(10, 16, COLOR_TITLE, "Dungeon Items");
    // Draw header icons
    Draw_DrawIcon(182, 16, COLOR_PINK, ICON_FAIRY);
    Draw_DrawIcon(214, 16, COLOR_WHITE, ICON_SMALL_KEY);
    Draw_DrawIcon(240, 16, COLOR_WHITE, ICON_BOSS_KEY);
    Draw_DrawIcon(260, 16, COLOR_WHITE, ICON_MAP);
    Draw_DrawIcon(280, 16, COLOR_WHITE, ICON_COMPASS);
    if (gSettingsContext.compassesShowWotH) {
      Draw_DrawIcon(300, 16, COLOR_WHITE, ICON_TRIFORCE);
    }

    u8 yPos = 30;
    for (u32 dungeonId = 0; dungeonId <= DUNGEON_STONE_TOWER; ++dungeonId) {
      bool hasBossKey = 0;
      if ((dungeonId == DUNGEON_WOODFALL)) {
        hasBossKey = saveData.inventory.woodfall_dungeon_items.boss_key.Value();
      }
      if ((dungeonId == DUNGEON_SNOWHEAD)) {
        hasBossKey = saveData.inventory.snowhead_dungeon_items.boss_key.Value();
      }
      if ((dungeonId == DUNGEON_GREAT_BAY)) {
        hasBossKey = saveData.inventory.great_bay_dungeon_items.boss_key.Value();
      }
      if ((dungeonId == DUNGEON_STONE_TOWER)) {
        hasBossKey = saveData.inventory.stone_tower_dungeon_items.boss_key.Value();
      }
      bool hasCompass = 0;
      if ((dungeonId == DUNGEON_WOODFALL)) {
        hasCompass = saveData.inventory.woodfall_dungeon_items.compass.Value();
      }
      if ((dungeonId == DUNGEON_SNOWHEAD)) {
        hasCompass = saveData.inventory.snowhead_dungeon_items.compass.Value();
      }
      if ((dungeonId == DUNGEON_GREAT_BAY)) {
        hasCompass = saveData.inventory.great_bay_dungeon_items.compass.Value();
      }
      if ((dungeonId == DUNGEON_STONE_TOWER)) {
        hasCompass = saveData.inventory.stone_tower_dungeon_items.compass.Value();
      }
      bool hasMap = 0;
      if ((dungeonId == DUNGEON_WOODFALL)) {
        hasMap = saveData.inventory.woodfall_dungeon_items.map.Value();
      }
      if ((dungeonId == DUNGEON_SNOWHEAD)) {
        hasMap = saveData.inventory.snowhead_dungeon_items.map.Value();
      }
      if ((dungeonId == DUNGEON_GREAT_BAY)) {
        hasMap = saveData.inventory.great_bay_dungeon_items.map.Value();
      }
      if ((dungeonId == DUNGEON_STONE_TOWER)) {
        hasMap = saveData.inventory.stone_tower_dungeon_items.map.Value();
      }

      Draw_DrawString(24, yPos, COLOR_WHITE, DungeonNames[dungeonId]);

      // Stray Fairies
      if (dungeonId <= DUNGEON_STONE_TOWER) {
        u8 straysHave = 0;
        if ((dungeonId == DUNGEON_WOODFALL)) {
          straysHave = saveData.inventory.woodfall_fairies == 255 ? 0 : saveData.inventory.woodfall_fairies;
        }
        if ((dungeonId == DUNGEON_SNOWHEAD)) {
          straysHave = saveData.inventory.snowhead_fairies == 255 ? 0 : saveData.inventory.snowhead_fairies;
        }
        if ((dungeonId == DUNGEON_GREAT_BAY)) {
          straysHave = saveData.inventory.great_bay_fairies == 255 ? 0 : saveData.inventory.great_bay_fairies;
        }
        if ((dungeonId == DUNGEON_STONE_TOWER)) {
          straysHave = saveData.inventory.stone_tower_fairies == 255 ? 0 : saveData.inventory.stone_tower_fairies;
        }
        Draw_DrawFormattedString(170, yPos, straysHave > 0 ? COLOR_WHITE : COLOR_DARK_GRAY, "%02u", straysHave);
        Draw_DrawString(182, yPos, COLOR_WHITE, "/");

        // u8 fairiesFound = Dungeon_FoundSmallKeys(dungeonId);
        // if ((gSettingsContext.keysanity == u8(rnd::KeysanitySetting::KEYSANITY_START_WITH)) &&
        //     (dungeonId <= DUNGEON_STONE_TOWER)) {
        //   keysFound += Dungeon_KeyAmount(dungeonId);
        // } Todo : Stray Fairies - Start With
        u32 straysTotalColor = COLOR_WHITE;
        if ((straysHave >= 15) && IsDungeonDiscovered(dungeonId)) {
          straysTotalColor = COLOR_GREEN;
        } else if (straysHave == 0) {
          straysTotalColor = COLOR_DARK_GRAY;
        }
        Draw_DrawFormattedString(188, yPos, straysTotalColor, "15");
      }

      // Small Keys
      if (dungeonId <= DUNGEON_STONE_TOWER) {
        u8 keysHave = 0;
        if ((dungeonId == DUNGEON_WOODFALL)) {
          keysHave = saveData.inventory.woodfall_temple_keys == 255 ? 0 : saveData.inventory.woodfall_temple_keys;
        }
        if ((dungeonId == DUNGEON_SNOWHEAD)) {
          keysHave = saveData.inventory.snowhead_temple_keys == 255 ? 0 : saveData.inventory.snowhead_temple_keys;
        }
        if ((dungeonId == DUNGEON_GREAT_BAY)) {
          keysHave = saveData.inventory.great_bay_temple_keys == 255 ? 0 : saveData.inventory.great_bay_temple_keys;
        }
        if ((dungeonId == DUNGEON_STONE_TOWER)) {
          keysHave = saveData.inventory.stone_tower_temple_keys == 255 ? 0 : saveData.inventory.stone_tower_temple_keys;
        }
        Draw_DrawFormattedString(208, yPos, keysHave > 0 ? COLOR_WHITE : COLOR_DARK_GRAY, "%d", keysHave);
        Draw_DrawString(214, yPos, COLOR_WHITE, "/");

        u8 keysFound = Dungeon_FoundSmallKeys(dungeonId);
        if ((gSettingsContext.keysanity == u8(rnd::KeysanitySetting::KEYSANITY_START_WITH)) &&
            (dungeonId <= DUNGEON_STONE_TOWER)) {
          keysFound += Dungeon_KeyAmount(dungeonId);
        }
        u32 keysFoundColor = COLOR_WHITE;
        if (keysFound >= Dungeon_KeyAmount(dungeonId) && IsDungeonDiscovered(dungeonId)) {
          keysFoundColor = COLOR_GREEN;
        } else if (keysFound == 0) {
          keysFoundColor = COLOR_DARK_GRAY;
        }
        Draw_DrawFormattedString(220, yPos, keysFoundColor, "%d", keysFound);
      }

      // Boss Key
      if ((dungeonId <= DUNGEON_STONE_TOWER)) {
        Draw_DrawIcon(240, yPos, hasBossKey ? COLOR_ICON_BOSS_KEY : COLOR_DARK_GRAY, ICON_BOSS_KEY);
      }

      // Map and Compasses
      if (dungeonId <= DUNGEON_STONE_TOWER) {
        Draw_DrawIcon(260, yPos, hasMap ? COLOR_ICON_MAP : COLOR_DARK_GRAY, ICON_MAP);
        Draw_DrawIcon(280, yPos, hasCompass ? COLOR_ICON_COMPASS : COLOR_DARK_GRAY, ICON_COMPASS);

        // Way of the Hero
        if (gSettingsContext.compassesShowWotH) {
          if (hasCompass) {
            if (rDungeonInfoData[dungeonId] == DUNGEON_WOTH) {
              Draw_DrawIcon(300, yPos, COLOR_ICON_WOTH, ICON_TRIFORCE);
            } else if (rDungeonInfoData[dungeonId] == DUNGEON_BARREN) {
              Draw_DrawIcon(300, yPos, COLOR_ICON_FOOL, ICON_FOOL);
            } else {
              Draw_DrawCharacter(300, yPos, COLOR_WHITE, '-');
            }
          } else {
            Draw_DrawCharacter(300, yPos, COLOR_DARK_GRAY, '?');
          }
        }
      }

      yPos += spacingY;
    }

    // Skulltulas
    u8 swampTokensHave = saveData.skulltulas_collected.swamp_count;
    u8 oceanTokensHave = saveData.skulltulas_collected.ocean_count;
    u32 swampSkullTotalColor = COLOR_WHITE;
    u32 oceanSkullTotalColor = COLOR_WHITE;

    yPos += spacingY;
    Draw_DrawString(10, yPos, COLOR_TITLE, "Skulltula Tokens");
    Draw_DrawIcon(182, yPos, COLOR_YELLOW, ICON_SKULLTULA);
    yPos += spacingY;
    Draw_DrawString(24, yPos, COLOR_WHITE, "Swamp Skulltula Tokens");
    Draw_DrawFormattedString(170, yPos, swampTokensHave > 0 ? COLOR_WHITE : COLOR_DARK_GRAY, "%02u", swampTokensHave);
    if (swampTokensHave >= 30) {
      swampSkullTotalColor = COLOR_GREEN;
    } else if (swampTokensHave == 0) {
      swampSkullTotalColor = COLOR_DARK_GRAY;
    }
    Draw_DrawString(182, yPos, COLOR_WHITE, "/");
    Draw_DrawFormattedString(188, yPos, swampSkullTotalColor, "30");
    yPos += spacingY;
    Draw_DrawString(24, yPos, COLOR_WHITE, "Ocean Skulltula Tokens");
    Draw_DrawFormattedString(170, yPos, oceanTokensHave > 0 ? COLOR_WHITE : COLOR_DARK_GRAY, "%02u", oceanTokensHave);
    if (oceanTokensHave >= 30) {
      oceanSkullTotalColor = COLOR_GREEN;
    } else if (oceanTokensHave == 0) {
      oceanSkullTotalColor = COLOR_DARK_GRAY;
    }
    Draw_DrawString(182, yPos, COLOR_WHITE, "/");
    Draw_DrawFormattedString(188, yPos, oceanSkullTotalColor, "30");

    // Clock Town Fairy
    yPos += spacingY;
    u8 ctStrayHave = gExtSaveData.givenItemChecks.clockTownFairyGiven.Value();
    yPos += spacingY;
    Draw_DrawString(10, yPos, COLOR_TITLE, "Clock Town Stray Fairy");
    Draw_DrawIcon(182, yPos, COLOR_PINK, ICON_FAIRY);
    yPos += spacingY;
    Draw_DrawString(24, yPos, COLOR_WHITE, "Clock Town Stray Fairy");
    Draw_DrawFormattedString(170, yPos, ctStrayHave > 0 ? COLOR_WHITE : COLOR_DARK_GRAY, "%02u", ctStrayHave);
    Draw_DrawString(182, yPos, COLOR_WHITE, "/");
    u32 ctStrayTotalColor = COLOR_WHITE;
    if (ctStrayHave) {
      ctStrayTotalColor = COLOR_GREEN;
    } else {
      ctStrayTotalColor = COLOR_DARK_GRAY;
    }
    Draw_DrawFormattedString(188, yPos, ctStrayTotalColor, "01");

    // Lottery numbers, shown once the lottery shop has announced that day's winning number.
    const u8* lotteryNumbers[3] = {saveData.winning_lottery_numbers_day_1, saveData.winning_lottery_numbers_day_2,
                                   saveData.winning_lottery_numbers_day_3};
    const bool lotteryRevealed[3] = {gExtSaveData.miniGameCompletion.dayOneLotteryRevealed.Value() == 1,
                                     gExtSaveData.miniGameCompletion.dayTwoLotteryRevealed.Value() == 1,
                                     gExtSaveData.miniGameCompletion.dayThreeLotteryRevealed.Value() == 1};
    yPos += spacingY;
    Draw_DrawString(10, yPos, COLOR_TITLE, "Lottery Numbers");
    for (u32 day = 0; day < 3; ++day) {
      yPos += spacingY;
      Draw_DrawFormattedString(24, yPos, COLOR_WHITE, "Day %u", day + 1);
      if (lotteryRevealed[day]) {
        Draw_DrawFormattedString(170, yPos, COLOR_WHITE, "%u %u %u", lotteryNumbers[day][0], lotteryNumbers[day][1],
                                 lotteryNumbers[day][2]);
      } else {
        Draw_DrawString(170, yPos, COLOR_DARK_GRAY, "- - -");
      }
    }
  }

  static void Gfx_DrawSpoilerData(void) {
    if (gSpoilerData.SphereCount > 0) {
      u16 itemCount = gSpoilerData.Spheres[currentSphere].ItemCount;

      Draw_DrawFormattedString(10, 16, COLOR_TITLE, "Spoiler Log - Sphere %i / %i", currentSphere + 1,
                               gSpoilerData.SphereCount);

      u16 sphereItemLocOffset = gSpoilerData.Spheres[currentSphere].ItemLocationsOffset;
      u16 listTopY = 32;
      for (u32 item = 0; item < MAX_ENTRY_LINES; ++item) {
        u32 locIndex = item + spoilerScroll;
        if (locIndex >= gSpoilerData.Spheres[currentSphere].ItemCount) {
          break;
        }

        u32 locPosY = listTopY + ((SPACING_SMALL_Y + 1) * item * 2);
        u32 itemPosY = locPosY + SPACING_SMALL_Y;
        u16 itemIndex = gSpoilerData.SphereItemLocations[sphereItemLocOffset + locIndex];
        u32 color = COLOR_WHITE;
        if (SpoilerData_GetIsItemLocationCollected(itemIndex)) {
          if (SpoilerData_CollectType(itemIndex) == COLLECTTYPE_REPEATABLE) {
            color = COLOR_BLUE;
          } else if (SpoilerData_CollectType(itemIndex) == COLLECTTYPE_NEVER) {
            color = COLOR_ORANGE;
          } else {
            color = COLOR_GREEN;
          }
        }
        Draw_DrawString_Small(10, locPosY, color, SpoilerData_GetItemLocationString(itemIndex));
        Draw_DrawString_Small(10 + (SPACING_SMALL_X * 2), itemPosY, color, SpoilerData_GetItemNameString(itemIndex));
      }

      Gfx_DrawScrollBar(SCREEN_BOT_WIDTH - 3, listTopY, SCREEN_BOT_HEIGHT - 40 - listTopY, spoilerScroll, itemCount,
                        MAX_ENTRY_LINES);
    } else {
      Draw_DrawString(10, 16, COLOR_TITLE, "Spoiler Log");
      Draw_DrawString(10, 46, COLOR_WHITE, "No spoiler log generated!");
    }
  }

  static u8 ViewingGroups() {
    return curMenuIdx == PAGE_ITEMTRACKER_GROUPS || curMenuIdx == PAGE_ENTRANCETRACKER_GROUPS;
  }

  static void Gfx_DrawItemTracker(void) {
    if (!ViewingGroups() && showingLegend) {
      Draw_DrawString(10, 16, COLOR_TITLE, "Item Color Legend");

      static const u8 squareWidth = 9;
      u16 offsetY = 2;
      Draw_DrawRect(10, 16 + SPACING_Y * offsetY, squareWidth, squareWidth, COLOR_GREEN);
      Draw_DrawString(10 + SPACING_X * 2, 16 + SPACING_Y * offsetY++, COLOR_WHITE, "Collected");
      Draw_DrawRect(10, 16 + SPACING_Y * offsetY, squareWidth, squareWidth, COLOR_BLUE);
      Draw_DrawString(10 + SPACING_X * 2, 16 + SPACING_Y * offsetY++, COLOR_WHITE, "Repeatable");
      Draw_DrawRect(10, 16 + SPACING_Y * offsetY, squareWidth, squareWidth, COLOR_ORANGE);
      Draw_DrawString(10 + SPACING_X * 2, 16 + SPACING_Y * offsetY++, COLOR_WHITE, "Uncollectable");
      Draw_DrawRect(10, 16 + SPACING_Y * offsetY, squareWidth, squareWidth, COLOR_LIGHT_GRAY);
      Draw_DrawString(10 + SPACING_X * 2, 16 + SPACING_Y * offsetY++, COLOR_WHITE, "Discovered, Uncollected");
      return;
    }
    if (ViewingGroups() && !CanShowSpoilerGroup(SpoilerCollectionCheckGroup(currentItemGroup))) {
      Draw_DrawString(10, 16, COLOR_TITLE, spoilerCollectionGroupNames[currentItemGroup]);
      Draw_DrawString(10, 46, COLOR_WHITE, "Reveal this dungeon to see the item list.");
      Draw_DrawString(10, 57, COLOR_WHITE, " - Enter the dungeon at least once");

      return;
    }

    u16 itemCount = ViewingGroups() ? gSpoilerData.GroupItemCounts[currentItemGroup] : gSpoilerData.ItemLocationsCount;
    u16 startIndex = ViewingGroups() ? gSpoilerData.GroupOffsets[currentItemGroup] : 0;
    s16* itemScroll = ViewingGroups() ? &groupItemsScroll : &allItemsScroll;

    // Gather up completed items to calculate how far along this group is
    u16 completeItems = 0;
    u16 uncollectableItems = 0;
    for (u32 i = 0; i < itemCount; ++i) {
      u32 locIndex = i + startIndex;
      if (SpoilerData_GetIsItemLocationCollected(locIndex)) {
        completeItems++;
      } else if (SpoilerData_ItemLoc(locIndex)->CollectType == COLLECTTYPE_NEVER ||
                 (SpoilerData_ItemLoc(locIndex)->CollectType == COLLECTTYPE_REPEATABLE &&
                  SpoilerData_GetIsItemLocationRevealed(locIndex))) {
        uncollectableItems++;
      }
    }
    u16 collectableItems = itemCount - uncollectableItems;
    float groupPercent = ((float)completeItems / (float)collectableItems) * 100.0f;
    Draw_DrawFormattedString(SCREEN_BOT_WIDTH - 10 - (SPACING_X * 6), 16,
                             completeItems == collectableItems ? COLOR_GREEN : COLOR_WHITE, "%5.1f%%", groupPercent);

    u16 firstItem = *itemScroll + 1;
    u16 lastItem = *itemScroll + MAX_ENTRY_LINES;
    if (lastItem > itemCount) {
      lastItem = itemCount;
    }
    Draw_DrawFormattedString(10, 16, COLOR_TITLE, "%s - (%d - %d) / %d",
                             spoilerCollectionGroupNames[ViewingGroups() ? currentItemGroup : 0], firstItem, lastItem,
                             itemCount);

    u16 listTopY = 32;
    u32 itemGroupIndex = 1;  // Keep the last picked group index around to start the search from
    for (u32 item = 0; item < MAX_ENTRY_LINES; ++item) {
      u32 locIndex = item + startIndex + *itemScroll;
      if (item >= itemCount) {
        break;
      }

      u32 locPosY = listTopY + ((SPACING_SMALL_Y + 1) * item * 2);
      u32 itemPosY = locPosY + SPACING_SMALL_Y;
      bool isCollected = SpoilerData_GetIsItemLocationCollected(locIndex);
      const bool isShop = SpoilerData_IsShopLocation(locIndex);
      const bool isShopRevealed = isShop && CanShowShopLocations(locIndex);

      // Find this item's group index, so we can see if we should hide
      // its name because it's located in an undiscovered dungeon
      for (u32 group = itemGroupIndex; group < SPOILER_COLLECTION_GROUP_COUNT; ++group) {
        u16 groupOffset = gSpoilerData.GroupOffsets[group];
        if (locIndex >= groupOffset && locIndex < groupOffset + gSpoilerData.GroupItemCounts[group]) {
          itemGroupIndex = group;
          break;
        }
      }
      // Shop names are always listed; only their items stay hidden until the shop is entered.
      const bool canShowName =
          isCollected || isShop || CanShowSpoilerGroup(SpoilerCollectionCheckGroup(itemGroupIndex));

      u32 color = COLOR_WHITE;

      if (isCollected) {
        if (SpoilerData_CollectType(locIndex) == COLLECTTYPE_REPEATABLE) {
          color = COLOR_BLUE;
        } else if (SpoilerData_CollectType(locIndex) == COLLECTTYPE_NEVER) {
          color = COLOR_ORANGE;
        } else {
          color = COLOR_GREEN;
        }
      }
      // Seen in the shop but not bought yet: grey out the item and price, not the shop name.
      const u32 itemColor =
          (!isCollected && isShopRevealed && !gSettingsContext.ingameSpoilers) ? COLOR_LIGHT_GRAY : color;

      bool itemRevealed =
          isCollected || (isShop ? isShopRevealed : canShowName && SpoilerData_GetIsItemLocationRevealed(locIndex));

      if (canShowName) {
        Draw_DrawString_Small(10, locPosY, color, SpoilerData_GetItemLocationString(locIndex));
      } else {
        Draw_DrawFormattedString_Small(10, locPosY, color, "%s (Undiscovered)",
                                       spoilerCollectionGroupNames[itemGroupIndex]);
      }
      const char* itemText = itemRevealed ? SpoilerData_GetItemNameString(locIndex) : "???";
      Draw_DrawString_Small(10 + (SPACING_SMALL_X * 2), itemPosY, itemColor, itemText);
    }

    Gfx_DrawScrollBar(SCREEN_BOT_WIDTH - 3, listTopY, SCREEN_BOT_HEIGHT - 40 - listTopY, *itemScroll, itemCount,
                      MAX_ENTRY_LINES);
  }

  static void Gfx_DrawEntranceTracker(void) {
    const u16 rowCount = gEntranceTracker.rowCount;
    u16 discoveredCount = 0;
    for (u16 row = 1; row <= rowCount; ++row) {
      if (SaveFile_GetIsEntranceDiscovered(row))
        discoveredCount++;
    }

    const u16 firstRow = entrancesScroll + 1;
    u16 lastRow = entrancesScroll + MAX_ENTRY_LINES;
    if (lastRow > rowCount)
      lastRow = rowCount;
    Draw_DrawFormattedString(10, 16, COLOR_TITLE, "Entrances - (%d - %d) / %d", firstRow, lastRow, rowCount);
    Draw_DrawFormattedString(SCREEN_BOT_WIDTH - 10 - (SPACING_X * 6), 16,
                             discoveredCount == rowCount ? COLOR_GREEN : COLOR_WHITE, "%5.1f%%",
                             ((float)discoveredCount / (float)rowCount) * 100.0f);

    const u16 listTopY = 32;
    for (u16 row = firstRow; row <= lastRow; ++row) {
      const EntranceTrackerRow& names = gEntranceTracker.rows[row - 1];
      const bool isDiscovered = SaveFile_GetIsEntranceDiscovered(row);
      const u32 color = isDiscovered ? COLOR_GREEN : COLOR_WHITE;
      const u32 doorPosY = listTopY + ((SPACING_SMALL_Y + 1) * (row - firstRow) * 2);
      Draw_DrawString_Small(10, doorPosY, color, &gEntranceTracker.stringData[names.doorStrOffset]);
      Draw_DrawString_Small(10 + (SPACING_SMALL_X * 2), doorPosY + SPACING_SMALL_Y, color,
                            isDiscovered ? &gEntranceTracker.stringData[names.leadsToStrOffset] : "???");
    }

    Gfx_DrawScrollBar(SCREEN_BOT_WIDTH - 3, listTopY, SCREEN_BOT_HEIGHT - 40 - listTopY, entrancesScroll, rowCount,
                      MAX_ENTRY_LINES);
  }

  // Table-driven so a new option is one row here plus its getter/setter.
  typedef struct {
    const char* name;
    const char* const* valueNames;
    u8 valueCount;
    u8 (*get)(void);
    void (*set)(u8);
    void (*open)(void);  // Opens a subpage instead of having a value.
    // Optional: numeric options that aren't an index into valueNames.
    float (*getFloat)(void);
    void (*step)(bool forward);
  } MenuOption;

  // Wraps around, out of range restarts at 0.
  static u8 Option_Step(u8 value, u8 count, bool forward) {
    if (value >= count)
      return 0;
    if (forward)
      return value + 1 >= count ? 0 : value + 1;
    return value == 0 ? count - 1 : value - 1;
  }

  static const char* const songReplayValueNames[] = {
      "Don't Skip",
      "Skip (No Audio)",
      "Skip (Keep Audio)",
  };
  static u8 Option_GetSongReplays(void) {
    return gExtSaveData.options.skipSongReplays;
  }
  static void Option_SetSongReplays(u8 value) {
    gExtSaveData.options.skipSongReplays = value;
  }

  static const char* const toggleValueNames[] = {"Off", "On"};
  static const char* const spoilerValueNames[] = {"Hide", "Show"};
  static u8 Option_GetShowSpoilers(void) {
    return gExtSaveData.options.showSpoilers;
  }
  static void Option_SetShowSpoilers(u8 value) {
    gExtSaveData.options.showSpoilers = value;
  }

  static const char* const shuffleMusicValueNames[] = {"Off", "Background Music", "Fanfares", "All"};
  static const char* const shuffleSFXValueNames[] = {"Off", "Categorical", "Chaos"};
  static u8 Option_GetMuteSoundEffects(void) {
    return gExtSaveData.options.muteSoundEffects;
  }
  static void Option_SetMuteSoundEffects(u8 value) {
    gExtSaveData.options.muteSoundEffects = value;
  }

  static u8 Option_GetMuteBackgroundMusic(void) {
    return gExtSaveData.options.muteBackgroundMusic;
  }
  static void Option_SetMuteBackgroundMusic(u8 value) {
    gExtSaveData.options.muteBackgroundMusic = value;
  }

  static u8 Option_GetShuffleMusic(void) {
    return gExtSaveData.options.shuffleMusic;
  }
  static void Option_SetShuffleMusic(u8 value) {
    gExtSaveData.options.shuffleMusic = value;
  }

  static u8 Option_GetShuffleSFX(void) {
    // Saves from before Link Only was removed can still hold its value 3, which now means Off.
    const u8 value = gExtSaveData.options.shuffleSFX;
    return value < ARR_SIZE(shuffleSFXValueNames) ? value : (u8)ShuffleSFXSetting::SHUFFLESFX_OFF;
  }
  static void Option_SetShuffleSFX(u8 value) {
    gExtSaveData.options.shuffleSFX = value;
  }

  static u8 Option_GetShuffleFootsteps(void) {
    return gExtSaveData.options.shuffleFootsteps;
  }
  static void Option_SetShuffleFootsteps(u8 value) {
    gExtSaveData.options.shuffleFootsteps = value;
  }

  static u8 Option_GetShuffleLinkVoice(void) {
    return gExtSaveData.options.shuffleLinkVoice;
  }
  static void Option_SetShuffleLinkVoice(u8 value) {
    gExtSaveData.options.shuffleLinkVoice = value;
  }

  static void Option_OpenTunicColors(void) {
    tunicPageOpen = true;
    tunicCursor = 0;
  }

  static float Option_GetCameraMultiplier(void) {
    return gExtSaveData.storedCameraMultiplier;
  }

  static void Option_StepCameraMultiplier(bool forward) {
    float value = gExtSaveData.storedCameraMultiplier;

    // Guard against an unset or garbage value (e.g. 0 from an older save).
    if (!(value >= CAMERA_MULT_MIN && value <= CAMERA_MULT_MAX)) {
      value = 1.0f;
    }

    // Snap to the step grid so repeated presses don't accumulate float error.
    s32 steps = (s32)((value / CAMERA_MULT_STEP) + 0.5f);
    const s32 minSteps = (s32)((CAMERA_MULT_MIN / CAMERA_MULT_STEP) + 0.5f);
    const s32 maxSteps = (s32)((CAMERA_MULT_MAX / CAMERA_MULT_STEP) + 0.5f);

    // Wraps around like the other options.
    if (forward) {
      steps = (steps >= maxSteps) ? minSteps : steps + 1;
    } else {
      steps = (steps <= minSteps) ? maxSteps : steps - 1;
    }

    gExtSaveData.storedCameraMultiplier = steps * CAMERA_MULT_STEP;
  }

  static const MenuOption menuOptions[] = {
      {"Spoilers", spoilerValueNames, ARR_SIZE(spoilerValueNames), Option_GetShowSpoilers, Option_SetShowSpoilers},
      {"Fast Ocarina Songs", songReplayValueNames, ARR_SIZE(songReplayValueNames), Option_GetSongReplays,
       Option_SetSongReplays},
      {"Mute Sound Effects", toggleValueNames, ARR_SIZE(toggleValueNames), Option_GetMuteSoundEffects,
       Option_SetMuteSoundEffects},
      {"Mute Background Music", toggleValueNames, ARR_SIZE(toggleValueNames), Option_GetMuteBackgroundMusic,
       Option_SetMuteBackgroundMusic},
      {"Shuffle Music", shuffleMusicValueNames, ARR_SIZE(shuffleMusicValueNames), Option_GetShuffleMusic,
       Option_SetShuffleMusic},
      {"Shuffle Sound Effects", shuffleSFXValueNames, ARR_SIZE(shuffleSFXValueNames), Option_GetShuffleSFX,
       Option_SetShuffleSFX},
      {"  Shuffle Footsteps", toggleValueNames, ARR_SIZE(toggleValueNames), Option_GetShuffleFootsteps,
       Option_SetShuffleFootsteps},
      {"  Shuffle Link's Voice", toggleValueNames, ARR_SIZE(toggleValueNames), Option_GetShuffleLinkVoice,
       Option_SetShuffleLinkVoice},
      {"Tunic Colors", nullptr, 0, nullptr, nullptr, Option_OpenTunicColors},
      {"Camera Multiplier", nullptr, 0, nullptr, nullptr, nullptr, Option_GetCameraMultiplier,
       Option_StepCameraMultiplier},
  };

  static bool Gfx_OptionsCursorOpensSubpage(void) {
    return menuOptions[optionsCursor].open != nullptr;
  }

  static void Gfx_DrawTunicColors(void) {
    Draw_DrawString(10, 16, COLOR_TITLE, "Options > Tunic Colors");

    for (u32 i = 0; i < (u32)TunicForm::Count; i++) {
      const bool selected = static_cast<u32>(tunicCursor) == i;
      const u32 posY = 16 + (SPACING_Y * (i + 2));
      const u8 choice = Tunic_GetChoice((TunicForm)i);

      if (selected) {
        Draw_DrawString(10, posY, COLOR_WHITE, ">");
      }
      Draw_DrawString(10 + SPACING_X, posY, selected ? COLOR_WHITE : COLOR_LIGHT_GRAY, tunicFormNames[i]);
      // Colour swatch, with a border so dark colours still show.
      Draw_DrawRect(166, posY, 10, 10, COLOR_LIGHT_GRAY);
      Draw_DrawRect(167, posY + 1, 8, 8, Tunic_GetChoiceColor((TunicForm)i, choice));
      Draw_DrawString(180, posY, selected ? COLOR_GREEN : COLOR_LIGHT_GRAY,
                      choice < tunicColorCount ? tunicColorNames[choice] : "Invalid");
    }
  }

  static void Gfx_DrawOptions(void) {
    if (tunicPageOpen) {
      Gfx_DrawTunicColors();
      return;
    }
    Draw_DrawString(10, 16, COLOR_TITLE, "Options");

    for (u32 i = 0; i < ARR_SIZE(menuOptions); i++) {
      const MenuOption* option = &menuOptions[i];
      const bool selected = static_cast<u32>(optionsCursor) == i;
      const u32 posY = 16 + (SPACING_Y * (i + 2));
      const u32 color = selected ? COLOR_WHITE : COLOR_LIGHT_GRAY;

      if (selected) {
        Draw_DrawString(10, posY, COLOR_WHITE, ">");
      }
      Draw_DrawString(10 + SPACING_X, posY, color, option->name);

      if (option->open != nullptr) {
        continue;
      }

      const u32 valueColor = selected ? COLOR_GREEN : COLOR_LIGHT_GRAY;
      if (option->getFloat != nullptr) {
        Draw_DrawFormattedString(180, posY, valueColor, "%.2fx", option->getFloat());
        continue;
      }

      const u8 value = option->get();
      Draw_DrawString(180, posY, valueColor, value < option->valueCount ? option->valueNames[value] : "Invalid");
    }
  }

  static void (*menu_draw_funcs[])(void) = {
      // Make sure these line up with the GfxPage enum above
      Gfx_DrawSeedHash,
      Gfx_DrawDungeonItems,
      Gfx_DrawSpoilerData,
      Gfx_DrawItemTracker,  // All
      Gfx_DrawItemTracker,  // Groups
      Gfx_DrawEntranceTracker,
      NULL,  // PAGE_ENTRANCETRACKER_GROUPS (not implemented)
      Gfx_DrawOptions,
  };

  // A page without a draw function isn't part of this seed. The spheres page is also left out while the
  // Spoilers option is on Hide, and comes back as soon as it is switched to Show.
  static bool Gfx_IsPageAvailable(s32 page) {
    if (menu_draw_funcs[page] == NULL)
      return false;
    if (page == PAGE_SPHERES && !gExtSaveData.options.showSpoilers)
      return false;
    return true;
  }

  static void Gfx_DrawHeader() {
    const u32 totalTabsWidth = 280;
    u32 tabsCount = ARR_SIZE(menu_draw_funcs);
    u32 tabWidthPlusSpace = totalTabsWidth / tabsCount;
    u32 tabXStart = 20;
    u32 tabYStart = 3;
    u32 tabHeightSmall = 4;
    u32 tabHeightBig = 6;

    Draw_DrawIcon(3, 2, COLOR_WHITE, ICON_BUTTON_L_WIDE_1);
    Draw_DrawIcon(11, 2, COLOR_WHITE, ICON_BUTTON_L_WIDE_2);
    Draw_DrawIcon(SCREEN_BOT_WIDTH - 19, 2, COLOR_WHITE, ICON_BUTTON_R_WIDE_1);
    Draw_DrawIcon(SCREEN_BOT_WIDTH - 11, 2, COLOR_WHITE, ICON_BUTTON_R_WIDE_2);

    for (u32 i = 0; i < tabsCount; i++) {
      bool isAvailable = Gfx_IsPageAvailable(i);
      bool isCurrent = static_cast<u32>(curMenuIdx) == i;
      u32 tabX = (u32)(i * tabWidthPlusSpace);
      Draw_DrawRect(tabXStart + tabX, isCurrent ? tabYStart : tabYStart + 2,
                    i == tabsCount - 1 ? totalTabsWidth - tabX : (tabWidthPlusSpace - 1),
                    isCurrent ? tabHeightBig : tabHeightSmall,
                    isCurrent ? COLOR_WHITE : (isAvailable ? COLOR_LIGHT_GRAY : COLOR_DARK_GRAY));
    }
  }

  static s16 Gfx_Scroll(s16 current, s16 scrollDelta, u16 itemCount) {
    s16 maxScroll = itemCount > MAX_ENTRY_LINES ? itemCount - MAX_ENTRY_LINES : 0;
    current += scrollDelta;
    if (current < 0) {
      current = 0;
    } else if (current > maxScroll) {
      current = maxScroll;
    }
    return current;
  }

  static void Gfx_ShowMenu(void) {
    pressed = 0;
    Draw_ClearFramebuffer();
    Draw_ClearFramebuffer();
    if (!playingOnCitra)
      Draw_FlushFramebuffer();
    else
      Draw_SetTopScreenDirty();

    do {
      // End the loop if the system has gone to sleep, so the game can properly respond
      if (isAsleep) {
        break;
      }

      handledInput = false;
      // Controls for spoiler log and all-items pages come first, as the user may have chosen
      // one of the directional buttons as their menu open/close button and we need to use them
      if (curMenuIdx == PAGE_DUNGEONITEMS) {
        if (pressed & BUTTON_A) {
          showingLegend = !showingLegend;
          handledInput = true;
        }
      } else if (curMenuIdx == PAGE_SPHERES && gSpoilerData.SphereCount > 0) {
        // Spoiler log
        u16 itemCount = gSpoilerData.Spheres[currentSphere].ItemCount;
        if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
          if (currentSphere == 0) {
            currentSphere = gSpoilerData.SphereCount - 1;
          } else {
            currentSphere--;
          }
          spoilerScroll = 0;
          handledInput = true;
        } else if (pressed & (BUTTON_RIGHT | CPAD_RIGHT)) {
          if (currentSphere < gSpoilerData.SphereCount - 1) {
            currentSphere++;
          } else {
            currentSphere = 0;
          }
          spoilerScroll = 0;
          handledInput = true;
        } else if (pressed & (BUTTON_UP | CPAD_UP)) {
          spoilerScroll = Gfx_Scroll(spoilerScroll, -1, itemCount);
          handledInput = true;
        } else if (pressed & (BUTTON_DOWN | CPAD_DOWN)) {
          spoilerScroll = Gfx_Scroll(spoilerScroll, 1, itemCount);
          handledInput = true;
        }
      } else if (curMenuIdx == PAGE_ITEMTRACKER_ALL && gSpoilerData.ItemLocationsCount > 0) {
        // All Items list
        if (pressed & BUTTON_A) {
          showingLegend = !showingLegend;
          handledInput = true;
        } else if (!showingLegend) {
          u16 itemCount = gSpoilerData.ItemLocationsCount;
          if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
            allItemsScroll = Gfx_Scroll(allItemsScroll, -MAX_ENTRY_LINES * 10, itemCount);
            handledInput = true;
          } else if (pressed & (BUTTON_RIGHT | CPAD_RIGHT)) {
            allItemsScroll = Gfx_Scroll(allItemsScroll, MAX_ENTRY_LINES * 10, itemCount);
            handledInput = true;
          } else if (pressed & (BUTTON_UP | CPAD_UP)) {
            allItemsScroll = Gfx_Scroll(allItemsScroll, -MAX_ENTRY_LINES, itemCount);
            handledInput = true;
          } else if (pressed & (BUTTON_DOWN | CPAD_DOWN)) {
            allItemsScroll = Gfx_Scroll(allItemsScroll, MAX_ENTRY_LINES, itemCount);
            handledInput = true;
          }
        }
      } else if (curMenuIdx == PAGE_ITEMTRACKER_GROUPS && gSpoilerData.ItemLocationsCount > 0) {
        // Grouped Items list
        u16 itemCount = gSpoilerData.GroupItemCounts[currentItemGroup];
        if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
          groupItemsScroll = Gfx_Scroll(groupItemsScroll, -MAX_ENTRY_LINES, itemCount);
          handledInput = true;
        } else if (pressed & (BUTTON_RIGHT | CPAD_RIGHT)) {
          groupItemsScroll = Gfx_Scroll(groupItemsScroll, MAX_ENTRY_LINES, itemCount);
          handledInput = true;
        } else if (pressed & (BUTTON_UP | CPAD_UP)) {
          groupItemsScroll = Gfx_Scroll(groupItemsScroll, -1, itemCount);
          handledInput = true;
        } else if (pressed & (BUTTON_DOWN | CPAD_DOWN)) {
          groupItemsScroll = Gfx_Scroll(groupItemsScroll, 1, itemCount);
          handledInput = true;
        } else if (pressed & BUTTON_A) {
          NextItemGroup();
          handledInput = true;
        } else if (pressed & BUTTON_Y) {
          PrevItemGroup();
          handledInput = true;
        }
      }

      if (curMenuIdx == PAGE_ENTRANCETRACKER_ALL) {
        const u16 rowCount = gEntranceTracker.rowCount;
        s16 scrollDelta = 0;
        if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
          scrollDelta = -MAX_ENTRY_LINES;
        } else if (pressed & (BUTTON_RIGHT | CPAD_RIGHT)) {
          scrollDelta = MAX_ENTRY_LINES;
        } else if (pressed & (BUTTON_UP | CPAD_UP)) {
          scrollDelta = -1;
        } else if (pressed & (BUTTON_DOWN | CPAD_DOWN)) {
          scrollDelta = 1;
        }
        if (scrollDelta != 0) {
          entrancesScroll = Gfx_Scroll(entrancesScroll, scrollDelta, rowCount);
          handledInput = true;
        }
      }

      if (!handledInput && curMenuIdx == PAGE_OPTIONS && tunicPageOpen) {
        const s16 formCount = (s16)TunicForm::Count;
        const TunicForm form = (TunicForm)tunicCursor;
        if (pressed & BUTTON_B) {
          tunicPageOpen = false;
          handledInput = true;
        } else if (pressed & (BUTTON_UP | CPAD_UP)) {
          tunicCursor = (tunicCursor == 0) ? formCount - 1 : tunicCursor - 1;
          handledInput = true;
        } else if (pressed & (BUTTON_DOWN | CPAD_DOWN)) {
          tunicCursor = (tunicCursor + 1 >= formCount) ? 0 : tunicCursor + 1;
          handledInput = true;
        } else if (pressed & (BUTTON_A | BUTTON_RIGHT | CPAD_RIGHT)) {
          Tunic_SetChoice(form, Option_Step(Tunic_GetChoice(form), tunicColorCount, true));
          handledInput = true;
        } else if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
          Tunic_SetChoice(form, Option_Step(Tunic_GetChoice(form), tunicColorCount, false));
          handledInput = true;
        }
      } else if (!handledInput && curMenuIdx == PAGE_OPTIONS && ARR_SIZE(menuOptions) > 0) {
        const s16 optionCount = (s16)ARR_SIZE(menuOptions);
        if (pressed & (BUTTON_UP | CPAD_UP)) {
          optionsCursor = (optionsCursor == 0) ? optionCount - 1 : optionsCursor - 1;
          handledInput = true;
        } else if (pressed & (BUTTON_DOWN | CPAD_DOWN)) {
          optionsCursor++;
          if (optionsCursor >= optionCount) {
            optionsCursor = 0;
          }
          handledInput = true;
        } else if (menuOptions[optionsCursor].step != nullptr) {
          if (pressed & (BUTTON_A | BUTTON_RIGHT | CPAD_RIGHT)) {
            menuOptions[optionsCursor].step(true);
            handledInput = true;
          } else if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
            menuOptions[optionsCursor].step(false);
            handledInput = true;
          }
        } else if (menuOptions[optionsCursor].open != nullptr) {
          if (pressed & BUTTON_A) {
            menuOptions[optionsCursor].open();
            handledInput = true;
          }
        } else if (pressed & (BUTTON_A | BUTTON_RIGHT | CPAD_RIGHT)) {
          const MenuOption* option = &menuOptions[optionsCursor];
          option->set(Option_Step(option->get(), option->valueCount, true));
          handledInput = true;
        } else if (pressed & (BUTTON_LEFT | CPAD_LEFT)) {
          const MenuOption* option = &menuOptions[optionsCursor];
          option->set(Option_Step(option->get(), option->valueCount, false));
          handledInput = true;
        }
      }

      if (!handledInput) {
        if (pressed & closingButton) {
          showingLegend = false;
          tunicPageOpen = false;
          Draw_ClearBackbuffer();
          Draw_CopyBackBuffer();
          if (!playingOnCitra)
            Draw_FlushFramebuffer();
          else
            Draw_SetTopScreenDirty();
          break;
        } else if (pressed & BUTTON_R1) {
          showingLegend = false;
          tunicPageOpen = false;
          do {
            curMenuIdx++;
            if (static_cast<u32>(curMenuIdx) >= ARR_SIZE(menu_draw_funcs)) {
              curMenuIdx = 0;
            }
          } while (!Gfx_IsPageAvailable(curMenuIdx));
          handledInput = true;
        } else if (pressed & BUTTON_L1) {
          showingLegend = false;
          tunicPageOpen = false;
          do {
            curMenuIdx--;
            if (curMenuIdx < 0) {
              curMenuIdx = (ARR_SIZE(menu_draw_funcs) - 1);
            }
          } while (!Gfx_IsPageAvailable(curMenuIdx));
          handledInput = true;
        }
      }

      // Keep updating while in the in-game menu
      Draw_ClearBackbuffer();
      // Draw_ClearFramebuffer();

      // Continue counting up play time while in the in-game menu
      Gfx_UpdatePlayTime();

      menu_draw_funcs[curMenuIdx]();
      Gfx_DrawButtonPrompts();
      Gfx_DrawHeader();
      Draw_CopyBackBuffer();
      if (!playingOnCitra)
        Draw_FlushFramebuffer();
      else
        Draw_SetTopScreenDirty();

      pressed = Input_WaitWithTimeout(1000, closingButton);

    } while (true);
  }

  void Gfx_Init(void) {
    svcGetSystemInfo(&playingOnCitra, 0x20000, 0);
    Draw_SetupFramebuffer();
    Draw_ClearBackbuffer();

    // Setup the title screen logo edits
    // gActorOverlayTable[0x171].initInfo->init = EnMag_rInit;

    if (gSettingsContext.menuOpeningButton == 0)
      closingButton = BUTTON_B | BUTTON_SELECT;
    else if (gSettingsContext.menuOpeningButton == 1)
      closingButton = BUTTON_B | BUTTON_START;
    else if (gSettingsContext.menuOpeningButton == 2)
      closingButton = BUTTON_B | BUTTON_UP;
    else if (gSettingsContext.menuOpeningButton == 3)
      closingButton = BUTTON_B | BUTTON_DOWN;
    else if (gSettingsContext.menuOpeningButton == 4)
      closingButton = BUTTON_B | BUTTON_RIGHT;
    else if (gSettingsContext.menuOpeningButton == 5)
      closingButton = BUTTON_B | BUTTON_LEFT;

    if (gSpoilerData.ItemLocationsCount == 0) {
      menu_draw_funcs[PAGE_ITEMTRACKER_ALL] = NULL;
      menu_draw_funcs[PAGE_ITEMTRACKER_GROUPS] = NULL;
    }

    if (gEntranceTracker.rowCount == 0) {
      menu_draw_funcs[PAGE_ENTRANCETRACKER_ALL] = NULL;
    }

    // Call these to go to the first non-empty group page
    if (gSpoilerData.ItemLocationsCount > 0 && gSpoilerData.GroupItemCounts[currentItemGroup] == 0) {
      NextItemGroup();
    }

    // InitOptions();

    GfxInit = 1;
  }

  static u8 openingButton() {
    const u32 mask = gSettingsContext.customIngameSpoilerButton;
    if (mask == 0)
      return 0;

    const u32 held = rInputCtx.cur.val;
    const u32 fresh = rInputCtx.pressed.val;

    return (held & mask) == mask && (fresh & mask) != 0;
  }

  extern "C" {
  void Gfx_Update() {
    if (!GfxInit) {
      Gfx_Init();
      lastTick = svcGetSystemTick();
    }
    // The update is called here so it works while in different game modes (title screen, file select, boss challenge,
    // credits, MQ unlock)
    static u64 lastTickM = 0;
    static u64 elapsedTicksM = 0;
    elapsedTicksM += svcGetSystemTick() - lastTickM;
    if (elapsedTicksM >= TICKS_PER_SEC) {
      elapsedTicksM = 0;
    }
    lastTickM = svcGetSystemTick();

    Gfx_UpdatePlayTime();

    if (!isAsleep && openingButton()) {  //&& context.has_initialised
#if defined ENABLE_DEBUG || defined DEBUG_PRINT
      rnd::util::Print("%s: Attempting to show menu. Are we asleep? %u openingButtons is %u.\n", __func__, isAsleep,
                       openingButton());
#endif
      Gfx_ShowMenu();
      // Check again as it's possible the system was put to sleep while the menu was open
      if (!isAsleep) {
        svcSleepThread(1000 * 1000 * 300LL);
        // Update lastTick one more time so we don't count the added 0.3s sleep
        lastTick = svcGetSystemTick();
      }
    }
  }

  void Gfx_SleepQueryCallback() {
    ticksElapsed = 0;
    isAsleep = true;
  }

  void Gfx_AwakeCallback() {
    ticksElapsed = 0;
    lastTick = svcGetSystemTick();
    isAsleep = false;
  }
  }

  void* getExpHeapPtr() {
    return util::GetPointer<void*()>(0x1F1BF8)();
  }

}  // namespace rnd
