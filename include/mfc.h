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
    AM_THISCALL void (*Enable)(struct CCmdUI *self, int32_t on);
    AM_THISCALL void (*SetCheck)(struct CCmdUI *self, int32_t check);
    AM_THISCALL void (*SetRadio)(struct CCmdUI *self, int32_t on);
    AM_THISCALL void (*SetText)(struct CCmdUI *self, const char *text);
};
struct CCmdUI {
    const struct CCmdUI_vtbl *vtbl;
};

struct CFileFind {
    const void *vtable;
    unsigned char storage[0x18];
};

struct TreeViewWnd {
    unsigned char unknown_0x000[0x1c];
    void *field_0x01c;
};

struct TreeItemData {
    unsigned char unknown_0x000[0x10];
    unsigned int keep_on_clear;
};

struct CrtFile {
    char *_ptr;
    int _cnt;
    char *_base;
    int _flag;
    int _file;
    int _charbuf;
    int _bufsiz;
    char *_tmpfname;
};
#define CRT_IOEOF 0x10
#define CRT_IOERR 0x20

struct AfxModuleState {
    void *field_0x000;
    void *field_0x004;
    void *hInstance;
    void *hResource;
};

#endif
