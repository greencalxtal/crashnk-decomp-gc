// Engine unit .text 0x801270B0..0x80127310 (4 functions): fn_801270B0 (set
// the owner of the element list and the reference-counted slot at +0x30),
// fn_801271E4 (virtual dispatch with the arguments of fn_8013D820),
// fn_80127264 (virtual forwarder), fn_801272A0 (replace the reference at +0x24).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" void fn_80127380(char* self, igS32 index, igU8 flag);
extern "C" void* fn_8013D0B0(void* p);
extern "C" void fn_8013D820(void* obj, igU32 a, igU32 b, igU32 c);
extern "C" void* fn_8013D940(void* p);
extern "C" void fn_8013D900(void* obj, void* arg);
extern "C" void* fn_8005A8B4(void* self);

typedef igU32 (*VCall3)(void* self, void* a, void* b);
typedef igU64 (*VCall1)(void* self);

/* Retail `lwz r12, slot(r12)` on an object: the vtable pointer is the first
 * word, slot is the byte offset inside the vtable. */
static inline void* vslot(void* obj, igU32 slot) {
    return *(void**)((char*)*(void**)obj + slot);
}
static inline igU32 vcall3(void* obj, igU32 slot, void* a, void* b) {
    return ((VCall3)vslot(obj, slot))(obj, a, b);
}
static inline igU64 vcall1(void* obj, igU32 slot) {
    return ((VCall1)vslot(obj, slot))(obj);
}

/* Drops one reference at p+4 and destroys p when the count reaches zero. */
static inline void releaseRef(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" igU8 fn_801270B0(char* self, void* arg) {
    releaseRef(*(void**)(self + 0x30));
    *(void**)(self + 0x30) = 0;
    *(igU8*)(self + 0x21) = (igU8)vcall3(*(void**)(self + 0x28), 0x54, self, arg);
    if (*(igU8*)(self + 0x21)) {
        char* p24 = *(char**)(self + 0x24);
        char* p2c = *(char**)(self + 0x2C);
        char* p8 = *(char**)(p24 + 0x8);
        if (*(igS32*)(p2c + 0x14) < *(igS32*)(p8 + 0x8))
            fn_80127380(self, *(igS32*)(p8 + 0x8) - 1, 1);

        void* p10 = *(void**)(*(char**)(self + 0x24) + 0x10);
        if (p10) {
            void* x = fn_8013D0B0(p10);
            if (*(igS32*)((char*)x + 0x8) > 0) {
                void* ret = fn_8005A8B4(self);
                releaseRef(*(void**)(self + 0x30));
                *(void**)(self + 0x30) = fn_8013D940(ret);
                fn_8013D900(*(void**)(self + 0x30),
                            *(void**)(*(char**)(self + 0x24) + 0x10));
            }
        }
    }
    return *(igU8*)(self + 0x21);
}

extern "C" void fn_801271E4(char* self, void* arg) {
    if (*(void**)(self + 0x30)) {
        /* The 64-bit result of the virtual call arrives in r3:r4; r4 is not
         * rewritten before fn_8013D820, so the callee gets the low word twice. */
        igU64 r = vcall1(arg, 0x5c);
        fn_8013D820(*(void**)(self + 0x30), (igU32)r, (igU32)(r >> 32), (igU32)r);
    }
    vcall3(*(void**)(self + 0x28), 0x58, self, arg);
}

extern "C" igU32 fn_80127264(char* self, void* arg) {
    return vcall3(*(void**)(self + 0x28), 0x5c, self, arg);
}

extern "C" void fn_801272A0(char* self, void* arg) {
    if (arg)
        *(igU32*)((char*)arg + 0x4) += 1;
    releaseRef(*(void**)(self + 0x24));
    *(void**)(self + 0x24) = arg;
}
