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
    return (uint32_t)((struct DriveManager *)((struct DriveManager *)a_4fe4a0))->Obj420740_InitFromCwd((const char *)s_4b31bc);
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
    return ((struct DriveManager *)(a_4fe4a0))->Obj420820_DestroyNodesAndCStrings();
}

/* 0x420740 */
struct DriveManager * DriveManager::Obj420740_InitFromCwd(const char *target)
{
    struct DriveManager * self = this;
    char cwd[0x104];

    AM_TRACE(0x420740);
    ((struct ObjUntyped *)(&self->current_drive))->CString_Construct();
    ((struct ObjUntyped *)(&self->cwd))->CString_Construct();
    ((struct ObjUntyped *)(&self->volume_label))->CString_Construct();
    ((struct ObjUntyped *)(&self->volume_label))->CString_AssignSz(target);
    ((struct DriveManager *)(self))->DriveManager_FindCdromByVolumeLabel(self->volume_label.data);
    lib_getcwd((uint32_t)(uintptr_t)cwd, 0x104U);
    ((struct ObjUntyped *)(&self->cwd))->CString_AssignSz(cwd);
    self->drive_list_tail = NULL;
    self->drive_list_head = NULL;
    if (lib_strnicmp(self->current_drive.data, cwd, 3) == 0) {
        g_game->running_from_cdrom = 1;
    }
    return self;
}

/* 0x420820 */
uint32_t DriveManager::Obj420820_DestroyNodesAndCStrings(void)
{
    struct DriveManager * self_ = this;
    AM_TRACE(0x420820);
    struct DriveNode *node = self_->drive_list_head;
    struct DriveNode *next;

    while (node != NULL) {
        next = node->next;
        ((struct ObjUntyped *)(&node->root_dir))->CString_Destruct();
        ((struct ObjUntyped *)(&node->volume_path))->CString_Destruct();
        lib_operator_delete((uint32_t)(uintptr_t)node);
        node = next;
    }
    ((struct ObjUntyped *)(&self_->volume_label))->CString_Destruct();
    ((struct ObjUntyped *)(&self_->cwd))->CString_Destruct();
    ((struct ObjUntyped *)(&self_->current_drive))->CString_Destruct();
    return 0;
}

/* 0x4208c0 */
uint32_t DriveManager::StrList_FindOrAppendNode(uint32_t a2)
{
    struct DriveManager * self = this;
    struct DriveNode *found;
    struct DriveNode *node;
    struct DriveNode *tail;

    AM_TRACE(0x4208c0);
    found = (struct DriveNode *)(uintptr_t)((struct DriveManager *)((int32_t)(uintptr_t)self))->StrList_FindNodeByString((const char *)(a2));
    if (found != NULL) {
        return (uint32_t)(uintptr_t)found->root_dir.data;
    }

    node = (struct DriveNode *)(uintptr_t)lib_operator_new(0x18);
    if (node != NULL) {
        ((struct ObjUntyped *)(&node->volume_path))->CString_Construct();
        ((struct ObjUntyped *)(&node->root_dir))->CString_Construct();
    }
    ((struct ObjUntyped *)(&node->volume_path))->CString_AssignSz((const char *)(uintptr_t)a2);
    Path_NormalizeSlashesAndEnsureTrailingSlash(&node->volume_path);
    node->volume_path_length = CString_Header(&node->volume_path)->nDataLength;
    ((struct DriveManager *)((int32_t)(uintptr_t)self))->StrListNode_FindFileMatch((struct DriveNode *)((uint32_t)(uintptr_t)node));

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
uint32_t DriveManager::StrList_RemoveByString(const char *path)
{
    struct DriveManager * self = this;
    AM_TRACE(0x4209a0);

    struct DriveNode *node = ((struct DriveManager *)(self))->StrList_FindNodeByString(path);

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

    ((struct DriveNode *)(node))->StrListNode_DestroyStrings();
    lib_operator_delete((uint32_t)node);

    return 1;
}

/* 0x420a00 */
void DriveNode::StrListNode_DestroyStrings(void)
{
    struct DriveNode * self = this;
    AM_TRACE(0x420a00);
    ((struct ObjUntyped *)(&self->root_dir))->CString_Destruct();
    ((struct ObjUntyped *)(&self->volume_path))->CString_Destruct();
}

/* 0x420a50 */
uint32_t ObjUntyped::fn_420a50(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x420a50);
    struct NetConnection *self_ = (struct NetConnection *)arg_1;
    void **ptr = (void ** )(self_->field_0x010);
    while (ptr != 0) {
        ptr = *(void ***)ptr;
    }
    return 0;
}

/* 0x420a60 */
uint32_t DriveManager::DriveManager_FindCdromByVolumeLabel(char *target)
{
    struct DriveManager * self = this;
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
            ((struct ObjUntyped *)(&self->current_drive))->CString_AssignSz(drive_strings);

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
int32_t DriveManager::DriveManager_420b50(uint32_t a2)
{
    struct DriveManager * self = this;
    int32_t result;

    AM_TRACE(0x420b50);
    result = (int32_t)((struct DriveManager *)((int32_t)(uintptr_t)self))->StrList_FindOrAppendNode(a2);
    self->current_path = result;
    if (result != 0) {
        lib_chdir((char *)(uintptr_t)result);
    }
    return result;
}

/* 0x420b80 */
uint32_t DriveManager::fn_420b80(uint32_t a2)
{
    struct DriveManager * self_ = this;
    AM_TRACE(0x420b80);

    ((struct DriveManager *)(self_))->DriveManager_420b50((uint32_t)a_4b31c4);
    return ((struct DriveManager *)(self_))->DriveManager_420b50(a2);
}

/* 0x420ba0 */
struct DriveNode * DriveManager::StrList_FindNodeByString(const char *path)
{
    struct DriveManager * self = this;
    struct CString local_str;
    struct DriveNode *cur;
    int32_t len;

    AM_TRACE(0x420ba0);
    cur = self->drive_list_head;
    ((struct ObjUntyped *)(&local_str))->CString_Construct();
    ((struct ObjUntyped *)(&local_str))->CString_AssignSz(path);
    Path_NormalizeSlashesAndEnsureTrailingSlash(&local_str);
    len = CString_Header(&local_str)->nDataLength;
    while (cur != NULL) {
        if (len == cur->volume_path_length &&
            lib_mbscmp(local_str.data, cur->volume_path.data) == 0) {
            break;
        }
        cur = cur->next;
    }
    ((struct ObjUntyped *)(&local_str))->CString_Destruct();
    return cur;
}

/* 0x420c40 */
uint32_t DriveManager::StrListNode_FindFileMatch(struct DriveNode *search)
{
    struct DriveManager * self = this;
    AM_TRACE(0x420c40);
    if (self->skip_cwd_search == 0) {
        if (((struct DriveManager *)(self))->File_FindFirstMatch(&self->cwd, search) != 0) {
            return 1;
        }
    }
    if (((struct DriveManager *)(self))->File_FindFirstMatch(&self->current_drive, search) != 0) {
        return 1;
    }
    ((struct ObjUntyped *)(&search->root_dir))->CString_SetAt(0, 0);
    return 0;
}

/* 0x420ca0 */
uint32_t DriveManager::File_FindFirstMatch(CString *directory, struct DriveNode *search)
{
    struct DriveManager * self = this;
    AM_TRACE(0x420ca0);
    struct CFileFind finder;
    char pattern[MAX_PATH];
    char full_path[MAX_PATH];
    char *dest = pattern;
    const char *source;
    uint32_t found;

    (void)self;
    ((struct CFileFind *)(&finder))->lib_CFileFind_CFileFind();
    lib_makepath(pattern, NULL, directory->data, search->volume_path.data, NULL);
    lib_fullpath(full_path, pattern, (char *)(sizeof(full_path)));
    ((struct ObjUntyped *)(&search->root_dir))->CString_AssignSz(full_path);
    Path_NormalizeSlashesAndEnsureTrailingSlash(&search->root_dir);
    search->root_directory_length = CString_Header(&search->root_dir)->nDataLength;

    source = full_path;
    while ((*dest = *source++) != '\0')
        ++dest;
    source = a_4b31c8;
    while ((*dest++ = *source++) != '\0')
        ;

    found = ((struct ObjUntyped *)(&finder))->lib_CFileFind_FindFile(pattern, 0) &&
            ((struct ObjUntyped *)(&finder))->lib_CFileFind_FindNextFile();
    ((struct CFileFind *)(&finder))->fn_46dd00();
    return found;
}

/* 0x420df0 */
void AM_STDCALL Path_NormalizeSlashesAndEnsureTrailingSlash(CString *path)
{
    AM_TRACE(0x420df0);
    int len = CString_Header(path)->nDataLength;
    for (int i = 0; i < len; i++)
        if (path->data[i] == '\\')
            ((struct ObjUntyped *)(path))->CString_SetAt(i, '/');
    if (path->data[len - 1] != '/')
        ((struct ObjUntyped *)(path))->CString_AppendSz((const char *)0x4b31cc);
}

/* 0x420e40 */
uint32_t ObjUntyped::DriveManager_ChdirDotThenPath(void)
{
    int32_t arg_1 = (int32_t)this;
    uint32_t result;

    AM_TRACE(0x420e40);
    result = (uint32_t)((struct DriveManager *)((int32_t)(uintptr_t)a_4fe4a0))->DriveManager_420b50((uint32_t)(uintptr_t)a_4b31c4);
    if (arg_1 != 0) {
        result = (uint32_t)((struct DriveManager *)((int32_t)(uintptr_t)a_4fe4a0))->DriveManager_420b50((uint32_t)arg_1);
    }
    return result;
}
