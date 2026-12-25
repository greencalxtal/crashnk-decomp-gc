// ig unit .text 0x8004AE74-0x8004B0A8
// Engine unit: field setup of the igMallocMemoryPool class, its message level
// enum and the pool allocation forwarder.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233420; /* igMallocMemoryPool meta object */
extern void* lbl_80232EC0;
extern void* lbl_802339E0;
extern void* lbl_80233460;
extern char lbl_801F8480[];
extern char lbl_801F8688[];
extern const igU64 lbl_801E6630;
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_800723C4(void* field, igU64 value);
void fn_80072D28(void* field, igS32 value);
void* fn_800575B0(void* p);
void fn_80031D30(void* field, const char* name);
void* fn_80054328(void* a, void* b, void* c, int n);
void fn_8001C8DC();
void* fn_8004AFF0();
void* fn_8004B078(igU32 unused, igU32 size, void* pool);
}

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define FLD(p, off) (*(void**)((char*)(p) + (off)))

extern "C" void fn_8004AE74() {
    void* meta = lbl_80233420;
    char* base = lbl_801F8480;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 0xF);
    fn_800723C4(fn_80056674(meta, n + 5), lbl_801E6630);
    fn_80072D28(fn_80056674(meta, n + 7), 4);
    void* field = fn_80056674(meta, n + 8);
    if (!lbl_80232EC0)
        lbl_80232EC0 = fn_800575B0(lbl_802329D0->_34);
    FLD(field, 0x38) = lbl_80232EC0;
    field = fn_80056674(meta, n + 10);
    if (!lbl_802339E0)
        lbl_802339E0 = fn_800575B0(lbl_802329D0->_34);
    FLD(field, 0x38) = lbl_802339E0;
    field = fn_80056674(meta, n + 11);
    fn_80031D30(field, base + 0x200);
    FLD(field, 0x34) = (void*)fn_8004AFF0;
    fn_80056738(meta, base + 0x14C, base + 0x188, base + 0x1C4, n);
    FLD(lbl_80233420, 0x40) = (void*)fn_8001C8DC;
}

/* The message level enum (kNoMessages..kNotifications). */
extern "C" void* fn_8004AFF0() {
    char* base = lbl_801F8688;
    if (!lbl_80233460)
        lbl_80233460 = fn_80054328(base + 0x60, base + 0x40, base + 0x50, 4);
    return lbl_80233460;
}

extern "C" void* fn_8004B04C(igU32 size, void* pool) {
    return fn_8004B078(1, size, pool);
}

extern "C" void* fn_8004B078(igU32 unused, igU32 size, void* pool) {
    return ((void* (*)(void*, igU32))VFN(pool, 0xB4))(pool, size);
}
