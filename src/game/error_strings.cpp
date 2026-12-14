#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x40e730 */
void AM_FASTCALL StringSlots_StoreString(const char *text, int32_t slot_index)
{
    if (g_stringSlots[slot_index] == NULL)
        g_stringSlots[slot_index] = (char *)lib_malloc(0x40);
    if (g_stringSlots[slot_index] != NULL)
        strcpy(g_stringSlots[slot_index], text);
    g_stringSlotCount = slot_index + 1;
}

/* 0x40e790 */
uint32_t StringSlots_CopyToNames(void)
{

    uint32_t string_slot_count = g_stringSlotCount;

    memcpy(g_textNames, g_stringSlots, 64);

    g_textNameCount = string_slot_count;

    return string_slot_count;
}

/* 0x40e7b0 */
uint32_t StringSlots_FreeAll(void)
{
    uint32_t *slot_cursor = (uint32_t *)g_stringSlotsAddress;
    uint32_t *slot_end = (uint32_t *)g_stringSlotEnd;

    do {
        if (*slot_cursor != 0) {
            lib_free((void *)(uintptr_t)*slot_cursor);
        }
        *slot_cursor = 0;
        ++slot_cursor;
    } while (slot_cursor < slot_end);

    g_stringSlotCount = 0;
    return 0;
}

/* 0x40e7f0 */
uint32_t ObjUntyped::File_ComputeXorChecksum(void)
{
    uint32_t file_path = (uint32_t)this;
    uint32_t dword;
    uint32_t checksum;
    uint32_t file_handle;
    int read_count;

    checksum = 0;
    file_handle = lib_fopen((uint32_t)s_rb, file_path);
    if (file_handle != 0) {
        read_count = lib_fread((uint32_t)&dword, 4, 1, file_handle);
        while (read_count != 0) {
            checksum = checksum ^ dword;
            read_count = lib_fread((uint32_t)&dword, 4, 1, file_handle);
        }
        if (file_handle != 0) {
            lib_fclose(file_handle);
        }
    }
    return checksum;
}

/* 0x40e850 */
uint32_t ObjUntyped::File_ChecksumTextVariant(void)
{
    char * base_name = (char *)this;
    char text_path[0x100];
    char *source_cursor;
    char *destination_cursor;
    uint32_t base_name_length;
    char *text_suffix;
    uint32_t suffix_length;

    base_name_length = 0xffffffff;
    source_cursor = base_name;
    do {
        if (base_name_length == 0) break;
        base_name_length--;
        source_cursor++;
    } while (*source_cursor != '\0');
    base_name_length = ~base_name_length;

    destination_cursor = text_path;
    source_cursor = base_name;
    for (uint32_t n = base_name_length >> 2; n > 0; n--) {
        *(uint32_t *)destination_cursor = *(uint32_t *)source_cursor;
        source_cursor += 4;
        destination_cursor += 4;
    }
    for (uint32_t n = base_name_length & 3; n > 0; n--) {
        *destination_cursor++ = *source_cursor++;
    }

    text_suffix = (char *)g_textVariantSuffix;
    suffix_length = 0xffffffff;
    do {
        if (suffix_length == 0) break;
        suffix_length--;
        text_suffix++;
    } while (*text_suffix != '\0');
    suffix_length = ~suffix_length;

    destination_cursor = text_path + base_name_length - 1;
    source_cursor = text_suffix;
    for (uint32_t n = suffix_length >> 2; n > 0; n--) {
        *(uint32_t *)destination_cursor = *(uint32_t *)source_cursor;
        source_cursor += 4;
        destination_cursor += 4;
    }
    for (uint32_t n = suffix_length & 3; n > 0; n--) {
        *destination_cursor++ = *source_cursor++;
    }

    return ((struct ObjUntyped *)((uint32_t)text_path))->File_ComputeXorChecksum();
}

/* 0x40e8c0 */
uint32_t ObjUntyped::DirectDraw_GetErrorMessage(void)
{
    int32_t error_code = (int32_t)this;
    if (error_code < -0x7fffbffa) {
        if (error_code == -0x7fffbffb) {
            return (uint32_t)g_genericFailureMessage;
        }
        if (error_code == -0x7fffbfff) {
            return (uint32_t)g_actionUnsupportedMessage;
        }
    } else if (error_code < -0x7ff8ffa8) {
        if (error_code == -0x7ff8ffa9) {
            return (uint32_t)g_invalidDirectDrawParametersMessage;
        }
        if (error_code == -0x7ff8fff2) {
            return (uint32_t)g_directDrawOutOfMemoryMessage;
        }
    } else if (error_code < -0x7789fff5) {
        if (error_code == -0x7789fff6) {
            return (uint32_t)g_surfaceCannotAttachMessage;
        }
        if (error_code == -0x7789fffb) {
            return (uint32_t)g_alreadyInitializedMessage;
        }
    } else if (error_code < -0x7789ffd7) {
        if (error_code == -0x7789ffd8) {
            return (uint32_t)g_supportUnavailableMessage;
        }
        if (error_code == -0x7789ffec) {
            return (uint32_t)g_surfaceCannotDetachMessage;
        }
    } else if (error_code < -0x7789ffa5) {
        if (error_code == -0x7789ffa6) {
            return (uint32_t)g_rectHeightAlignmentMessage;
        }
        if (error_code == -0x7789ffc9) {
            return (uint32_t)g_operationExceptionMessage;
        }
    } else if (error_code < -0x7789ff9b) {
        if (error_code == -0x7789ff9c) {
            return (uint32_t)g_invalidCapabilityBitsMessage;
        }
        if (error_code == -0x7789ffa1) {
            return (uint32_t)g_primarySurfaceMismatchMessage;
        }
    } else if (error_code < -0x7789ff87) {
        if (error_code == -0x7789ff88) {
            return (uint32_t)g_unsupportedDisplayModeMessage;
        }
        if (error_code == -0x7789ff92) {
            return (uint32_t)g_unsupportedClipListMessage;
        }
    } else if (error_code < -0x7789ff6e) {
        if (error_code == -0x7789ff6f) {
            return (uint32_t)g_invalidPixelFormatMessage;
        }
        if (error_code == -0x7789ff7e) {
            return (uint32_t)g_invalidDirectDrawPointerMessage;
        }
    } else if (error_code < -0x7789ff5f) {
        if (error_code == -0x7789ff60) {
            return (uint32_t)g_operationSurfacesLockedMessage;
        }
        if (error_code == -0x7789ff6a) {
            return (uint32_t)g_invalidRectMessage;
        }
    } else if (error_code < -0x7789ff4b) {
        if (error_code == -0x7789ff4c) {
            return (uint32_t)g_alphaHardwareUnavailableMessage;
        }
        if (error_code == -0x7789ff56) {
            return (uint32_t)g_threeDimensionalHardwareUnavailableMessage;
        }
    } else if (error_code < -0x7789ff2d) {
        if (error_code == -0x7789ff2e) {
            return (uint32_t)g_colorConversionHardwareUnavailableMessage;
        }
        if (error_code == -0x7789ff33) {
            return (uint32_t)g_clipListUnavailableMessage;
        }
    } else if (error_code < -0x7789ff28) {
        if (error_code == -0x7789ff29) {
            return (uint32_t)g_surfaceColorKeyMissingMessage;
        }
        if (error_code == -0x7789ff2c) {
            return (uint32_t)g_cooperativeLevelRequiredMessage;
        }
    } else if (error_code < -0x7789ff1e) {
        if (error_code == -0x7789ff1f) {
            return (uint32_t)g_exclusiveModeRequiredMessage;
        }
        if (error_code == -0x7789ff24) {
            return (uint32_t)g_destinationColorKeyHardwareUnavailableMessage;
        }
    } else if (error_code < -0x7789ff0f) {
        if (error_code == -0x7789ff10) {
            return (uint32_t)g_gdiUnavailableMessage;
        }
        if (error_code == -0x7789ff1a) {
            return (uint32_t)g_visibleFlipUnsupportedMessage;
        }
    } else if (error_code < -0x7789ff00) {
        if (error_code == -0x7789ff01) {
            return (uint32_t)g_itemNotFoundMessage;
        }
        if (error_code == -0x7789ff06) {
            return (uint32_t)g_hardwareUnavailableMessage;
        }
    } else if (error_code < -0x7789fee7) {
        if (error_code == -0x7789fee8) {
            return (uint32_t)g_rasterOpUnavailableMessage;
        }
        if (error_code == -0x7789fefc) {
            return (uint32_t)g_overlayHardwareUnavailableMessage;
        }
    } else if (error_code < -0x7789fec9) {
        if (error_code == -0x7789feca) {
            return (uint32_t)g_stretchHardwareUnavailableMessage;
        }
        if (error_code == -0x7789fede) {
            return (uint32_t)g_rotationHardwareUnavailableMessage;
        }
    } else if (error_code < -0x7789feb5) {
        if (error_code == -0x7789feb6) {
            return (uint32_t)g_textureHardwareUnavailableMessage;
        }
        if (error_code == -0x7789fec4) {
            return (uint32_t)g_paletteDepthMismatchMessage;
        }
        if (error_code == -0x7789fec3) {
            return (uint32_t)g_paletteIndexDepthMismatchMessage;
        }
        if (error_code == -0x7789fec0) {
            return (uint32_t)g_colorModeMismatchMessage;
        }
    } else if (error_code < -0x7789feab) {
        if (error_code == -0x7789feac) {
            return (uint32_t)g_depthBlitHardwareUnavailableMessage;
        }
        if (error_code == -0x7789feb1) {
            return (uint32_t)g_verticalBlankHardwareUnavailableMessage;
        }
    } else if (error_code < -0x7789fe97) {
        if (error_code == -0x7789fe98) {
            return (uint32_t)g_hardwareAlreadyAllocatedMessage;
        }
        if (error_code == -0x7789fea2) {
            return (uint32_t)g_overlayLayeringFailedMessage;
        }
    } else if (error_code < -0x7789fe6f) {
        if (error_code == -0x7789fe70) {
            return (uint32_t)g_sourceColorKeyMissingMessage;
        }
        switch (error_code) {
        case -0x7789fe84:
            return (uint32_t)g_directDrawOutOfMemoryMessage;
        case -0x7789fe82:
            return (uint32_t)g_clippedOverlaysUnsupportedMessage;
        case -0x7789fe80:
            return (uint32_t)g_overlayColorKeyLimitMessage;
        case -0x7789fe7d:
            return (uint32_t)g_paletteLockedByThreadMessage;
        }
    } else if (error_code < -0x7789fe5b) {
        if (error_code == -0x7789fe5c) {
            return (uint32_t)g_surfaceDependencyExistsMessage;
        }
        if (error_code == -0x7789fe66) {
            return (uint32_t)g_surfaceAlreadyAttachedMessage;
        }
    } else if (error_code < -0x7789fe47) {
        if (error_code == -0x7789fe48) {
            return (uint32_t)g_surfaceObscuredMessage;
        }
        if (error_code == -0x7789fe52) {
            return (uint32_t)g_surfaceLockedByThreadMessage;
        }
    } else if (error_code < -0x7789fe33) {
        if (error_code == -0x7789fe34) {
            return (uint32_t)g_surfaceNotAttachedMessage;
        }
        if (error_code == -0x7789fe3e) {
            return (uint32_t)g_surfaceMemoryLostMessage;
        }
    } else if (error_code < -0x7789fe1f) {
        if (error_code == -0x7789fe20) {
            return (uint32_t)g_sizeTooLargeMessage;
        }
        if (error_code == -0x7789fe2a) {
            return (uint32_t)g_heightTooLargeMessage;
        }
    } else if (error_code < -0x7789fe01) {
        if (error_code == -0x7789fe02) {
            return (uint32_t)g_unsupportedFourCcMessage;
        }
        if (error_code == -0x7789fe16) {
            return (uint32_t)g_widthTooLargeMessage;
        }
    } else if (error_code < -0x7789fde6) {
        if (error_code == -0x7789fde7) {
            return (uint32_t)g_verticalBlankInProgressMessage;
        }
        if (error_code == -0x7789fdf8) {
            return (uint32_t)g_unsupportedPixelBitmaskMessage;
        }
    } else if (error_code < -0x7789fdcf) {
        if (error_code == -0x7789fdd0) {
            return (uint32_t)g_rectHorizontalAlignmentMessage;
        }
        if (error_code == -0x7789fde4) {
            return (uint32_t)g_blitInProgressMessage;
        }
    } else if (error_code < 1) {
        if (error_code == 0) {
            return (uint32_t)g_noErrorMessage;
        }
        switch (error_code) {
        case -0x7789fdcf:
            return (uint32_t)g_invalidDriverGuidMessage;
        case -0x7789fdce:
            return (uint32_t)g_directDrawDriverInUseMessage;
        case -0x7789fdcd:
            return (uint32_t)g_hardwareOnlyUnavailableMessage;
        case -0x7789fdcc:
            return (uint32_t)g_primarySurfaceExistsMessage;
        case -0x7789fdcb:
            return (uint32_t)g_softwareEmulationUnavailableMessage;
        case -0x7789fdca:
            return (uint32_t)g_clipListTooSmallMessage;
        case -0x7789fdc9:
            return (uint32_t)g_clipperMonitoringWindowMessage;
        case -0x7789fdc8:
            return (uint32_t)g_clipperNotAttachedMessage;
        case -0x7789fdc7:
            return (uint32_t)g_clipperWindowRequiredMessage;
        case -0x7789fdc6:
            return (uint32_t)g_cooperativeWindowSubclassedMessage;
        case -0x7789fdc5:
            return (uint32_t)g_cooperativeWindowAlreadySetMessage;
        case -0x7789fdc4:
            return (uint32_t)g_paletteNotAttachedMessage;
        case -0x7789fdc3:
            return (uint32_t)g_paletteHardwareUnavailableMessage;
        case -0x7789fdc2:
            return (uint32_t)g_blitSourceHasClipperMessage;
        case -0x7789fdc1:
            return (uint32_t)g_blitterHardwareUnavailableMessage;
        case -0x7789fdc0:
            return (uint32_t)g_rasterOpHardwareUnavailableMessage;
        case -0x7789fdbf:
            return (uint32_t)g_hiddenOverlayMessage;
        case -0x7789fdbe:
            return (uint32_t)g_overlayNotUpdatedMessage;
        case -0x7789fdbd:
            return (uint32_t)g_overlayPositionInvalidMessage;
        case -0x7789fdbb:
            return (uint32_t)g_exclusiveModeAlreadySetMessage;
        case -0x7789fdba:
            return (uint32_t)g_surfaceNotFlippableMessage;
        case -0x7789fdb9:
            return (uint32_t)g_surfaceCannotBeDuplicatedMessage;
        case -0x7789fdb8:
            return (uint32_t)g_surfaceNotLockedMessage;
        case -0x7789fdb7:
            return (uint32_t)g_dcLimitReachedMessage;
        case -0x7789fdb6:
            return (uint32_t)g_surfaceDcMissingMessage;
        case -0x7789fdb5:
            return (uint32_t)g_restoreModeMismatchMessage;
        case -0x7789fdb4:
            return (uint32_t)g_implicitSurfaceRestoreMessage;
        case -0x7789fdb3:
            return (uint32_t)g_surfaceWithoutPaletteMessage;
        }
    }
    return (uint32_t)g_unknownErrorMessage;
}

/* 0x40ee30 */
char * ObjUntyped::DirectSound_GetErrorMessage(void)
{
    int32_t error_code = (int32_t)this;
    if (error_code > -0x7ffbfeef) {
        if (error_code == -0x7ff8ffa9) {
            return (char *)g_invalidSoundParameterMessage;
        }
        if (error_code == -0x7ff8fff2) {
            return (char *)g_directSoundOutOfMemoryMessage;
        }
    } else {
        if (error_code == -0x7ffbfef0) {
            return (char *)g_soundAggregationUnsupportedMessage;
        }
        if (error_code == -0x7fffbfff) {
            return (char *)g_soundFunctionUnsupportedMessage;
        }
        if (error_code == -0x7fffbffe) {
            return (char *)g_soundInterfaceUnavailableMessage;
        }
        if (error_code == -0x7fffbffb) {
            return (char *)g_directSoundFailureMessage;
        }
    }
    int32_t message_index = error_code + 0x7787fff6;
    if (message_index > 0xa0) {
        return (char *)g_unknownErrorMessage;
    }
    switch (error_code) {
        case -0x7787fff6:
            return (char *)g_soundResourcesInUseMessage;
        case -0x7787ffe2:
            return (char *)g_soundControlUnavailableMessage;
        case -0x7787ffce:
            return (char *)g_invalidSoundObjectStateMessage;
        case -0x7787ffba:
            return (char *)g_soundPriorityRequiredMessage;
        case -0x7787ff9c:
            return (char *)g_waveFormatUnsupportedMessage;
        case -0x7787ff88:
            return (char *)g_soundDriverUnavailableMessage;
        case -0x7787ff7e:
            return (char *)g_soundAlreadyInitializedMessage;
        case -0x7787ff6a:
            return (char *)g_soundBufferLostMessage;
        case -0x7787ff56:
            return (char *)g_directSoundNotInitializedMessage;
        default:
            return (char *)g_unknownErrorMessage;
    }
}

/* 0x40eec0 */
uint32_t DirectSound_GetUnavailableControlMessage(void)
{
    return (uint32_t)g_soundControlUnavailableMessage;
}

/* 0x40efb0 */
char * ObjUntyped::Errno_GetErrorMessage(void)
{
    uint32_t error_number = (uint32_t)this;
    uint32_t message_index = error_number - 2;
    if (message_index > 0x22) {
        return (char *)(g_unknownErrorMessage);
    }
    switch (message_index) {
    case 0:  return (char *)(g_fileOrDirectoryMissingMessage);
    case 5:  return (char *)(g_argumentListTooLongMessage);
    case 6:  return (char *)(g_execFormatErrorMessage);
    case 7:  return (char *)(g_badFileNumberMessage);
    case 8:  return (char *)(g_spawnedProcessesUnavailableMessage);
    case 9:  return (char *)(g_processOrMemoryLimitMessage);
    case 10: return (char *)(g_notEnoughMemoryMessage);
    case 11: return (char *)(g_permissionDeniedMessage);
    case 15: return (char *)(g_fileExistsMessage);
    case 16: return (char *)(g_crossDeviceLinkMessage);
    case 20: return (char *)(g_invalidArgumentMessage);
    case 22: return (char *)(g_tooManyOpenFilesMessage);
    case 26: return (char *)(g_noDeviceSpaceMessage);
    case 31: return (char *)(g_mathArgumentMessage);
    case 32: return (char *)(g_resultTooLargeMessage);
    case 34: return (char *)(g_resourceDeadlockMessage);
    default: return (char *)(g_unknownErrorMessage);
    }
}

/* 0x40f0a0 */
char * ObjUntyped::DirectInput_GetErrorMessage(void)
{
    int32_t error_code = (int32_t)this;
    if (error_code < -0x7ffbfeef) {
        if (error_code == -0x7ffbfef0) {
            return (char *)(g_inputAggregationUnsupportedMessage);
        }
        if (error_code == -0x7fffbfff) {
            return (char *)(g_inputFunctionUnsupportedMessage);
        }
        if (error_code == -0x7fffbffe) {
            return (char *)(g_inputInterfaceUnsupportedMessage);
        }
        if (error_code == -0x7fffbffb) {
            return (char *)(g_directInputFailureMessage);
        }
    } else if (error_code < -0x7ff8fffd) {
        if (error_code == -0x7ff8fffe) {
            return (char *)(g_inputObjectMissingMessage);
        }
        if (error_code == -0x7ffbfeac) {
            return (char *)(g_inputDeviceUnregisteredMessage);
        }
    } else if (error_code < -0x7ff8fff1) {
        if (error_code == -0x7ff8fff2) {
            return (char *)(g_directInputOutOfMemoryMessage);
        }
        if (error_code == -0x7ff8fffb) {
            return (char *)(g_inputPriorityConflictMessage);
        }
    } else if (error_code < -0x7ff8ffe1) {
        if (error_code == -0x7ff8ffe2) {
            return (char *)(g_inputDeviceAccessLostMessage);
        }
        if (error_code == -0x7ff8ffeb) {
            return (char *)(g_inputNotInitializedMessage);
        }
    } else if (error_code < -0x7ff8ff88) {
        if (error_code == -0x7ff8ff89) {
            return (char *)(g_incompatibleInputDriverMessage);
        }
        if (error_code == -0x7ff8ffa9) {
            return (char *)(g_invalidInputParameterMessage);
        }
    } else if (error_code < -0x7ff8fb81) {
        if (error_code == -0x7ff8fb82) {
            return (char *)(g_newerDirectInputRequiredMessage);
        }
        if (error_code == -0x7ff8ff56) {
            return (char *)(g_inputDeviceAcquiredMessage);
        }
    } else if (error_code < -0x7ff8fb20) {
        if (error_code == -0x7ff8fb21) {
            return (char *)(g_alreadyInitializedMessage);
        }
        if (error_code == -0x7ff8fb7f) {
            return (char *)(g_unsupportedInputPrereleaseMessage);
        }
    } else {
        if (error_code == 0) {
            return (char *)(g_noErrorMessage);
        }
        if (error_code == 1) {
            return (char *)(g_inputBufferOverflowMessage);
        }
        if (error_code == 2) {
            return (char *)(g_polledDeviceMessage);
        }
    }
    return (char *)(g_unknownErrorMessage);
}
