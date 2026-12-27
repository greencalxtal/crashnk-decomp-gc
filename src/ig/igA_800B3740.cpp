// Engine unit .text 0x800B3740..0x800B3928: runs every element of one id-pool
// entry through the transform callback and submits it (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igU16 u16;
typedef igU8 u8;
typedef igF32 f32;

extern "C" {
extern char lbl_8023A278[];
void fn_800B461C(void* self, void* out);
void fn_800E3DC0(void* self);
void fn_800EA2E4(void* obj);
void GXCallDisplayList(s32 a, s32 b, f32 c, f32 d, f32 e);
}

struct Entry {
    u16 count;
    u16 capacity;
    u16 size;
    u8 _06[2];
    u16* ids;
    void** data;
};

// One 0x1C-byte pool element: a display list, two counters and the Ref that
// fn_800B461C reads (it takes the whole element as its second argument).
struct Elem {
    s32 id0;    // +0: display list
    s32 id1;    // +4: its size
    u32 f0;     // +8
    u32 f1;     // +0xC
    s32 f10;    // +0x10
    void* ptr;  // +0x14
    char _18;
    u8 flag;    // +0x19
    char _1A[2];
};

extern "C" s32 fn_800B3740(void* self, s32 id) {
    Entry* pool = *(Entry**)((char*)self + 0x444);
    int ok;
    if (id < pool->count && id >= 0) {
        ok = 1;
        for (u16 i = 0; i < pool->size; i++) {
            if (pool->ids[i] == id) {
                ok = 0;
                break;
            }
        }
    } else {
        ok = 0;
    }
    if (!ok) return 0;

    if (*(u32*)((char*)self + 0x518) != 0) fn_800E3DC0(self);
    void* entry = pool->data[id];
    *(u8*)((char*)self + 0x44D) = 1;
    s32 count = *(s32*)((char*)entry + 8);
    char* data = *(char**)((char*)entry + 0x10);
    for (s32 i = 0; i < count; i++) {
        Elem elem = *(Elem*)(data + i * 0x1C);
        ((void (*)(void*, void*))(*(void***)self)[0xE0 / 4])(self, elem.ptr);
        if (*(s32*)((char*)elem.ptr + 0x30) != 0)
            fn_800EA2E4(*(void**)((char*)self + 0x42C));
        *(u8*)((char*)self + 0x550) = elem.flag;
        fn_800B461C(self, &elem);
        f32 g0 = *(f32*)(lbl_8023A278 + 8);
        f32 g1 = *(f32*)(lbl_8023A278 + 0xC);
        f32 n0 = g0 + (f32)elem.f0;
        *(f32*)(lbl_8023A278 + 8) = n0;
        *(f32*)(lbl_8023A278 + 0xC) = g1 + (f32)elem.f1;
        GXCallDisplayList(elem.id0, elem.id1, g1, n0, g0);
    }
    *(u8*)((char*)self + 0x44D) = 0;
    return 1;
}
