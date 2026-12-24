// main_rel unit .text 0x13F2A0-0x13F3BC
//
// DVD file slot: close and size.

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

extern "C" int DVDClose(void* info);

extern "C" int fn_1_13F2A0(void* self, void** file) {
    if (file == 0 || *file != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (DVDClose((char*)file + 4) == 0) {
        fn_1_13BC68(self, 1);
        clearFile(file);
        return 0;
    }
    clearFile(file);
    return 1;
}

extern "C" unsigned int fn_1_13F378(void* self, void** file) {
    if (file == 0 || *file != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    return U32(file, 0x38);
}
