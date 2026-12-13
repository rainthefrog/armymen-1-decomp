#ifndef AM_GLOBALS_H
#define AM_GLOBALS_H
#include "am.h"
#define CINTERFACE
#include <ddraw.h>
#include <dsound.h>
#include <dinput.h>
#include "game_objects.h"
#include "input.h"
#include "army.h"

#define g_viewportBounds (*(RECT *)am_addr_0x4e2fd4)
#define a_4fd414 ((struct IntegerRecord *)am_addr_0x4fd414)
#define g_integerRecords a_4fd414
#define g_4e2fe4_viewport (*(RECT *)am_addr_0x4e2fe4)
#define g_674268_players (*(struct NetPlayerRecord (*)[6])am_addr_0x674268)
#define g_sentPacketQueue (*(struct NetQueue *)am_addr_0x6101c0)
#define g_packetQueue (*(struct NetQueue *)am_addr_0x6101d0)
#define g_paletteRemapRecords (*(struct PaletteRemapRecord *)am_addr_0x4b2d18)
#define g_cheatExplosions ((struct Record4b0238 *)am_addr_0x4b0238)
#define g_4f7944 (*(uint32_t *)am_addr_0x4f7944)
#define g_paletteColors (*(struct PaletteColor *)am_addr_0x4ab6bc)
#define g_sargeBindingRecords ((const struct BindingConfigRecord *)am_addr_0x4d0710)
#define g_joystickBindingRecords ((const struct BindingConfigRecord *)am_addr_0x4d0a40)
#define g_directionY ((const double *)am_addr_0x4e9f78)
#define g_directionX ((const double *)am_addr_0x4ea778)
#define g_gameplayBindingRecords ((const struct BindingConfigRecord *)am_addr_0x4d0380)
#define g_eventCallbackBuckets ((struct EventCallbackBucket **)am_addr_0x699a40)
#define g_weaponSoundPairs ((const struct WeaponSoundPair *)am_addr_0x4bcd70)
#define g_4bcd70 g_weaponSoundPairs
#define g_positionDeltaLimits ((const int32_t *)am_addr_0x4b48c8)
#define g_listedCellCount (*(int32_t *)am_addr_0x696838)
#define g_listedCells ((uint32_t *)am_addr_0x696858)
#define g_soundListBox              (*(struct DialogWindow * *)am_addr_0x699bc0)
#define g_screen              (*(struct Screen * *)am_addr_0x6a5944)
#define a_6a5944              ((char *)&g_screen)
#define g_mapDrawSurface              (*(IDirectDrawSurface * *)am_addr_0x4e2e5c)
#define g_4e2e5c g_mapDrawSurface
#define g_tileSurface              (*(IDirectDrawSurface * *)am_addr_0x4e2ea4)
#define g_baseTileIds              (*(const int16_t * *)am_addr_0x4e3074)
#define g_4e3074 g_baseTileIds
#define g_overlayTileIds              (*(const int16_t * *)am_addr_0x4e3080)
#define g_4e3080 g_overlayTileIds
#define g_mainFrame            (*(struct CMainFrame * *)am_addr_0x4d80fc)
#define g_defaultKeyUpBindings         ((const struct KeyDispatchEntry *)am_addr_0x4abb48)
#define g_scriptPads         ((struct ScriptPad *)am_addr_0x69dbd0)
#define g_cellTerrainBytes        (*(uint8_t * *)am_addr_0x4e355c)
#define g_4b2c1e_by_type      ((const int16_t *)am_addr_0x4b2c1e)
struct CSpriteSequenceVtable; struct CSpriteSequenceMemberVtable; struct CPtrArrayVtable;
#define g_objectVtable         ((const void *)am_addr_0x4a1cc4)
#define g_vtbl_4a0c20         ((const struct CSpriteSequenceVtable *)am_addr_0x4a0c20)
#define g_dwordArrayVtable         ((const struct CSpriteSequenceMemberVtable *)am_addr_0x4a0c50)
#define g_moviePlayerVtable         ((const struct SmackMovieVtable *)am_addr_0x4a1adc)
#define g_sequencePointerArrayVtable         ((const struct CPtrArrayVtable *)am_addr_0x4a0c38)
#define g_app                 (&(*(struct App *)am_addr_0x4d8028))
#define g_netConnection          (*(struct NetConnection * *)am_addr_0x4b4188)
#define g_mapView          (*(struct MapView * *)am_addr_0x691960)
#define g_sargeInputObject          (*(struct Sarge * *)am_addr_0x697520)
#define g_moviePlayer          (*(struct MoviePlayer * *)am_addr_0x696ef4)
#define g_activeMoviePlayer          (*(struct MoviePlayer * *)am_addr_0x6a69a0)
#define g_obj_507e18          (&(*(struct DisplayMode *)am_addr_0x507e18))
#define g_displayMode          (*(struct DisplayMode * *)am_addr_0x4b41e4)
#define g_spriteSlots         (&(*(struct SpriteSlot *)am_addr_0x697600))
#define g_spritePoolLastIndex              (*(int32_t *)am_addr_0x6975f8)
#define g_6975f8 g_spritePoolLastIndex
#define g_spritePoolTailIndex              (*(int32_t *)am_addr_0x6975fc)
#define g_6975fc g_spritePoolTailIndex
#define g_mouseTurnScale              (*(float *)am_addr_0x4bddd4)
#define g_4bddd4 g_mouseTurnScale
#define g_4bde08_by_type      (&(*(const uint32_t *)am_addr_0x4bde08))
#define g_spriteGrids        (&(*(struct CellGrid *)am_addr_0x4e3568))
#define g_fireTraceRect         (&(*(RECT *)am_addr_0x4e2ff4))
#define g_objectArchiveDirectory          (&(*(uint8_t *)am_addr_0x4e2f59))
#define g_tileFilename          (&(*(uint8_t *)am_addr_0x4e2f7a))
#define g_mouseDeltaX            (*(int *)am_addr_0x4fe45c)
#define g_mouseDeltaY            (*(int *)am_addr_0x4fe460)
#define g_activeBindingLists        (*(struct InputBinding ** *)am_addr_0x4fe46c)
#define g_savedKeyBindings  (*(struct InputBinding ** *)am_addr_0x4fe470)
#define g_setupKeyBindings ((struct InputBinding **)am_addr_0x4d0c88)
#define g_assignmentBindingLists ((struct InputBinding **)am_addr_0x4d0c98)
#define g_temporaryKeyBindings ((struct InputBinding **)am_addr_0x4d0ca8)
#define g_playInputHandlers         ((void *)am_addr_0x4d0090)
#define g_alternatePlayInputHandlers         ((void *)am_addr_0x4d00b8)
#define g_sharedTerrainSide              (*(int *)am_addr_0x4e2e10)
#define g_4e2e10 g_sharedTerrainSide
#define g_sargeControlMode              (*(uint8_t *)am_addr_0x4b8a88)
#define g_4b8a88 g_sargeControlMode
#define g_dashboard              (*(struct Dashboard * *)am_addr_0x696eac)
#define g_recenterViewport              (*(uint8_t *)am_addr_0x696eb4)
#define g_696eb4 g_recenterViewport
#define g_useImageCache              (*(int *)am_addr_0x4bcd04)
#define g_4bcd04 g_useImageCache
#define g_unused_505c6c              (*(int *)am_addr_0x505c6c)
#define g_directInput         (*(IDirectInputA * *)am_addr_0x4fe474)
#define g_mouseDevice             (*(IDirectInputDeviceA * *)am_addr_0x4fe478)
#define g_keyboardDevice          (*(IDirectInputDeviceA * *)am_addr_0x4fe47c)
#define g_driveManager       (*(struct DriveManager *)am_addr_0x4fe4a0)
#define a_4fe4a0              ((char *)am_addr_0x4fe4a0)
#define g_lockedMapPixels          (*(uint8_t * *)am_addr_0x4e2444)
#define g_backPitch           (*(int32_t *)am_addr_0x4e2880)
#define g_lockedMapPixelAddress              (*(uint32_t *)am_addr_0x4e2444)
#define g_4e2444 g_lockedMapPixelAddress
#define g_backPitchWord              (*(uint32_t *)am_addr_0x4e2880)
#define g_4e2880 g_backPitchWord
#define g_primarySurface      (*(IDirectDrawSurface * *)am_addr_0x4e2e48)
#define g_backSurface         (*(IDirectDrawSurface * *)am_addr_0x4e2e4c)
#define g_staticGame       (&(*(struct Game *)am_addr_0x505bd0))
#define g_activeControl              (*(struct Control * *)am_addr_0x6a5050)
#define g_6a5050 g_activeControl
#define g_hoveredControl              (*(struct Control * *)am_addr_0x6a5470)
#define a_6a5058              ((struct Control **)am_addr_0x6a5058)
#define g_controls a_6a5058
#define g_playerList              (*(struct Control * *)am_addr_0x6a5058)
/* AM_EXTENT 0x6a5058 0x400 */
#define g_controlCount              (*(int32_t *)am_addr_0x6a546c)
/* AM_EXTENT 0x6a5058 0x400 */
/* AM_EXTENT 0x6a54c0 0x174 */
/* AM_EXTENT 0x4bfbc0 0x4338 */
/* AM_EXTENT 0x4c3ef8 0x10684 */
/* AM_EXTENT 0x6a571c 0x204 */
#define g_defaultPlayerNameLength              (*(uint32_t *)am_addr_0x6a5038)
#define g_6a5038 g_defaultPlayerNameLength
#define g_playerName              ((char *)am_addr_0x6a63d0)
#define g_playerNames              ((char (*)[18])am_addr_0x6a63e8)
#define g_colorSchemes              ((struct ControlColorScheme **)am_addr_0x4c8330)
#define s_4bd368              ((const char *)am_addr_0x4bd368)
#define g_defaultPlayerName s_4bd368
#define a_6a63d0              ((char *)g_playerName)
#define a_6a63e8              ((char *)g_playerNames)
#define a_4c8330              ((char *)g_colorSchemes)
#define g_weaponTypes              ((struct WeaponTypeRecord *)am_addr_0x505044)
#define g_505044 g_weaponTypes
#define a_505044              ((char *)g_weaponTypes)
#define g_activeSounds        ((struct ActiveSound *)am_addr_0x4d8108)
#define a_4d810c              ((char *)am_addr_0x4d810c)
#define g_4d810c              (*(uint32_t *)am_addr_0x4d810c)
#define g_activeSoundCount              (*(uint32_t *)am_addr_0x4e2140)
#define g_voiceCount g_activeSoundCount
#define g_4e2140 g_voiceCount
#define g_audioOpen              (*(uint32_t *)am_addr_0x4e2208)
#define g_actionRecordRows        ((struct SequenceActions **)am_addr_0x4b83b0)
#define a_4b83b0              ((char *)am_addr_0x4b83b0)
#define g_trooperAnimationTables        ((void **)am_addr_0x4b5920)
#define a_4b5920              ((char *)am_addr_0x4b5920)
#define g_unitSpriteTables              (*(uint32_t *)am_addr_0x4b5920)
#define g_campaignRecords        ((struct AiDefaultRecord **)am_addr_0x4fe4c0)
#define g_vehicleLoadouts         ((struct Record504b5c *)am_addr_0x504b5c)
#define g_extraSpriteTypeCounts              ((uint8_t *)am_addr_0x4f91a4)
#define g_4f91a4 g_extraSpriteTypeCounts
#define g_spriteCatalogNames        ((const char **)am_addr_0x4b2e20)
#define a_4fe4c0              ((char *)am_addr_0x4fe4c0)
#define g_4fe4c0              (*(uint32_t *)am_addr_0x4fe4c0)
#define g_campaignCount              (*(uint32_t *)am_addr_0x4fe714)
#define a_4e3050              ((int16_t *)am_addr_0x4e3050)
#define g_viewportCenterPair a_4e3050
#define g_packedViewportCenter              (*(uint32_t *)am_addr_0x4e3050)
#define g_viewportCenterY              (*(uint16_t *)am_addr_0x4e3052)
#define g_4e3052 g_viewportCenterY
#define g_vehicleShadowCatalogs        ((void **)am_addr_0x4f72e0)
#define a_4f72e0              ((char *)am_addr_0x4f72e0)
#define g_vehicleSpriteCatalogs        ((void **)am_addr_0x4f72b0)
#define a_4f72b0              ((char *)am_addr_0x4f72b0)
#define g_sharedVehicleSpriteCatalogs        ((void **)am_addr_0x4f7308)
#define g_4b2abc_tables       ((struct SlotTable **)am_addr_0x4b2abc)
#define g_4b2ad4_tables       ((struct SlotTable **)am_addr_0x4b2ad4)
#define g_4b2b18_table        (*(struct SlotTable *)am_addr_0x4b2b18)
#define g_4b2b68_names        ((char **)am_addr_0x4b2b68)
#define g_4b2b70_names        ((char **)am_addr_0x4b2b70)
#define g_4b2b78_names        ((char **)am_addr_0x4b2b78)
#define g_4f72a8_objs         ((int32_t (*)[2])am_addr_0x4f72a8)
#define g_4f72d8_objs         ((int32_t (*)[2])am_addr_0x4f72d8)
#define a_4f7308              ((char *)am_addr_0x4f7308)
#define g_vehicleSpriteTypeRecords        ((struct Record4f7310 *)am_addr_0x4f7310)
#define g_vehicleTypeRecords        ((const struct VehicleTypeRecord *)am_addr_0x504b44)
#define g_drawViewX              (*(uint16_t *)am_addr_0x4e2de8)
#define g_drawViewOrigin         (*(uint32_t *)am_addr_0x4e2de8)
#define g_shakeStrengthTable        ((const struct ViewportShakeEntry *)am_addr_0x4b0320)
#define g_armyTargetLists        ((struct TargetNode **)am_addr_0x691968)
#define a_691968              ((char *)am_addr_0x691968)
#define g_armyTargetListAddress a_691968
#define g_firstArmyTargetList              (*(uint32_t *)am_addr_0x691968)
#define g_armyResetCounter              (*(uint32_t *)am_addr_0x4fdfa8)
#define g_4fdfa8 g_armyResetCounter
#define g_scenarioGroupCount              (*(uint16_t *)am_addr_0x4fdfaa)
#define g_scenarioGroups              (*(struct ScenarioGroup * *)am_addr_0x4fdfac)
#define g_4fdfac g_scenarioGroups
#define g_armySlotStorage        ((uint8_t *)am_addr_0x4f7808)
#define a_4f7808              ((char *)am_addr_0x4f7808)
#define g_current_entry_index              (*(uint32_t *)am_addr_0x4fdfb8)
#define g_sub_record_index              (*(uint32_t *)am_addr_0x4fdfbc)
#define g_primaryRect         ((RECT *)am_addr_0x4e2dd8)
#define g_aiFilename         ((char *)am_addr_0x4bd2a0)
#define s_4b03d0              ((const char *)am_addr_0x4b03d0)
#define g_textReadModeRt s_4b03d0
#define a_4b03d0              ((char *)am_addr_0x4b03d0)
#define g_batchPacketBytes          ((uint8_t *)am_addr_0x505e68)
#define a_505e68              ((char *)am_addr_0x505e68)
#define g_batchPacket a_505e68
#define g_batchPacketType              (*(uint32_t *)am_addr_0x505e68)
#define g_fontHandles        ((HGDIOBJ *)am_addr_0x4e9f48)
#define a_4e9f48              ((char *)am_addr_0x4e9f48)
#define g_fontHandleBase a_4e9f48
#define g_firstFontHandle              (*(uint32_t *)am_addr_0x4e9f48)
#define g_vehicleBlockCells              (*(uint8_t * *)am_addr_0x507f78)
#define g_507f78 g_vehicleBlockCells
#define g_footprintGridStride              (*(int32_t *)am_addr_0x4e2f9c)
#define g_4e2f9c g_footprintGridStride
#define g_mapObjects         (*(struct MapObject * *)am_addr_0x4e30ec)
#define g_objectProperties ((struct MapObjectProperty *)am_addr_0x4b01e8)
#define g_mapObjectCount        (*(int32_t *)am_addr_0x4e30e8)
#define g_stringSlots         ((char **)am_addr_0x4e2ef8)
#define g_stringSlotCount              (*(int32_t *)am_addr_0x4e3688)
#define g_4e3688 g_stringSlotCount
#define a_4e2dd8              ((char *)am_addr_0x4e2dd8)
#define a_4e2f7a              ((char *)am_addr_0x4e2f7a)
#define a_4e2ef8              ((char *)am_addr_0x4e2ef8)
#define g_stringSlotsAddress a_4e2ef8
#define g_cursorBackgroundSurface         (*(IDirectDrawSurface * *)am_addr_0x4fe49c)
#define g_cursorBackgroundRect         ((RECT *)am_addr_0x4fe168)
#define g_cursorBackgroundSaved        (*(int32_t *)am_addr_0x4fe498)
#define g_cursorBackupSurfaceRect         ((RECT *)am_addr_0x4b30a8)
#define g_cursorX            (*(int32_t *)am_addr_0x4fe3e8)
#define g_cursorY            (*(int32_t *)am_addr_0x4fe3ec)
#define g_activeRemapTable        (*(const uint8_t * *)am_addr_0x4e2440)
#define g_weaponDamageKinds        ((const uint8_t *)am_addr_0x4b4570)
#define g_4b2d10_sum          (*(int32_t *)am_addr_0x4b2d10)
#define g_4eb2a8_spans        ((const uint8_t (*)[16])am_addr_0x4eb2a8)
struct FootprintExtents { int16_t forward_extent, backward_extent, field_0x4, back_vector_extent; };
#define g_footprintExtents         ((const struct FootprintExtents *)am_addr_0x4b2b28)
#define G_4B2B28_REC_COUNT    4
#define g_textNameCount        (*(int32_t *)am_addr_0x4e35b8)
#define g_textNames        ((char **)am_addr_0x4e35bc)
#define g_mapScriptText         (*(char * *)am_addr_0x4e363c)
#define g_screenClipRect         (*(const RECT * *)am_addr_0x4abad0)
#define g_directDraw        (*(IDirectDraw * *)am_addr_0x4e2e40)
#define g_indicatorRectangles        ((RECT *)am_addr_0x505348)
#define G_505348_RECT_COUNT   120
#define g_errorMessage      ((char *)am_addr_0x505ac8)
#define crt_vsprintf          ((int (*)(char *, const char *, va_list))am_fn_0x472220)
#define g_trooperSpriteCatalogs        ((void **)am_addr_0x4fdfd8)
#define a_4fdfd8              ((char *)am_addr_0x4fdfd8)
#define g_sfxChannels         (*(struct SfxChannel * *)am_addr_0x4e3ad0)
#define g_halfSpeedRatio       (*(const double *)am_addr_0x4a08e8)
#define g_terrainBlockCells        (*(const int8_t * *)am_addr_0x4e3554)
#define g_neighborSlotMaskCells        (*(const uint8_t * *)am_addr_0x608424)
#define g_directionFlagCells        (*(const uint8_t * *)am_addr_0x608434)

#define g_explosionSprites ((struct Sprite *)am_addr_0x67b498)

#define g_4b31d0_table ((const int32_t (*)[4])am_addr_0x4b31d0)

#define g_objectSubtypeCounts ((int16_t *)am_addr_0x4e30f0)
#define g_objectAnimationGroups ((struct ObjectAnimation **)am_addr_0x4e3124)
#define g_loadProgressSpan       (*(double *)am_addr_0x4a0d30)
#define g_loadProgressOffset        (*(float *)am_addr_0x4a0d38)
#define g_directionLookupScale              (*(double *)am_addr_0x4a0da0)
#define g_4a0da0 g_directionLookupScale

#define g_objectGroupCounts ((volatile int16_t *)am_addr_0x4e318c)
#define g_objectGroups ((struct MapObject *const volatile *)am_addr_0x4e31c0)

typedef uint32_t (AM_FASTCALL *Rec4e30ecHandler4b44d8)(struct MapObject *rec, int32_t amount,
                                                       int32_t kind, uint32_t *point,
                                                       int32_t arg3, int32_t arg4);
#define g_mapObjectDamageHandlers ((Rec4e30ecHandler4b44d8 const *)am_addr_0x4b44d8)

#define g_smokeMaskImages (*(struct ObjectSpriteImage ** *)am_addr_0x6975e8)
#define g_stripeMaskImages (*(struct Image ** *)am_addr_0x6975ec)
#define g_fragBitmapImages (*(struct Image ** *)am_addr_0x6975f0)
#define g_flagBitmapImages (*(struct Image ** *)am_addr_0x699240)
#define g_scarMaskImages (*(struct Image ** *)am_addr_0x6975f4)
#define g_viewportBoundsAddress ((const RECT *)am_addr_0x4e2fd4)

#define g_flashBitmapSets ((const volatile struct DirectionalBitmapSet *)am_addr_0x4be338)
#define g_armySlotPoints ((const struct Point16 *)am_addr_0x4be540)
#define g_armyFlagOffsets ((const struct Point16 *)am_addr_0x4be550)
#define g_4be560_masks ((const uint32_t *)am_addr_0x4be560)
#define g_4be570_masks ((const uint32_t *)am_addr_0x4be570)
#define g_4be580_masks ((const uint32_t *)am_addr_0x4be580)

#define g_bitmapCache ((struct BitmapCacheEntry *)am_addr_0x4e3b38)
#define g_stringFormat      ((const char *)am_addr_0x4b2840)
#define s_4b2840 g_stringFormat

#define g_displayClipRect ((RECT *)am_addr_0x4e2e00)
#define g_backSurfaceRect ((RECT *)am_addr_0x4e2e18)
#define g_clientRect ((RECT *)am_addr_0x4e2df0)
#define g_cursorScreenPoint   ((POINT *)am_addr_0x4fe3e8)

#define g_timedEventSlots ((struct TimedEventSlot *)am_addr_0x699268)

#define g_directDrawTwo (*(IDirectDraw2 * *)am_addr_0x4e2e44)
#define g_bitmapRemap  ((uint8_t *)am_addr_0x696f00)
#define g_reservedIndexRemap  ((uint8_t *)am_addr_0x697000)
#define g_currentGdiPalette  (*(HPALETTE *)am_addr_0x4e2db0)
#define g_displayPalette (*(struct IDirectDrawPalette * *)am_addr_0x4e2db4)
#define g_dimRemap  (*(uint8_t * *)am_addr_0x4e221c)
#define g_stripeRemapTable  (*(uint8_t * *)am_addr_0x4e2da8)
#define g_whiteRemap  (*(uint8_t * *)am_addr_0x4e2218)
#define g_shadeRemaps ((uint8_t **)am_addr_0x4e2448)
#define a_4e299b        ((uint8_t *)am_addr_0x4e299b)
#define g_shadeRemapAlignmentEnd a_4e299b
#define g_currentGdiPaletteAddress (*(uint32_t *)am_addr_0x4e2db0)
#define g_currentDrawPaletteAddress (*(uint32_t *)am_addr_0x4e2db4)
#define g_defaultRemapTable (*(uint32_t *)am_addr_0x4e221c)
#define g_overlayRemapTable (*(uint32_t *)am_addr_0x4e2da8)
#define g_alignedStoragePointer (*(uint32_t *)am_addr_0x4e2218)
#define g_4e2218 g_alignedStoragePointer
#define g_shadeTablePtrs (*(uint32_t *)am_addr_0x4e2448)
#define g_cursorImages ((uint32_t *)am_addr_0x696a08)
#define g_696a34_slots ((uint32_t (*)[9])am_addr_0x696a34)
#define g_cursorBitmapNames ((const char *const *)am_addr_0x4b8bc0)
#define g_deploymentCursorBitmapNames ((const char *const *)am_addr_0x4b8bec)

#define g_currentProjectile    (*(struct Projectile * *)am_addr_0x6918ec)

#define g_4e3af4_dsound (*(IDirectSound * *)am_addr_0x4e3af4)

#define g_markerRgbTable ((const struct MarkerRgb *)am_addr_0x4b4908)
#define g_armyPaletteIndices ((uint8_t *)am_addr_0x69192c)

#define g_debrisBitmapSequences ((struct BitmapSequence *)am_addr_0x4be058)

#define g_4b2df0_offsets ((const int16_t (*)[2])am_addr_0x4b2df0)

struct VoiceText {
    uint32_t lookup_id;
    char *text;
};
#define g_voiceTexts ((struct VoiceText *)am_addr_0x6a5bb8)
#define g_6a5bb8 g_voiceTexts
/* AM_EXTENT 0x6a5bb8 0x500 */
AM_STATIC_ASSERT(sizeof(struct VoiceText) == 0x8, "0x46a41f: add esi, 8 (0x46a3f0 lookup walk)");

/* AM_EXTENT 0x4bfbc0 0x42f4 */

#define g_damageRectNodes ((struct DamageRectNode *)am_addr_0x60da6c)

#define g_spriteSortNodes ((struct SpriteSortNode *)am_addr_0x60c2f8)
#define g_spriteSortCursor   (*(struct SpriteSortNode * *)am_addr_0x60c2f0)

struct PadPosition {
    int16_t x;
    int16_t y;
};
AM_STATIC_ASSERT(sizeof(struct PadPosition) == 0x4, "0x4e36a0 entry");
#define g_padPositions ((struct PadPosition *)am_addr_0x4e36a0)
#endif
