// REL unit .text 0x1B228C..0x1B2418: constructor of one instantiation of the
// reference-counted pointer array of rel/ui_1b21d0.cpp (44 more copies in
// tu_1b1a94). Matched: the loop takes the item slot by reference, which keeps
// the array base in one register like retail. Names are placeholders: only
// offsets and callees are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

typedef TwinRefObj RefObj;
typedef TwinRefArray RefArray;

struct Meta {
    u8 pad[0x24];
    u32 flags;      // 0x24, bit 2 = initialised
};

struct Factory {
    u8 pad[0x58];
    void* member;   // 0x58
};

extern "C" void* lbl_1_data_251DC[];
extern "C" Meta* lbl_1_bss_4AA60;
extern "C" Factory* lbl_1_bss_730;
extern "C" void fn_800590E4(RefObj* o);
extern "C" void fn_1_19ACCC();
extern "C" void* fn_1_1B8D58(u32 size);
extern "C" void* memset(void* p, int c, u32 n);
extern "C" RefObj* fn_1_19A8B4(void* member);

// RefObj pointer with the retail increment/decrement idiom
struct RefPtr {
    RefObj* ptr;
    RefPtr(RefObj* p) {
        ptr = p;
        if (ptr != 0) {
            ptr->refs++;
        }
    }
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
    RefObj* create(void* member) {
        release();
        RefObj* o = fn_1_19A8B4(member);
        ptr = o;
        if (o != 0) {
            o->refs++;
        }
        return o;
    }
};

extern "C" RefArray* fn_1_1B228C(RefArray* self, s32 n) {
    self->vtable = lbl_1_data_251DC;
    self->count = n;
    self->f4 = 0;
    self->f8 = 0;
    if (lbl_1_bss_4AA60 == 0 || (lbl_1_bss_4AA60->flags & 4) == 0) {
        fn_1_19ACCC();
    }
    if (n > 0) {
        n *= 4;
        self->items = (RefObj**)fn_1_1B8D58(n);
        memset(self->items, 0, n);
        RefPtr tmp0(0);
        RefPtr& tmp = *&tmp0;
        for (int i = 0; i < self->count; i++) {
            void* m = lbl_1_bss_730->member;
            tmp.release();
            RefObj* o = fn_1_19A8B4(m);
            RefObj*& slot = self->items[i];
            tmp.ptr = o;
            if (o != 0) {
                o->refs++;
            }
            RefObj* old = slot;
            if (old != 0) {
                old->refs--;
                if ((old->refs & 0x7FFFFF) == 0) {
                    fn_800590E4(old);
                }
            }
            slot = o;
        }
        tmp.release();
    } else {
        self->items = 0;
    }
    return self;
}
