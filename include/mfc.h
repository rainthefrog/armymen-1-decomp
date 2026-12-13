#ifndef AM_MFC_H
#define AM_MFC_H

typedef struct CString {
    char *data;
} CString;

typedef struct CStringData {
    long nRefs;
    int nDataLength;
    int nAllocLength;
} CStringData;
#define CString_Header(s) ((const CStringData *)(s)->data - 1)

struct CCmdUI;
struct CCmdUI_vtbl {
    void (CCmdUI::*Enable)(int32_t on);
    void (CCmdUI::*SetCheck)(int32_t check);
    void (CCmdUI::*SetRadio)(int32_t on);
    void (CCmdUI::*SetText)(const char *text);
};
struct CCmdUI {
    const struct CCmdUI_vtbl *vtbl;
};

struct CFileFind {
    const void *vtable;
    unsigned char storage[0x18];
    AM_METHODS(CFileFind)
};

struct TreeViewWnd {
    unsigned char unknown_0x000[0x1c];
    void *hwnd;
};

struct TreeItemPayload {
    unsigned char unknown_0x000[0x10];
    unsigned int retain_item;
};

struct FileStream {
    char *_ptr;
    int _cnt;
    char *_base;
    int stream_flags;
    int _file;
    int _charbuf;
    int _bufsiz;
    char *_tmpfname;
    AM_METHODS(FileStream)
};
#define CRT_IOEOF 0x10
#define CRT_IOERR 0x20

struct AfxModuleState {
    void *field_0x000;
    void *field_0x004;
    void *instance_handle;
    void *resource_handle;
};

#endif
