// REL unit .text 0x25E74..0x25F70 (auto/tu_025e74): holder constructor and
// scalar deleting destructor.
//
// fn_1_25E74 stores its argument, asks it through vtable +0x1C for a 0x14
// byte node and, when one comes back, fills it in: back pointer, three
// successive vtable stores (base, then two derived tables), a 0xF halfword,
// a zero word and a zero byte.
// fn_1_25F10 calls vtable +0xC on the node's secondary table and deletes the
// holder through fn_80006E00 for a positive 16-bit argument.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_025e74.s; every call's
// arguments were traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef signed short s16;

struct Vtbl {
    void* slots[8];
};

struct Node {
    void* f0;   // 0x0
    Vtbl* f4;   // 0x4 secondary vtable
    s16 f8;     // 0x8
    u8 pad[2];  // 0xA
    int fc;     // 0xC
    u8 f10;     // 0x10
};

struct Holder {
    void* f0; // 0x0
    Node* f4; // 0x4
};

extern "C" {
extern char lbl_1_data_1D54[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_3300[];
void fn_80006E00(void*);

void* fn_1_25E74(Holder* self, void* arg);
void* fn_1_25F10(Holder* self, s16 arg);
}

// Dummy virtuals put allocate() at retail slot 0x1C (8 + 4 * 5).
struct NodeSrcVt {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void* allocate(int size);
};

void* fn_1_25E74(Holder* self, void* arg) {
    self->f0 = arg;
    void* p = self->f0;
    Node* n = (Node*)((NodeSrcVt*)p)->allocate(0x14);
    if (n != 0) {
        n->f0 = p;
        n->f4 = (Vtbl*)lbl_1_data_1D70;
        n->f8 = 0xF;
        n->f4 = (Vtbl*)lbl_1_data_1D54;
        n->f4 = (Vtbl*)lbl_1_data_3300;
        n->fc = 0;
        n->f10 = 0;
    }
    self->f4 = n;
    return self;
}

void* fn_1_25F10(Holder* self, s16 arg) {
    if (self != 0) {
        Node* n = self->f4;
        ((void (*)(void*))((Vtbl*)n->f4)->slots[3])(n);
        if (arg > 0)
            fn_80006E00(self);
    }
    return self;
}
