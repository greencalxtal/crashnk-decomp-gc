// ig unit .text 0x8012682C..0x80126958: fn_8012682C, the igNamedObject
// allocate/construct/teardown routine (same shape as fn_800EAB48, 0x18-byte
// object). Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* object);
void fn_8006BD54(void* block, void* header);
extern char __vt__13igNamedObject[];
extern char lbl_801F7788[];
extern char lbl_8021B4A4[];
extern void* lbl_802329D0;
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

extern "C" igU32 fn_8012682C(void) {
    igU8* p = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    igU32 result = 0;
    if (p != 0) {
        __ct__8igObjectFv(p);
        // Retail stores several vtable words in a row; the last one wins, but
        // the intermediate stores are kept so the code matches the asm.
        *(void**)p = (void*)__vt__13igNamedObject;
        *(igU32*)(p + 0x08) = 0;
        *(void**)p = (void*)lbl_801F7788;
        *(void**)p = (void*)lbl_8021B4A4;
        *(igU32*)(p + 0x14) = 0;

        // Type-table offset read from a global; retail reads it before the
        // NULL test, C only when p is valid (see EQUIVALENT.md).
        igU32 off = *(igU32*)((igU8*)lbl_802329D0 + 0x390);
        result = *(igU32*)(p + off);

        *(void**)p = (void*)lbl_8021B4A4;
        release_ref(*(void**)(p + 0x14));
        *(void**)p = (void*)lbl_801F7788;
        *(void**)p = (void*)__vt__13igNamedObject;

        // Array at +8 with a header {block, count} 8 bytes before its data.
        igU8* a = *(igU8**)(p + 0x08);
        if (a != 0) {
            igU8* hdr = a - 8;
            igU32 cnt = *(igU32*)(a - 4) - 1;
            *(igU32*)(hdr + 4) = cnt;
            if (cnt == 0) {
                fn_8006BD54(*(void**)hdr, hdr);
            }
        }
        __dl__8igObjectFPv(p);
    }
    return result;
}
