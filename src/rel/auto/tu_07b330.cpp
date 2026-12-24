// main_rel unit .text 0x7B330-0x7B8EC
// fn_1_7B330: tail call to fn_1_7AFC4 with self - 4.
// fn_1_7B338: builds a 0x50-byte object: five vtable-allocated sub-objects,
// three 10-node rings (make_ring) and the constructors of the remaining
// slots (fn_1_75D08 .. fn_1_7AE54), each allocated from the factory.
#include "dolphin/types.h"

typedef void* (*VFnAlloc)(void* self, s32 size);
typedef void* (*Ctor)(void* mem, void* factory);

extern "C" void fn_1_AE7C0(void* p);
extern "C" char lbl_1_data_E980[];

extern "C" void fn_1_7AFC4(void* self);
extern "C" void* fn_1_752A4(void* mem, void* factory);
extern "C" void* fn_1_75D08(void* mem, void* factory);
extern "C" void* fn_1_76B60(void* mem, void* factory);
extern "C" void* fn_1_77200(void* mem, void* factory);
extern "C" void* fn_1_77924(void* mem, void* factory);
extern "C" void* fn_1_77CB4(void* mem, void* factory);
extern "C" void* fn_1_78824(void* mem, void* factory);
extern "C" void* fn_1_78D08(void* mem, void* factory);
extern "C" void* fn_1_79604(void* mem, void* factory);
extern "C" void* fn_1_7A2CC(void* mem, void* factory);
extern "C" void* fn_1_7A814(void* mem, void* factory);
extern "C" void* fn_1_7AE54(void* mem, void* factory);

// Virtual allocation: obj->vtable[off](obj, size).
static void* vcall_alloc(void* obj, s32 off, s32 size) {
    void** vt = *(void***)obj;
    return ((VFnAlloc)vt[off / 4])(obj, size);
}

// mem = factory->alloc(size); returns ctor(mem, factory), or 0 when alloc fails.
static void* make(void* factory, s32 size, Ctor ctor) {
    void* mem = vcall_alloc(factory, 0x1c, size);
    if (mem == 0) {
        return 0;
    }
    return ctor(mem, factory);
}

// Ring of 10 nodes (12 bytes each: next, prev, data) with node 0 as the head.
// Node 9 links back to node 1. Offsets 0x10 and 0x0c are the cached links.
static void* make_ring(void* factory) {
    char* obj = (char*)vcall_alloc(factory, 0x1c, 0x1c);
    if (obj == 0) {
        return 0;
    }
    *(void**)obj = factory;
    *(s32*)(obj + 0x18) = 8;
    *(s32*)(obj + 0x14) = 0;
    char* base = (char*)vcall_alloc(*(void**)obj, 0x1c, (8 + 2) * 12);
    *(char**)(obj + 4) = base;
    *(char**)(obj + 0x10) = base;
    *(char**)base = base;
    *(char**)(base + 4) = base;
    *(char**)(obj + 8) = base;
    for (s32 i = 1; i < 8 + 2; i++) {
        char* n = base + i * 12;
        *(char**)n = n + 12;
        *(char**)(n + 4) = n - 12;
    }
    *(char**)(base + 8 * 12 + 12) = base + 12;
    *(char**)(base + 0x10) = base + 8 * 12 + 12;
    *(char**)(obj + 0xc) = base + 12;
    return obj;
}

extern "C" void fn_1_7B330(void* self) {
    fn_1_7AFC4((char*)self - 4);
}

extern "C" void* fn_1_7B338(void* self_, void* factory) {
    char* self = (char*)self_;
    *(void**)self = factory;
    fn_1_AE7C0(self + 4);
    *(char**)(self + 0xc) = lbl_1_data_E980;
    *(char**)(self + 4) = lbl_1_data_E980 + 8;
    *(s32*)(self + 0x1c) = 0;
    *(u8*)(self + 0x24) = 0;
    *(u8*)(self + 0x25) = 0;
    *(u8*)(self + 0x54) = 0;
    *(u8*)(self + 0x55) = 1;
    *(void**)(self + 0x20) = make(factory, 0x1c, fn_1_752A4);
    *(void**)(self + 0x10) = make_ring(factory);
    *(void**)(self + 0x14) = make_ring(factory);
    *(void**)(self + 0x18) = make_ring(factory);
    *(void**)(self + 0x28) = make(factory, 0x1dcc, fn_1_75D08);
    *(void**)(self + 0x2c) = make(factory, 0xa14, fn_1_76B60);
    *(void**)(self + 0x30) = make(factory, 0x38, fn_1_77200);
    *(void**)(self + 0x34) = make(factory, 0x40, fn_1_77924);
    *(void**)(self + 0x38) = make(factory, 0x4c, fn_1_77CB4);
    *(void**)(self + 0x3c) = make(factory, 0x2c, fn_1_78824);
    *(void**)(self + 0x40) = make(factory, 0x24c, fn_1_78D08);
    *(void**)(self + 0x44) = make(factory, 0x7c, fn_1_79604);
    *(void**)(self + 0x48) = make(factory, 0xe8, fn_1_7A2CC);
    *(void**)(self + 0x4c) = make(factory, 0xb8, fn_1_7A814);
    *(void**)(self + 0x50) = make(factory, 0x34, fn_1_7AE54);
    return self_;
}
