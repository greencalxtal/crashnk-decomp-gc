// Engine unit .text 0x8004FB34..0x8004FB98: constructor of the object at
// lbl_802334F8 (1 function, 0x64 bytes). It installs the class vtable, clears
// one 0x9C-byte array and copies a second one from .data. Retail name unknown;
// it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" char lbl_801F9998[];
extern "C" char lbl_801F8F00[];
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);

// 0x140 bytes: vtable, two 39-word arrays and a tail word.
struct CapList {
    void* vtable;       // 0x00
    igU32 list1[0x27];  // 0x04
    igU32 list2[0x27];  // 0xA0
    igU32 field13C;     // 0x13C
};

extern "C" CapList* fn_8004FB34(CapList* self) {
    self->vtable = lbl_801F9998;
    self->field13C = 0;
    memset(self->list1, 0, 0x9C);
    memcpy(self->list2, lbl_801F8F00, 0x9C);
    return self;
}
