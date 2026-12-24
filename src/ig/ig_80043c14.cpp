// ig unit .text 0x80043C14-0x800440A8
// Engine unit (6 functions): update steps of the reader/stream objects around
// igIGBFile. Fields by offset (the classes are not named). Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_8002B98C(void* obj);
void fn_80043718(igResult* out, void* obj);
void fn_80065DAC(void* self, void* name);
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_8002ACB4(void* owner, igS32 value);
extern void* lbl_80233274;
}

extern "C" void fn_80043C14(igResult* out, void* obj) {
    if (!FLD(igU8, obj, 0x34))
        fn_8002B98C(obj);
    *out = lbl_802339D8;
}

extern "C" void fn_80043C5C(igResult* out, void* obj) {
    if (!FLD(igU8, obj, 0xFF)) {
        igResult res;
        fn_80043718(&res, obj);
        if (FLD(void*, obj, 0x20))
            fn_80065DAC(FLD(void*, obj, 0x20), FLD(void*, obj, 0x14));
        FLD(igU8, obj, 0xFF) = 1;
        *out = res;
    } else {
        *out = lbl_802339D8;
    }
}

extern "C" void fn_80043CD8(igResult* out, void* obj) {
    igU32 status = lbl_802339D8.value;
    for (igS32 i = 0; i < FLD(igS32, FLD(void*, obj, 0x18), 8); i++) {
        void* elem = FLD(void**, FLD(void*, obj, 0x18), 0x10)[i];
        if (!(elem && fn_8005A5AC(elem, lbl_80233274)))
            elem = 0;
        igObject* ref = (igObject*)elem;
        if (ref)
            ref->addRef();
        if (ref) {
            igResult res;
            ((void (*)(igResult*, void*))VFN(ref, 0x70))(&res, ref);
            if (res.value == lbl_802339DC.value)
                status = lbl_802339DC.value;
        }
        if (ref)
            ref->release();
    }
    igResult res;
    ((void (*)(igResult*, void*))VFN(obj, 0x6C))(&res, obj);
    if (res.value == lbl_802339DC.value)
        status = lbl_802339DC.value;
    out->value = status;
}

/* Allocates through slot 0xB8 of the pool at +0x100 (size, u16 alignment). */
static inline void* poolAlloc(void* obj) {
    void* pool = FLD(void*, obj, 0x100);
    return ((void* (*)(void*, igS32, igU16))VFN(pool, 0xB8))(
        pool, FLD(igS32, obj, 0xEC), (igU16)FLD(igU32, FLD(void*, obj, 0x5C), 0x24));
}

static inline void poolFree(void* obj, void* block) {
    void* pool = FLD(void*, obj, 0x100);
    ((void (*)(void*, void*))VFN(pool, 0xE4))(pool, block);
}

extern "C" igS32 fn_80043E20(void* obj) {
    FLD(igS32, obj, 0xEC) = FLD(igS32, obj, 0x90);
    if (FLD(igS32, obj, 0xEC) < 0)
        FLD(igS32, obj, 0xEC) = FLD(igS32, FLD(void*, obj, 0x5C), 0x20);
    if (FLD(igS32, obj, 0xEC) > FLD(igS32, obj, 0x88))
        FLD(igS32, obj, 0xEC) = FLD(igS32, obj, 0x88);
    FLD(void*, obj, 0xF0) = poolAlloc(obj);
    FLD(igS32, obj, 0xE8) = 0;
    FLD(igS32, obj, 0xF4) = 0;
    FLD(igS32, obj, 0xF8) = FLD(igS32, obj, 0xEC);
    for (igS32 i = 0; i < FLD(igS32, obj, 8); i++) {
        void* item = FLD(void**, obj, 0x10)[i];
        ((void (*)(void*, void*))VFN(item, 0x88))(item, obj);
    }
    poolFree(obj, FLD(void*, obj, 0xF0));
    FLD(void*, obj, 0xF0) = 0;
    return 1;
}

/* Makes the buffer at +0xF0 hold at least `need` bytes. */
extern "C" void fn_80043F1C(igResult* out, void* obj, igS32 need) {
    if (FLD(igS32, obj, 0xEC) >= need) {
        *out = lbl_802339D8;
        return;
    }
    if (FLD(void*, obj, 0xF0))
        poolFree(obj, FLD(void*, obj, 0xF0));
    FLD(igS32, obj, 0xEC) = FLD(igS32, obj, 0x90);
    if (FLD(igS32, obj, 0xEC) < 0)
        FLD(igS32, obj, 0xEC) = FLD(igS32, FLD(void*, obj, 0x5C), 0x1C);
    if (FLD(igS32, obj, 0xEC) < need)
        FLD(igS32, obj, 0xEC) = need;
    FLD(igS32, obj, 0xEC) = (FLD(igS32, obj, 0xEC) + 3) & ~3;
    FLD(void*, obj, 0xF0) = poolAlloc(obj);
    if (!FLD(void*, obj, 0xF0))
        *out = lbl_802339DC;
    else
        *out = lbl_802339D8;
}

extern "C" void fn_80044020(igResult* out, void* obj) {
    FLD(igS32, obj, 0xE8) = 0;
    FLD(igS32, obj, 0xF4) = 0;
    FLD(igS32, obj, 0xF8) = 0;
    igS32 n = FLD(igS32, obj, 8);
    for (igS32 i = 0; i < n; i++) {
        void* item = fn_8002ACB4(obj, i);
        ((void (*)(void*, void*))VFN(item, 0x70))(item, obj);
    }
    *out = lbl_802339D8;
}
