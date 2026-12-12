// Engine unit .text 0x800B0918..0x800B0B5C: copies a reference-counted
// container (fn_800B0918) and two hash-table lookups (fn_800B0AD4,
// fn_800B0B18). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_object.h"

typedef igS32 s32;
typedef igU32 u32;

extern "C" {
extern void* lbl_80239D50;
extern void* lbl_80239D14;
extern void* lbl_80239D18;

s32 fn_80056984(igContainer* c);
igObject* fn_800569A8(igContainer* c, s32 i);
void fn_80055FB0(igObject** out, igObject* obj, void* arg);
void fn_8005BAB8(igContainer* c, s32 count);
void* fn_800B127C(void* arg);
}

// Assigns a reference-counted object into element i of a container, with the
// retail addRef-before-release order (so an element assigned to itself
// survives). `dst` is a container whose data pointer sits at +0x10.
static void assignElement(igContainer* dst, s32 i, igObject* obj) {
    igObject* copy = obj;
    if (copy) copy->addRef();
    if (obj) obj->release();
    if (copy) copy->addRef();
    igObject** data = *(igObject***)((char*)dst + 0x10);
    igObject* old = data[i];
    if (old) old->release();
    if (dst->_08 != 0 && i >= 0 && i < dst->_08)
        (*(igObject***)((char*)dst + 0x10))[i] = copy;
    if (copy) copy->release();
}

extern "C" void fn_800B0918(igObject** out, void* arg) {
    igContainer* src = (igContainer*)lbl_80239D50;
    s32 count = fn_80056984(src);
    igContainer* dst = (igContainer*)fn_800B127C(arg);
    fn_8005BAB8(dst, count);
    for (s32 i = 0; i < count; i++) {
        igObject* tmp = 0;
        fn_80055FB0(&tmp, fn_800569A8(src, i), arg);
        assignElement(dst, i, tmp);
    }
    *out = (igObject*)dst;
    if (*out) (*out)->addRef();
    if (dst) dst->release();
}

// Index into a hash table: (b*(b+2)-a) when a < b, else b + a*a.
static s32 hashIndex(void* a, void* b) {
    u32 ka = *(u32*)((char*)a + 8);
    u32 kb = *(u32*)((char*)b + 8);
    if (ka < kb)
        return (s32)(kb * (kb + 2) - ka);
    return (s32)(kb + ka * ka);
}

extern "C" s32 fn_800B0AD4(void* a, void* b) {
    void* table = lbl_80239D14;
    void** data = *(void***)((char*)table + 0x10);
    return (s32)data[hashIndex(a, b)];
}

extern "C" s32 fn_800B0B18(void* a, void* b) {
    void* table = lbl_80239D18;
    void** data = *(void***)((char*)table + 0x10);
    return (s32)data[hashIndex(a, b)];
}
