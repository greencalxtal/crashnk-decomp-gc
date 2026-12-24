// Engine unit .text 0x800C623C..0x800C64FC (fn_800C623C, 1 function).
// Creates three named engine objects from the pool, sets each name from the
// string table at lbl_8020CF28 (+0x24, +0x2C, +0x34), links each into the list
// argument and drops its own reference. The first object also gets fn_800C651C
// at +0x34. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" void* fn_80031EB0(void* pool);
extern "C" void* fn_80045AE0(void* pool);
extern "C" igU32 fn_800C651C();
extern "C" char lbl_8020CF28[];
extern "C" igU32 fn_80046988(igS32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" void fn_80054CEC(void* obj, void** name);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void* lbl_802333A8;

/* Shared string heap, created on first use (lbl_802333A8). */
static void* nameHeap623C() {
    if (lbl_802333A8 == 0) {
        igU32 m = fn_80046988(0x10);
        lbl_802333A8 = m ? fn_8004679C((void*)m) : 0;
    }
    return lbl_802333A8;
}

/* Name slot of the object: the temporary igStringRef is released after the copy. */
static void setName623C(void* obj, const char* text) {
    igStringRef tmp;
    tmp._p = (char*)fn_800468DC(nameHeap623C(), text);
    fn_80054CEC(obj, (void**)&tmp._p);
}

/* Refcount at +4, freed through fn_800590E4 at zero. */
static void release623C(void* p) {
    if (p) {
        igU32* rc = (igU32*)((igU8*)p + 4);
        *rc -= 1;
        if (!(*rc & 0x7FFFFF))
            fn_800590E4((igObject*)p);
    }
}

extern "C" void fn_800C623C(void* list) {
    igU8* base = (igU8*)lbl_8020CF28;
    void* obj = fn_80031EB0(fn_8004E1C0());
    setName623C(obj, (const char*)(base + 0x24));
    *(igU32*)((igU8*)obj + 0x8) = 0;
    *(void**)((igU8*)obj + 0x34) = (void*)fn_800C651C;
    fn_80054E54(obj);
    fn_8005B9F8(list, obj);
    release623C(obj);

    obj = fn_80045AE0(fn_8004E1C0());
    setName623C(obj, (const char*)(base + 0x2C));
    *(igU32*)((igU8*)obj + 0x8) = 4;
    fn_80054E54(obj);
    fn_8005B9F8(list, obj);
    release623C(obj);

    obj = fn_80045AE0(fn_8004E1C0());
    setName623C(obj, (const char*)(base + 0x34));
    *(igU32*)((igU8*)obj + 0x8) = 8;
    fn_80054E54(obj);
    fn_8005B9F8(list, obj);
    release623C(obj);
}
