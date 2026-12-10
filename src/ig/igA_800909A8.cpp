// Engine unit .text 0x800909A8..0x80090AAC: an id-driven update of an object
// list and its one-shot helper (2 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
igU8 fn_80090780(void* self, igS32 arg);
int fn_800B3740(igS32, igS32);
}

// A container of object pointers (count at +8, array at +10).
struct EngineList {
    igU8 _00[0x08];
    igS32 count;   // 0x08
    igU8 _0C[0x04];
    void** items;  // 0x10
};

// Receiver shared with igA_800906F4: an igObject (vtable at 0) with a list at
// +14 and state words at +10/+18/+1C.
struct EngineUpdater {
    void** vtable;      // 0x00
    igU8 _04[0x0C];
    igS32 id10;         // 0x10
    EngineList* list14; // 0x14
    igS32 state18;      // 0x18
    igU8 flag1C;        // 0x1C
};

extern "C" void fn_800909A8(EngineUpdater* self, igS32 arg) {
    igU8 ret = 0;
    if (self->state18 != 0) {
        if (self->id10 == -1)
            ret = fn_80090780(self, arg);
        if (self->id10 >= 0 && self->flag1C != 0)
            ret = (igU8)fn_800B3740(arg, self->id10);
    }
    if (ret == 0 && self->flag1C != 0) {
        EngineList* list = self->list14;
        void** item = list->items;
        void** end = item + list->count;
        while (item < end) {
            ((void (*)(void*, igS32))(*(void***)*item)[0x54 / 4])(*item, arg);
            item++;
        }
    }
}

extern "C" void fn_80090A74(EngineUpdater* self, igS32 arg) {
    if (self->state18 != 0 && self->id10 == -1)
        fn_80090780(self, arg);
}
