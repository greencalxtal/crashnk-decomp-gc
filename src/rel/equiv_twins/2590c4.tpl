//@ group: fn_1_2590C4
//@ reference: fn_1_2590C4
// 260 B, 2 copies. Mode-1 teardown: for the two lists at +0x1C and +0x20,
// walks the 8-byte entries and replaces a match of self through ${s1} on
// list+8 (erase-and-return-iterator), then calls vtable slot +0xC on self,
// ${s2}(self, 1) and clears both list pointers; always returns 0. No other
// mode does anything.
#include "rel/twins.h"

struct Eq2590C4List {
    u8 pad0[0xC];
    u32 count;      // 0x0C
    u8* items;      // 0x10
};

struct Eq2590C4Self;

struct Eq2590C4Vt {
    virtual void v0();   // 0x00
    virtual void v1();   // 0x04
    virtual void v2();   // 0x08
    virtual void v3();   // 0x0C
};

struct Eq2590C4Self {
    Eq2590C4Vt* vt;         // 0x00
    u8 pad4[0x18];
    Eq2590C4List* f1C;      // 0x1C
    Eq2590C4List* f20;      // 0x20
};

extern "C" {
u8* ${s1}(void* list);
void ${s2}(Eq2590C4Self* self, int one);
}

extern "C" int ${name}(Eq2590C4Self* self, void* a, void* b, int mode) {
    if (mode == 1) {
        if (self->f1C != 0) {
            u8* end = self->f1C->items + self->f1C->count * 8;
            u8* p = self->f1C->items;
            while (p < end) {
                if (*(u32*)p == (u32)self) {
                    p = ${s1}((u8*)self->f1C + 8);
                } else {
                    p += 8;
                }
                end = self->f1C->items + self->f1C->count * 8;
            }
        }
        if (self->f20 != 0) {
            u8* end = self->f20->items + self->f20->count * 8;
            u8* p = self->f20->items;
            while (p < end) {
                if (*(u32*)p == (u32)self) {
                    p = ${s1}((u8*)self->f20 + 8);
                } else {
                    p += 8;
                }
                end = self->f20->items + self->f20->count * 8;
            }
        }
        self->vt->v3();
        ${s2}(self, 1);
        self->f20 = 0;
        self->f1C = 0;
    }
    return 0;
}
