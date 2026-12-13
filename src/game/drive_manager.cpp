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

/* 0x420700 */
uint32_t DriveManager_Init(void)
{
    DriveManager_ConstructDefault();
    return DriveManager_RegisterExit();
}

/* 0x420710 */
uint32_t DriveManager_ConstructDefault(void)
{
    return (uint32_t)((struct DriveManager *)((struct DriveManager *)a_4fe4a0))->DriveManager_Construct((const char *)s_4b31bc);
}

/* 0x420720 */
int DriveManager_RegisterExit(void)
{
    return crt_atexit((am_fn_void)DriveManager_DestroyAtExit);
}

/* 0x420730 */
uint32_t DriveManager_DestroyAtExit(void)
{
    return ((struct DriveManager *)(a_4fe4a0))->DriveManager_Destroy();
}

/* 0x420740 */
struct DriveManager * DriveManager::DriveManager_Construct(const char *target)
{
    struct DriveManager * self = this;
    char cwd[0x104];

    ((struct ObjUntyped *)(&self->cdrom_path))->CString_Construct();
    ((struct ObjUntyped *)(&self->working_directory))->CString_Construct();
    ((struct ObjUntyped *)(&self->volume_label))->CString_Construct();
    ((struct ObjUntyped *)(&self->volume_label))->CString_AssignSz(target);
    ((struct DriveManager *)(self))->DriveManager_FindCdrom(self->volume_label.data);
    lib_getcwd((uint32_t)(uintptr_t)cwd, 0x104U);
    ((struct ObjUntyped *)(&self->working_directory))->CString_AssignSz(cwd);
    self->list_tail = NULL;
    self->list_head = NULL;
    if (lib_strnicmp(self->cdrom_path.data, cwd, 3) == 0) {
        g_game->running_from_cdrom = 1;
    }
    return self;
}

/* 0x420820 */
uint32_t DriveManager::DriveManager_Destroy(void)
{
    struct DriveManager * self_ = this;
    struct DriveNode *node = self_->list_head;
    struct DriveNode *next;

    while (node != NULL) {
        next = node->next;
        ((struct ObjUntyped *)(&node->absolute_path))->CString_Destruct();
        ((struct ObjUntyped *)(&node->relative_path))->CString_Destruct();
        lib_operator_delete((uint32_t)(uintptr_t)node);
        node = next;
    }
    ((struct ObjUntyped *)(&self_->volume_label))->CString_Destruct();
    ((struct ObjUntyped *)(&self_->working_directory))->CString_Destruct();
    ((struct ObjUntyped *)(&self_->cdrom_path))->CString_Destruct();
    return 0;
}

/* 0x4208c0 */
uint32_t DriveManager::DriveManager_ResolvePath(uint32_t a2)
{
    struct DriveManager * self = this;
    struct DriveNode *found;
    struct DriveNode *node;
    struct DriveNode *tail;

    found = (struct DriveNode *)(uintptr_t)((struct DriveManager *)((int32_t)(uintptr_t)self))->DriveManager_FindPathNode((const char *)(a2));
    if (found != NULL) {
        return (uint32_t)(uintptr_t)found->absolute_path.data;
    }

    node = (struct DriveNode *)(uintptr_t)lib_operator_new(0x18);
    if (node != NULL) {
        ((struct ObjUntyped *)(&node->relative_path))->CString_Construct();
        ((struct ObjUntyped *)(&node->absolute_path))->CString_Construct();
    }
    ((struct ObjUntyped *)(&node->relative_path))->CString_AssignSz((const char *)(uintptr_t)a2);
    Path_Normalize(&node->relative_path);
    node->relative_path_length = CString_Header(&node->relative_path)->nDataLength;
    ((struct DriveManager *)((int32_t)(uintptr_t)self))->DriveManager_SearchDirectories((struct DriveNode *)((uint32_t)(uintptr_t)node));

    tail = self->list_tail;
    if (tail != NULL) {
        tail->next = node;
    } else {
        self->list_head = node;
    }
    node->previous = self->list_tail;
    node->next = NULL;
    self->list_tail = node;

    return (uint32_t)(uintptr_t)node->absolute_path.data;
}

/* 0x4209a0 */
uint32_t DriveManager::DriveManager_RemovePath(const char *path)
{
    struct DriveManager * self = this;

    struct DriveNode *node = ((struct DriveManager *)(self))->DriveManager_FindPathNode(path);

    if (node == NULL) {
        return 0;
    }

    if (node == self->list_head) {
        self->list_head = node->next;
    }

    if (node == self->list_tail) {
        self->list_tail = node->previous;
    }

    if (node->previous != NULL) {
        node->previous->next = node->next;
    }

    if (node->next != NULL) {
        node->next->previous = node->previous;
    }

    ((struct DriveNode *)(node))->DriveNode_Destroy();
    lib_operator_delete((uint32_t)node);

    return 1;
}

/* 0x420a00 */
void DriveNode::DriveNode_Destroy(void)
{
    struct DriveNode * node = this;
    ((struct ObjUntyped *)(&node->absolute_path))->CString_Destruct();
    ((struct ObjUntyped *)(&node->relative_path))->CString_Destruct();
}

/* 0x420a50 */
uint32_t ObjUntyped::DriveManager_WalkDriveList(void)
{
    int32_t node = (int32_t)this;
    struct NetConnection *self_ = (struct NetConnection *)node;
    void **link_cursor = (void ** )(self_->linked_record);
    while (link_cursor != 0) {
        link_cursor = *(void ***)link_cursor;
    }
    return 0;
}

/* 0x420a60 */
uint32_t DriveManager::DriveManager_FindCdrom(char *target)
{
    struct DriveManager * manager = this;
    char *volume_label_buffer;
    char *drive_cursor;
    char *drive_buffer;
    uint32_t search_status;
    uint32_t buffer_size;
    DWORD drive_list_length;

    if (target == NULL)
        target = manager->volume_label.data;

    drive_list_length = imp_GetLogicalDriveStringsA(0, NULL);
    buffer_size = drive_list_length + 1U;
    drive_buffer = (char *)(uintptr_t)lib_malloc(buffer_size);
    drive_cursor = drive_buffer;
    imp_GetLogicalDriveStringsA(drive_list_length + 1U, drive_cursor);

    volume_label_buffer = (char *)(uintptr_t)lib_malloc(0x105U);
    search_status = 1U;
    while (*drive_cursor != '\0' && search_status != 0U) {
        if (imp_GetDriveTypeA(drive_cursor) == 5U) {
            if (target == NULL || *target == '\0') {
                search_status = 0U;
            } else if (imp_GetVolumeInformationA(
                           drive_cursor, volume_label_buffer, 0x104U, NULL, NULL,
                           NULL, NULL, 0U) != 0) {
                search_status = lib_stricmp(target, volume_label_buffer) != 0 ? 2U : 0U;
            }
        }

        if (search_status == 0U)
            ((struct ObjUntyped *)(&manager->cdrom_path))->CString_AssignSz(drive_cursor);

        do {
            ++drive_cursor;
        } while (*drive_cursor != '\0');
        ++drive_cursor;
    }

    lib_free(drive_buffer);
    lib_free(volume_label_buffer);
    manager->cdrom_search_status = (int32_t)search_status;
    return search_status;
}

/* 0x420b50 */
int32_t DriveManager::DriveManager_ChangeDirectory(uint32_t relative_path)
{
    struct DriveManager * manager = this;
    int32_t absolute_path;

    absolute_path = (int32_t)((struct DriveManager *)((int32_t)(uintptr_t)manager))->DriveManager_ResolvePath(relative_path);
    manager->current_path = absolute_path;
    if (absolute_path != 0) {
        lib_chdir((char *)(uintptr_t)absolute_path);
    }
    return absolute_path;
}

/* 0x420b80 */
uint32_t DriveManager::DriveManager_ResetAndChangeDirectory(uint32_t relative_path)
{
    struct DriveManager * manager = this;

    ((struct DriveManager *)(manager))->DriveManager_ChangeDirectory((uint32_t)a_4b31c4);
    return ((struct DriveManager *)(manager))->DriveManager_ChangeDirectory(relative_path);
}

/* 0x420ba0 */
struct DriveNode * DriveManager::DriveManager_FindPathNode(const char *path)
{
    struct DriveManager * manager = this;
    struct CString local_str;
    struct DriveNode *cur;
    int32_t path_length;

    cur = manager->list_head;
    ((struct ObjUntyped *)(&local_str))->CString_Construct();
    ((struct ObjUntyped *)(&local_str))->CString_AssignSz(path);
    Path_Normalize(&local_str);
    path_length = CString_Header(&local_str)->nDataLength;
    while (cur != NULL) {
        if (path_length == cur->relative_path_length &&
            lib_mbscmp(local_str.data, cur->relative_path.data) == 0) {
            break;
        }
        cur = cur->next;
    }
    ((struct ObjUntyped *)(&local_str))->CString_Destruct();
    return cur;
}

/* 0x420c40 */
uint32_t DriveManager::DriveManager_SearchDirectories(struct DriveNode *node)
{
    struct DriveManager * manager = this;
    if (manager->skip_working_directory == 0) {
        if (((struct DriveManager *)(manager))->DriveNode_ProbeDirectory(&manager->working_directory, node) != 0) {
            return 1;
        }
    }
    if (((struct DriveManager *)(manager))->DriveNode_ProbeDirectory(&manager->cdrom_path, node) != 0) {
        return 1;
    }
    ((struct ObjUntyped *)(&node->absolute_path))->CString_SetAt(0, 0);
    return 0;
}

/* 0x420ca0 */
uint32_t DriveManager::DriveNode_ProbeDirectory(CString *base_directory, struct DriveNode *node)
{
    struct DriveManager * self = this;
    struct CFileFind finder;
    char file_pattern[MAX_PATH];
    char full_path[MAX_PATH];
    char *destination_cursor = file_pattern;
    const char *source_cursor;
    uint32_t file_match;

    (void)self;
    ((struct CFileFind *)(&finder))->lib_CFileFind_CFileFind();
    lib_makepath(file_pattern, NULL, base_directory->data, node->relative_path.data, NULL);
    lib_fullpath(full_path, file_pattern, (char *)(sizeof(full_path)));
    ((struct ObjUntyped *)(&node->absolute_path))->CString_AssignSz(full_path);
    Path_Normalize(&node->absolute_path);
    node->absolute_path_length = CString_Header(&node->absolute_path)->nDataLength;

    source_cursor = full_path;
    while ((*destination_cursor = *source_cursor++) != '\0')
        ++destination_cursor;
    source_cursor = a_4b31c8;
    while ((*destination_cursor++ = *source_cursor++) != '\0')
        ;

    file_match = ((struct ObjUntyped *)(&finder))->lib_CFileFind_FindFile(file_pattern, 0) &&
            ((struct ObjUntyped *)(&finder))->lib_CFileFind_FindNextFile();
    ((struct CFileFind *)(&finder))->fn_46dd00();
    return file_match;
}

/* 0x420df0 */
void AM_STDCALL Path_Normalize(CString *directory_path)
{
    int string_length = CString_Header(directory_path)->nDataLength;
    for (int i = 0; i < string_length; i++)
        if (directory_path->data[i] == '\\')
            ((struct ObjUntyped *)(directory_path))->CString_SetAt(i, '/');
    if (directory_path->data[string_length - 1] != '/')
        ((struct ObjUntyped *)(directory_path))->CString_AppendSz((const char *)am_addr_0x4b31cc);
}

/* 0x420e40 */
uint32_t ObjUntyped::DriveManager_ChdirDotThenPath(void)
{
    int32_t relative_path = (int32_t)this;
    uint32_t absolute_path;

    absolute_path = (uint32_t)((struct DriveManager *)((int32_t)(uintptr_t)a_4fe4a0))->DriveManager_ChangeDirectory((uint32_t)(uintptr_t)a_4b31c4);
    if (relative_path != 0) {
        absolute_path = (uint32_t)((struct DriveManager *)((int32_t)(uintptr_t)a_4fe4a0))->DriveManager_ChangeDirectory((uint32_t)relative_path);
    }
    return absolute_path;
}
