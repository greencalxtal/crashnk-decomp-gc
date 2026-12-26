// Engine unit .text 8001CC80..8001CDB4: a debug check and a whole-object field
// initializer (2 functions). Retail names unknown; they keep their fn_
// symbols. Flags: cflags_engine in configure.py (GC/2.7).
//
// fn_8001CC80 reports when a value other than 0xBB8 arrives while debug level
// byte +0x75 is 1 and the report was not silenced yet.
// fn_8001CCF4 writes the initial value of every field of the object (zero,
// 0x80000 at +0x78, -1 at +0x7C..+0x88); the stores are kept in retail order
// because that is what the matched code does.

#include "ig/ig_types.h"

extern "C" int fn_80064468(const char* fmt, ...);
extern "C" char lbl_801F0A7C[];
extern "C" igU8 lbl_802329E8;

extern "C" void fn_8001CC80(void* self, igS32 value) {
    if (value != 0xBB8 && *(igU8*)((char*)self + 0x75) == 1 && lbl_802329E8 == 0) {
        int r = fn_80064468(lbl_801F0A7C, 0xBB8, value);
        if (r != 1 && r == 2)
            lbl_802329E8 = 1;
    }
}

extern "C" void* fn_8001CCF4(void* self) {
    char* p = (char*)self;
    *(igU32*)(p + 0x394) = 0;
    *(igU32*)(p + 0x398) = 0;
    *(igU8*)(p + 0x14) = 0;
    *(igU8*)(p + 0x15) = 0;
    *(igU8*)(p + 0x16) = 0;
    *(igU8*)(p + 0x0) = 0;
    *(igU32*)(p + 0x18) = 0;
    *(igU32*)(p + 0x30) = 0;
    *(igU32*)(p + 0x20) = 0;
    *(igU32*)(p + 0x24) = 0;
    *(igU32*)(p + 0x28) = 0;
    *(igU32*)(p + 0x2C) = 0;
    *(igU32*)(p + 0x38) = 0;
    *(igU32*)(p + 0x44) = 0;
    *(igU32*)(p + 0x48) = 0;
    *(igU8*)(p + 0x70) = 0;
    *(igU8*)(p + 0x71) = 0;
    *(igU8*)(p + 0x72) = 0;
    *(igU8*)(p + 0x73) = 0;
    *(igU8*)(p + 0x74) = 0;
    *(igU8*)(p + 0x75) = 0;
    *(igU8*)(p + 0x76) = 0;
    *(igU32*)(p + 0x78) = 0x00080000;
    *(igU32*)(p + 0x7C) = (igU32)-1;
    *(igU32*)(p + 0x80) = (igU32)-1;
    *(igU32*)(p + 0x84) = (igU32)-1;
    *(igU32*)(p + 0x88) = (igU32)-1;
    *(igU8*)(p + 0x8C) = 0;
    *(igU8*)(p + 0x10C) = 0;
    *(igU8*)(p + 0x18C) = 0;
    *(igU8*)(p + 0x20C) = 0;
    *(igU8*)(p + 0x30C) = 0;
    *(igU32*)(p + 0x50) = 0;
    *(igU32*)(p + 0x54) = 0;
    *(igU32*)(p + 0x34) = 0;
    *(igU8*)(p + 0x5C) = 0;
    *(igU32*)(p + 0x60) = 0;
    *(igU32*)(p + 0x58) = 0;
    *(igU32*)(p + 0x64) = 0;
    *(igU32*)(p + 0x68) = 0;
    *(igU32*)(p + 0x3C) = 0;
    *(igU32*)(p + 0x390) = 0;
    *(igU32*)(p + 0x4C) = 0;
    *(igU32*)(p + 0x6C) = 0;
    return self;
}
