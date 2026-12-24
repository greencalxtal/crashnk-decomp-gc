// Engine unit .text 0x8011D09C..0x8011D270 (3 functions): two one-call getters
// that cache the meta word of this object into +0x18 (fn_8011D09C, fn_8011D0E4),
// and fn_8011D12C, which builds a 0x1C-byte named object, reads the default
// word named by the engine context (ctx->_390) and tears the object down again.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" void fn_80058A54();
extern "C" void fn_80058A64();
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);

// Shared body of fn_8011D09C and fn_8011D0E4: run the hook, ask the virtual
// getMeta (slot 0x4C) and store the word at +8 of its result into +0x18.
static void cache_meta_word(igObject* self, void (*hook)()) {
    hook();
    igMetaObject* meta = self->getMeta();
    *(igU32*)((igU8*)self + 0x18) = *(igU32*)((igU8*)meta + 8);
}

extern "C" void fn_8011D09C(igObject* self) {
    cache_meta_word(self, fn_80058A54);
}

extern "C" void fn_8011D0E4(igObject* self) {
    cache_meta_word(self, fn_80058A64);
}

// Drop one reference on a refcounted object (count at +4, low 23 bits = users).
static void release_ref(void* o) {
    if (o != 0) {
        igU32* rc = (igU32*)((igU8*)o + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)o);
    }
}

// Reference-counted string at +8 of the object: header {block, count} sits 8
// bytes before the characters (same as igStringRef's destructor).
static void release_string(igU8* self) {
    igU8* s = *(igU8**)(self + 0x08);
    if (s != 0) {
        igU8* hdr = s - 8;
        igU32 cnt = *(igU32*)(s - 4) - 1;
        *(igU32*)(hdr + 4) = cnt;
        if (cnt == 0)
            fn_8006BD54(*(void**)hdr, hdr);
    }
}

extern "C" igU32 fn_8011D12C() {
    igU8* o = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x1c, 0);
    igU32 result = 0;
    if (o) {
        __ct__8igObjectFv(o);
        /* The inlined constructor chain: each base writes its vtable, only
         * the most derived one (lbl_80219D14) is left in the object. */
        *(void**)o = __vt__13igNamedObject;
        *(igS32*)(o + 0x8) = 0;
        *(void**)o = lbl_80219D14;
        *(igS32*)(o + 0xC) = 0;
        *(igS32*)(o + 0x10) = 0;
        /* shortcut: retail reads the default word even when the allocation
         * failed (a wild load); here a failed allocation yields 0. */
        result = *(igU32*)(o + lbl_802329D0->_390);
        /* teardown: derived vtable, members +0x10 and +0xC, base vtable, the
         * name string at +8, then free the object. */
        *(void**)o = lbl_80219D14;
        release_ref(*(void**)(o + 0x10));
        release_ref(*(void**)(o + 0xC));
        *(void**)o = __vt__13igNamedObject;
        release_string(o);
        __dl__8igObjectFPv(o);
    }
    return result;
}
