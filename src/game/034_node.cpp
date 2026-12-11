#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/034_node.h"

/* 0x420700 */
uint32_t StaticInit_420700(void)
{
    AM_TRACE(0x420700);
    InitFromCwd_ARMYMEN_420710();
    return RegisterAtExit_420720();
}

/* 0x420710 */
uint32_t InitFromCwd_ARMYMEN_420710(void)
{
    AM_TRACE(0x420710);
    return (uint32_t)Obj420740_InitFromCwd((struct DriveManager *)a_4fe4a0, (const char *)s_4b31bc);
}

/* 0x420720 */
int RegisterAtExit_420720(void)
{
    AM_TRACE(0x420720);
    return crt_atexit((am_fn_void)AtExit_DestroyObj4fe4a0_420730);
}

/* 0x420730 */
uint32_t AtExit_DestroyObj4fe4a0_420730(void)
{
    AM_TRACE(0x420730);
    return Obj420820_DestroyNodesAndCStrings(a_4fe4a0);
}

/* 0x420740 */
AM_THISCALL struct DriveManager *Obj420740_InitFromCwd(struct DriveManager *self, const char *target)
{
    char cwd[0x104];

    AM_TRACE(0x420740);
    CString_Construct(&self->current_drive);
    CString_Construct(&self->cwd);
    CString_Construct(&self->volume_label);
    CString_AssignSz(&self->volume_label, target);
    DriveManager_FindCdromByVolumeLabel(self, self->volume_label.data);
    lib_getcwd((uint32_t)(uintptr_t)cwd, 0x104U);
    CString_AssignSz(&self->cwd, cwd);
    self->drive_list_tail = NULL;
    self->drive_list_head = NULL;
    if (lib_strnicmp(self->current_drive.data, cwd, 3) == 0) {
        g_game->running_from_cdrom = 1;
    }
    return self;
}

/* 0x420820 */
AM_THISCALL uint32_t Obj420820_DestroyNodesAndCStrings(struct DriveManager *this)
{
    AM_TRACE(0x420820);
    struct DriveNode *node = this->drive_list_head;
    struct DriveNode *next;

    while (node != NULL) {
        next = node->next;
        CString_Destruct(&node->root_dir);
        CString_Destruct(&node->volume_path);
        lib_operator_delete((uint32_t)(uintptr_t)node);
        node = next;
    }
    CString_Destruct(&this->volume_label);
    CString_Destruct(&this->cwd);
    CString_Destruct(&this->current_drive);
    return 0;
}

/* 0x4208c0 */
AM_THISCALL uint32_t StrList_FindOrAppendNode(struct DriveManager *self, uint32_t a2)
{
    struct DriveNode *found;
    struct DriveNode *node;
    struct DriveNode *tail;

    AM_TRACE(0x4208c0);
    found = (struct DriveNode *)(uintptr_t)StrList_FindNodeByString((int32_t)(uintptr_t)self, (const char *)(a2));
    if (found != NULL) {
        return (uint32_t)(uintptr_t)found->root_dir.data;
    }

    node = (struct DriveNode *)(uintptr_t)lib_operator_new(0x18);
    if (node != NULL) {
        CString_Construct(&node->volume_path);
        CString_Construct(&node->root_dir);
    }
    CString_AssignSz(&node->volume_path, (const char *)(uintptr_t)a2);
    Path_NormalizeSlashesAndEnsureTrailingSlash(&node->volume_path);
    node->volume_path_length = CString_Header(&node->volume_path)->nDataLength;
    StrListNode_FindFileMatch((int32_t)(uintptr_t)self, (struct DriveNode *)((uint32_t)(uintptr_t)node));

    tail = self->drive_list_tail;
    if (tail != NULL) {
        tail->next = node;
    } else {
        self->drive_list_head = node;
    }
    node->prev_node = self->drive_list_tail;
    node->next = NULL;
    self->drive_list_tail = node;

    return (uint32_t)(uintptr_t)node->root_dir.data;
}

/* 0x4209a0 */
AM_THISCALL uint32_t StrList_RemoveByString(struct DriveManager *self, const char *path)
{
    AM_TRACE(0x4209a0);

    struct DriveNode *node = StrList_FindNodeByString(self, path);

    if (node == NULL) {
        return 0;
    }

    if (node == self->drive_list_head) {
        self->drive_list_head = node->next;
    }

    if (node == self->drive_list_tail) {
        self->drive_list_tail = node->prev_node;
    }

    if (node->prev_node != NULL) {
        node->prev_node->next = node->next;
    }

    if (node->next != NULL) {
        node->next->prev_node = node->prev_node;
    }

    StrListNode_DestroyStrings(node);
    lib_operator_delete((uint32_t)node);

    return 1;
}

/* 0x420a00 */
AM_THISCALL void StrListNode_DestroyStrings(struct DriveNode *self)
{
    AM_TRACE(0x420a00);
    CString_Destruct(&self->root_dir);
    CString_Destruct(&self->volume_path);
}

/* 0x420a50 */
AM_THISCALL uint32_t fn_420a50(int32_t arg_1)
{
    AM_TRACE(0x420a50);
    struct NetConnection *this = (struct NetConnection *)arg_1;
    void **ptr = (void ** )(this->field_0x010);
    while (ptr != 0) {
        ptr = *(void ***)ptr;
    }
    return 0;
}

/* 0x420a60 */
AM_THISCALL uint32_t DriveManager_FindCdromByVolumeLabel(struct DriveManager *self, char *target)
{
    char *volume_name;
    char *drive_strings;
    char *drive_strings_alloc;
    uint32_t status;
    uint32_t drive_buffer_size;
    DWORD length;

    AM_TRACE(0x420a60);
    if (target == NULL)
        target = self->volume_label.data;

    length = imp_GetLogicalDriveStringsA(0, NULL);
    drive_buffer_size = length + 1U;
    drive_strings_alloc = (char *)(uintptr_t)lib_malloc(drive_buffer_size);
    drive_strings = drive_strings_alloc;
    imp_GetLogicalDriveStringsA(length + 1U, drive_strings);

    volume_name = (char *)(uintptr_t)lib_malloc(0x105U);
    status = 1U;
    while (*drive_strings != '\0' && status != 0U) {
        if (imp_GetDriveTypeA(drive_strings) == 5U) {
            if (target == NULL || *target == '\0') {
                status = 0U;
            } else if (imp_GetVolumeInformationA(
                           drive_strings, volume_name, 0x104U, NULL, NULL,
                           NULL, NULL, 0U) != 0) {
                status = lib_stricmp(target, volume_name) != 0 ? 2U : 0U;
            }
        }

        if (status == 0U)
            CString_AssignSz(&self->current_drive, drive_strings);

        do {
            ++drive_strings;
        } while (*drive_strings != '\0');
        ++drive_strings;
    }

    lib_free(drive_strings_alloc);
    lib_free(volume_name);
    self->cdrom_search_status = (int32_t)status;
    return status;
}

/* 0x420b50 */
AM_THISCALL int32_t DriveManager_420b50(struct DriveManager *self, uint32_t a2)
{
    int32_t result;

    AM_TRACE(0x420b50);
    result = (int32_t)StrList_FindOrAppendNode((int32_t)(uintptr_t)self, a2);
    self->current_path = result;
    if (result != 0) {
        lib_chdir((char *)(uintptr_t)result);
    }
    return result;
}

/* 0x420b80 */
AM_THISCALL uint32_t fn_420b80(struct DriveManager *this, uint32_t a2)
{
    AM_TRACE(0x420b80);

    DriveManager_420b50(this, (uint32_t)a_4b31c4);
    return DriveManager_420b50(this, a2);
}

/* 0x420ba0 */
AM_THISCALL struct DriveNode *StrList_FindNodeByString(struct DriveManager *self, const char *path)
{
    struct CString local_str;
    struct DriveNode *cur;
    int32_t len;

    AM_TRACE(0x420ba0);
    cur = self->drive_list_head;
    CString_Construct(&local_str);
    CString_AssignSz(&local_str, path);
    Path_NormalizeSlashesAndEnsureTrailingSlash(&local_str);
    len = CString_Header(&local_str)->nDataLength;
    while (cur != NULL) {
        if (len == cur->volume_path_length &&
            lib_mbscmp(local_str.data, cur->volume_path.data) == 0) {
            break;
        }
        cur = cur->next;
    }
    CString_Destruct(&local_str);
    return cur;
}

/* 0x420c40 */
AM_THISCALL uint32_t StrListNode_FindFileMatch(struct DriveManager *self, struct DriveNode *search)
{
    AM_TRACE(0x420c40);
    if (self->skip_cwd_search == 0) {
        if (File_FindFirstMatch(self, &self->cwd, search) != 0) {
            return 1;
        }
    }
    if (File_FindFirstMatch(self, &self->current_drive, search) != 0) {
        return 1;
    }
    CString_SetAt(&search->root_dir, 0, 0);
    return 0;
}

/* 0x420ca0 */
AM_THISCALL uint32_t File_FindFirstMatch(struct DriveManager *self, CString *directory, struct DriveNode *search)
{
    AM_TRACE(0x420ca0);
    struct CFileFind finder;
    char pattern[MAX_PATH];
    char full_path[MAX_PATH];
    char *dest = pattern;
    const char *source;
    uint32_t found;

    (void)self;
    lib_CFileFind_CFileFind(&finder);
    lib_makepath(pattern, NULL, directory->data, search->volume_path.data, NULL);
    lib_fullpath(full_path, pattern, (char *)(sizeof(full_path)));
    CString_AssignSz(&search->root_dir, full_path);
    Path_NormalizeSlashesAndEnsureTrailingSlash(&search->root_dir);
    search->root_directory_length = CString_Header(&search->root_dir)->nDataLength;

    source = full_path;
    while ((*dest = *source++) != '\0')
        ++dest;
    source = a_4b31c8;
    while ((*dest++ = *source++) != '\0')
        ;

    found = lib_CFileFind_FindFile(&finder, pattern, 0) &&
            lib_CFileFind_FindNextFile(&finder);
    CFileFind_Destruct(&finder);
    return found;
}

/* 0x420df0 */
AM_STDCALL void Path_NormalizeSlashesAndEnsureTrailingSlash(CString *path)
{
    AM_TRACE(0x420df0);
    int len = CString_Header(path)->nDataLength;
    for (int i = 0; i < len; i++)
        if (path->data[i] == '\\')
            CString_SetAt(path, i, '/');
    if (path->data[len - 1] != '/')
        CString_AppendSz(path, (const char *)0x4b31cc);
}

/* 0x420e40 */
AM_THISCALL uint32_t DriveManager_ChdirDotThenPath(int32_t arg_1)
{
    uint32_t result;

    AM_TRACE(0x420e40);
    result = (uint32_t)DriveManager_420b50((int32_t)(uintptr_t)a_4fe4a0, (uint32_t)(uintptr_t)a_4b31c4);
    if (arg_1 != 0) {
        result = (uint32_t)DriveManager_420b50((int32_t)(uintptr_t)a_4fe4a0, (uint32_t)arg_1);
    }
    return result;
}
