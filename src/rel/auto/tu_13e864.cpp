// main_rel unit .text 0x13E864-0x13EF18
//
// DVD device: singleton creation and release, path resolution over the
// search path list, and file open. Four file slots of 0x6C bytes at +0x394.

#include "vvfs.h"

static inline void clearFile(void* rec) {
    I32(rec, 0x0) = 0;
    I32(rec, 0x40) = 0;
    I32(rec, 0x44) = 0x800;
    I32(rec, 0x48) = 0;
    I32(rec, 0x50) = 0;
    I32(rec, 0x54) = 0;
    I32(rec, 0x5C) = 0;
    I32(rec, 0x60) = 0;
    I32(rec, 0x68) = 0;
}


extern "C" {
extern void* lbl_1_bss_48C08;
extern int lbl_1_bss_48C0C;
extern char lbl_1_data_1B270[];
extern char lbl_1_data_1B28C[];
extern void* lbl_1_data_1B2C4[];
extern int __OSCurrHeap;
void* fn_1_13BB68(void* self, void* heap, void* name);
void* fn_1_13E79C(void* self, int flags);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void DVDInit();
int DVDConvertPathToEntrynum(const char* path);
int DVDFastOpen(int entrynum, void* info);
void* OSAllocFromHeap(int heap, unsigned int size);
void OSFreeToHeap(int heap, void* ptr);
}

extern "C" void* vvFsDeviceGCNDvd_getMetaObject(void* heap) {
    lbl_1_bss_48C0C++;
    if (lbl_1_bss_48C08 == 0) {
        void* obj = ((void* (*)(void*, int))(*(void***)heap)[0x1C / 4])(heap, 0x548);
        if (obj != 0) {
            fn_1_13BB68(obj, heap, lbl_1_data_1B270);
            *(void**)STR(obj, 4) = lbl_1_data_1B2C4;
            fn_80007024(STR(obj, 0x394), (void*)fn_1_13E79C, 0, 0x6C, 4);
            DVDInit();
            strcpy(STR(obj, 0x38C), lbl_1_data_1B270 + 0x14);
        }
        lbl_1_bss_48C08 = obj;
        ((VVFs*)obj)->vBC(lbl_1_data_1B270 + 0x18);
        ((VVFs*)lbl_1_bss_48C08)->vC0(lbl_1_data_1B270 + 0x18);
        ((VVFs*)lbl_1_bss_48C08)->vB4(lbl_1_data_1B270 + 0x18);
        strcpy(STR(lbl_1_bss_48C08, 0x20C), lbl_1_data_1B270 + 0x14);
        void* buffers = OSAllocFromHeap(__OSCurrHeap, 0x2000);
        *(void**)STR(lbl_1_bss_48C08, 0x544) = buffers;
        for (int i = 0; i < 4; i++) {
            clearFile(STR(lbl_1_bss_48C08, 0x394 + i * 0x6C));
            *(char**)STR(lbl_1_bss_48C08, 0x3E0 + i * 0x6C) =
                *(char**)STR(lbl_1_bss_48C08, 0x544) + i * 0x800;
        }
    }
    return lbl_1_bss_48C08;
}

// Retail tears the device down while the reference count is still non-zero
// after the decrement; kept as is.
extern "C" void fn_1_13EA38(void* self) {
    if (--lbl_1_bss_48C0C == 0)
        return;
    for (int i = 0; i < 4; i++) {
        char* file = STR(self, 0x394 + i * 0x6C);
        if (*(void**)file != 0) {
            while (((VVFs*)self)->v44(file) != 1 &&
                   ((VVFs*)self)->v44(file) != 0) {
            }
            ((VVFs*)self)->v38(file);
        }
    }
    void* buffers = *(void**)STR(self, 0x544);
    if (buffers != 0) {
        OSFreeToHeap(__OSCurrHeap, buffers);
        *(void**)STR(self, 0x544) = 0;
    }
    ((VVFs*)self)->v08(-1);
    void* heap = *(void**)self;
    ((void (*)(void*, void*))(*(void***)heap)[0x2C / 4])(heap, self);
}

// Splits the next entry off the search path list and makes it the current
// directory, relative to the saved one.
static inline void nextDirectory(void* self, const char*& paths, const char* cwd) {
    char part[0x80];
    const char* split = strstr(paths, lbl_1_data_1B28C);
    if (split != 0) {
        fn_1_13A3B0(part, paths, 0x80, split - paths);
        paths = split + 1;
    } else {
        fn_1_13A368(part, paths, 0x80);
        paths = 0;
    }
    ((VVFs*)self)->vAC(cwd);
    ((VVFs*)self)->vAC(part);
}

// On success the resolved path is copied back into name.
extern "C" int fn_1_13EB54(void* self, char* name, int size) {
    if (name == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    char cwd[0x80];
    strcpy(cwd, (const char*)((VVFs*)self)->vA8());
    const char* paths = (const char*)((VVFs*)self)->vB8();
    int found = 0;
    for (;;) {
        char full[0xA0];
        if (((VVFs*)self)->vCC(name, full, 0xA0, 0, 1) == 0)
            return 0;
        if (DVDConvertPathToEntrynum(full) != -1) {
            found = 1;
            fn_1_13A368(name, full, size);
            break;
        }
        if (paths == 0 || *paths == 0)
            break;
        nextDirectory(self, paths, cwd);
    }
    ((VVFs*)self)->vAC(cwd);
    return found;
}

extern "C" void* fn_1_13ECE8(void* self, const char* name, int mode) {
    if (name == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (mode & 2) {
        fn_1_13BC68(self, 7);
        return 0;
    }
    if (!(mode & 1)) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    char* file = 0;
    for (int i = 0; i < 4; i++) {
        if (*(void**)STR(self, 0x394 + i * 0x6C) == 0) {
            file = STR(self, 0x394 + i * 0x6C);
            break;
        }
    }
    if (file == 0) {
        fn_1_13BC68(self, 0xCB);
        return 0;
    }
    char cwd[0x80];
    strcpy(cwd, (const char*)((VVFs*)self)->vA8());
    const char* paths = (const char*)((VVFs*)self)->vB8();
    u8 opened = 0;
    for (;;) {
        char full[0xA0];
        if (((VVFs*)self)->vCC(name, full, 0xA0, 0, 1) == 0)
            return 0;
        int entry = DVDConvertPathToEntrynum(full);
        if (entry != -1 && DVDFastOpen(entry, file + 4) != 0) {
            opened = 1;
            break;
        }
        if (paths == 0 || *paths == 0)
            break;
        nextDirectory(self, paths, cwd);
    }
    ((VVFs*)self)->vAC(cwd);
    if (!opened) {
        fn_1_13BC68(self, 0xCA);
        return 0;
    }
    *(void**)file = self;
    return file;
}
