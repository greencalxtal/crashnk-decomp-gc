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

struct Eq2590C4Self {
    virtual void v2();      // 0x08
    virtual void v3();      // 0x0C
    u8 pad4[0x18];
    Eq2590C4List* f1C;      // 0x1C
    Eq2590C4List* f20;      // 0x20
};

extern "C" {
u8* ${s1}(void* list, u8* pos);
void ${s2}(Eq2590C4Self* self, int one);
}

// drop every 8-byte entry of the list whose first word is the object
static inline void removeSelf(Eq2590C4List* list, Eq2590C4Self* self) {
    if (list != 0) {
        u8* p = list->items;
        while (p < list->items + list->count * 8) {
            if (*(Eq2590C4Self**)p == self) {
                p = ${s1}((u8*)list + 8, p);
            } else {
                p += 8;
            }
        }
    }
}

extern "C" int ${name}(Eq2590C4Self* self, void* a, void* b, int mode) {
    switch (mode) {
    case 1:
        removeSelf(self->f1C, self);
        removeSelf(self->f20, self);
        self->v3();
        ${s2}(self, 1);
        self->f20 = 0;
        self->f1C = 0;
        break;
    }
    return 0;
}
