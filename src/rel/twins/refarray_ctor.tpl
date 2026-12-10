//@ reference: fn_1_1B228C
// constructor of a reference-counted pointer array: vtable, count, a lazily
// initialised singleton, then one created object per slot (44 copies in
// tu_1b1a94). The loop takes the slot by reference: the array base then stays
// in one register, as retail keeps it.
#include "rel/twins.h"
extern "C" void* ${s1}[];
extern "C" TwinSingleton* ${s2};
extern "C" void ${s3}();
extern "C" void* ${s4}(u32 size);
extern "C" void* ${s5}(void* p, int c, u32 n);
extern "C" void* ${s6};
extern "C" void ${s7}(TwinRefObj* o);
extern "C" TwinRefObj* ${s8}(void* member);
extern "C" TwinRefArray* ${name}(TwinRefArray* self, s32 n) {
    struct Factory {
        u8 pad[0x58];
        void* member;   // 0x58
    };
    struct RefPtr {
        TwinRefObj* ptr;
        RefPtr(TwinRefObj* p) {
            ptr = p;
            if (ptr != 0) {
                ptr->refs++;
            }
        }
        void release() {
            TwinRefObj* o = ptr;
            if (o != 0) {
                o->refs--;
                if ((o->refs & 0x7FFFFF) == 0) {
                    ${s7}(o);
                }
            }
        }
    };
    self->vtable = ${s1};
    self->count = n;
    self->f4 = 0;
    self->f8 = 0;
    if (${s2} == 0 || (${s2}->state & 4) == 0) {
        ${s3}();
    }
    if (n > 0) {
        n *= 4;
        self->items = (TwinRefObj**)${s4}(n);
        ${s5}(self->items, 0, n);
        RefPtr tmp0(0);
        RefPtr& tmp = *&tmp0;
        for (int i = 0; i < self->count; i++) {
            void* m = ((Factory*)${s6})->member;
            tmp.release();
            TwinRefObj* o = ${s8}(m);
            TwinRefObj*& slot = self->items[i];
            tmp.ptr = o;
            if (o != 0) {
                o->refs++;
            }
            TwinRefObj* old = slot;
            if (old != 0) {
                old->refs--;
                if ((old->refs & 0x7FFFFF) == 0) {
                    ${s7}(old);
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
