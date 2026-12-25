// ig unit .text 0x800EB340..0x800EB620: fn_800EB340 (allocate a 0x100 named
// object with three sub-blocks, then tear it down through fn_800EB40C) and
// fn_800EB40C (the igNamedObject teardown with optional delete).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* object);
void fn_8006BD54(void* block, void* header);
void fn_800A66FC(void* p);
extern char __vt__13igNamedObject[];
extern char lbl_80213480[];
extern char lbl_80218990[];
extern char lbl_80219D14[];
extern void* lbl_802329D0;
igU32 fn_800EB40C(void* self, igS32 flag);
}

// Drop one reference on a refcounted object (count at +4, low 23 bits = users).
static void release_ref(void* o) {
    if (o != 0) {
        igU32* rc = (igU32*)((igU8*)o + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

// Array at +8 with a header {block, count} 8 bytes before its data.
static void release_array(igU8* self) {
    igU8* a = *(igU8**)(self + 0x08);
    if (a != 0) {
        igU8* hdr = a - 8;
        igU32 cnt = *(igU32*)(a - 4) - 1;
        *(igU32*)(hdr + 4) = cnt;
        if (cnt == 0) {
            fn_8006BD54(*(void**)hdr, hdr);
        }
    }
}

extern "C" igU32 fn_800EB40C(void* self, igS32 flag) {
    igU8* p = (igU8*)self;
    if (p == 0) {
        return 0;
    }
    *(void**)p = (void*)lbl_80213480;
    release_ref(*(void**)(p + 0x34));
    release_ref(*(void**)(p + 0x30));
    release_ref(*(void**)(p + 0x2C));
    release_ref(*(void**)(p + 0x20));
    *(void**)p = (void*)lbl_80218990;
    release_ref(*(void**)(p + 0x1C));
    *(void**)p = (void*)lbl_80219D14;
    release_ref(*(void**)(p + 0x10));
    release_ref(*(void**)(p + 0x0C));
    *(void**)p = (void*)__vt__13igNamedObject;
    release_array(p);
    if ((igS16)flag > 0) {
        __dl__8igObjectFPv(p);
    }
    return (igU32)p;
}

extern "C" igU32 fn_800EB340(void) {
    igU8* p = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x100, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        *(void**)p = (void*)__vt__13igNamedObject;
        *(void**)p = (void*)lbl_80219D14;
        *(void**)p = (void*)lbl_80218990;
        *(igU32*)(p + 0x08) = 0;
        *(igU32*)(p + 0x0C) = 0;
        *(igU32*)(p + 0x10) = 0;
        *(igU32*)(p + 0x1C) = 0;
        *(igU32*)(p + 0x20) = 0;
        *(igU32*)(p + 0x2C) = 0;
        *(igU32*)(p + 0x30) = 0;
        *(igU32*)(p + 0x34) = 0;
        *(void**)p = (void*)lbl_80213480;
        fn_800A66FC(p + 0x38);
        fn_800A66FC(p + 0x7C);
        fn_800A66FC(p + 0xBC);
    }
    // The type-table offset is read unconditionally; the field load only for a
    // valid object (retail loads it from the NULL-based address otherwise).
    igU32 off = *(igU32*)((igU8*)lbl_802329D0 + 0x390);
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    igU32 result = *(igU32*)(p + off);
    fn_800EB40C(p, 1);
    return result;
}
