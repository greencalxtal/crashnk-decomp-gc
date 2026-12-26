// Engine unit .text 0x80029B74..0x80029D5C (fn_80029B74): fills two named
// entries of the owner's list. Each entry is a fresh object from fn_80060A2C
// with its name (interned in the string pool) stored through fn_80054CEC and
// its kind word at +0x8 (0 for the first, 4 for the second), then inserted into
// the owner's list through fn_8005B9F8. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
void* fn_8004E1C0(void);
void* fn_80060A2C(void* pool);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
void* fn_800468DC(void* pool, const char* text);
void fn_80054CEC(void* obj, void** name);
void fn_80054E54(void* obj);
void fn_8005B9F8(void* list, void* value);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern igU32 lbl_802333A8;
extern char lbl_801F2C70[];
extern char lbl_801F2C78[];
}

// Refcount at +4, freed through fn_800590E4 when its low 23 bits reach 0.
static void releaseObj(void* p) {
    FLD(igU32, p, 4) -= 1;
    if (!(FLD(igU32, p, 4) & 0x7FFFFF))
        fn_800590E4(p);
}

// String buffer: the block pointer at p-8, the count at p-4; freed through fn_8006BD54 at 0.
static void releaseBuf(void* p) {
    void* hdr = (igU8*)p - 8;
    FLD(igU32, hdr, 4) -= 1;
    if (FLD(igU32, hdr, 4) == 0)
        fn_8006BD54(FLD(void*, hdr, 0), hdr);
}

// The string pool is created on first use (0x10-byte block, then its handle).
static void* stringPool(void) {
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = v;
    }
    return (void*)lbl_802333A8;
}

// Adds one named entry: the object takes the name, the kind word and joins the list.
static void addEntry(void* list, void* pool, const char* name, igU32 kind) {
    void* obj = fn_80060A2C(pool);
    void* tmp = fn_800468DC(stringPool(), name);
    fn_80054CEC(obj, &tmp);
    if (tmp)
        releaseBuf(tmp);
    FLD(igU32, obj, 8) = kind;
    fn_80054E54(obj);
    fn_8005B9F8(list, obj);
    releaseObj(obj);
}

extern "C" void fn_80029B74(void* self) {
    addEntry(self, fn_8004E1C0(), lbl_801F2C70, 0);
    addEntry(self, fn_8004E1C0(), lbl_801F2C78, 4);
}
