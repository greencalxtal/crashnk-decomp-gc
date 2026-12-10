// Engine unit .text 0x800989DC..0x80098B94: two methods of one object. The
// first registers three meta fields (a field setup at 0x6C, a callback at 0x34
// and a value callback at 0x30) and a three-table group; the second is a
// three-state machine that calls virtual slots 0x88/0x54 and fn_800972CC.
// (2 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802396D8;
extern char lbl_80203650[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80031D30(void*, void*);
void fn_800C80F4();
void fn_8009869C();
void fn_800972CC(void*, void*);
}

// Registered meta field: the two words this unit writes.
struct MetaField {
    igU8 _00[0x30];
    void* f30; // 0x30
    igU8 _34[0x04];
    void* f34; // 0x34
};

extern "C" void fn_800989DC() {
    void* meta = lbl_802396D8;
    char* table = lbl_80203650;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x1C, 3);
    MetaField* f = (MetaField*)fn_80056674(meta, index);
    fn_80031D30(f, table + 0x6C);
    f->f34 = (void*)fn_800C80F4;
    MetaField* g = (MetaField*)fn_80056674(meta, index + 2);
    g->f30 = (void*)fn_8009869C;
    fn_80056738(meta, table + 0x48, table + 0x54, table + 0x60, index);
}

struct Self {
    void** vtable; // 0x00
    igU8 _04[0x20];
    igS32 f24;     // 0x24
    igU8 _28[0x20];
    void* f48;     // 0x48
    igU8 _4C[0x14];
    igS32 f60;     // 0x60
};

extern "C" void fn_80098A90(Self* self, void* arg) {
    igS32 state = self->f24;
    if (state < 0) {
        switch (self->f60) {
        case 0:
            if ((*(igS32 (**)(void*, int))(*(char**)arg + 0x88))(arg, 0x15) != 0 && self->f48 != 0)
                self->f60 = 1;
            else
                self->f60 = 2;
            (*(void (**)(Self*, void*))(*(char**)self + 0x54))(self, arg);
            break;
        case 1:
            if (state < 0) {
                self->f60 = 2;
                (*(void (**)(Self*, void*))(*(char**)self + 0x54))(self, arg);
            }
            break;
        case 2:
            fn_800972CC(self, arg);
            break;
        }
    }
    if (self->f24 >= 0)
        fn_800972CC(self, arg);
}
