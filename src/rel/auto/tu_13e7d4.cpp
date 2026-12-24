// main_rel unit .text 0x13E7D4-0x13E804
//
// DVD file slot initialiser.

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

extern "C" void fn_1_13E7D4(void* rec) {
    clearFile(rec);
}
