// ig unit .text 0x800404E8-0x80040E64: the stream file writer (same object as
// src/ig/ig_8003f344.cpp and ig_80040e64.cpp). Stream at +0x5C, pool at +0x100,
// byte swapper at +0xB8, +0x94 set when the file has the other byte order.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_80045CE0();
void fn_8003F5B4(void* obj);
void fn_8003F72C(igResult* out, void* obj, void* source);
igResult fn_8003F844(void* obj);
igResult fn_8003F950(void* self);
igResult fn_8003F9D8(void* self);
igResult fn_8003FA64(void* obj);
igResult fn_8003FEF8(void* obj);
igResult fn_80040114(void* obj);
igResult fn_8004033C(void* obj);
igS32 fn_8002B370(void* dir, void* obj, const char* name, igS32 unused);
igS32 fn_800595EC(void* self);
igS32 fn_800596C4(void* self, void* cursor, void* b, void* c, igU8 d);
void fn_8005C150(void* array, void* field);
void* memset(void* dst, int value, unsigned long size);
extern void* lbl_80232B98;
extern void* lbl_80233304;
extern void* lbl_80233394;
}

/* Byte-swaps `count` elements in place (vtable slot 0xC4). */
static inline void swapData(void* swapper, void* data, igS32 count) {
    ((void (*)(void*, void*, igS32))VF(swapper, 0xC4))(swapper, data, count);
}
/* Allocation from the pool (vtable slot 0xB8). */
static inline void* poolAlloc(void* pool, igU32 size, igU32 align) {
    return ((void* (*)(void*, igU32, igU32))VF(pool, 0xB8))(pool, size, align);
}
/* Returns memory to the pool (vtable slot 0xE4). */
static inline void poolFree(void* pool, void* data) {
    ((void (*)(void*, void*))VF(pool, 0xE4))(pool, data);
}
/* Stream write (vtable slot 0x68), returns the amount written. */
static inline igS32 streamWrite(void* stream, void* data, igS32 size, igS32 count) {
    return ((igS32 (*)(void*, void*, igS32, igS32))VF(stream, 0x68))(stream, data, size, count);
}

/* Sizes the object block at +0x9C and serialises every item into it. */
extern "C" igResult fn_800404E8(void* obj) {
    FLD(igS32, obj, 0x68) = 0;
    igS32 i;
    for (i = 0; i < FLD(igS32, obj, 0x64); i++)
        FLD(igS32, obj, 0x68) += fn_800595EC(FLD(void**, obj, 0x10)[i]);
    FLD(void*, obj, 0x9C) = poolAlloc(FLD(void*, obj, 0x100), FLD(igS32, obj, 0x68), 0x10);
    igU8* cursor = FLD(igU8*, obj, 0x9C);
    for (i = 0; i < FLD(igS32, obj, 0x64); i++)
        cursor += fn_800596C4(FLD(void**, obj, 0x10)[i], cursor, 0, FLD(void*, obj, 0xAC),
                              FLD(igU8, obj, 0x94));
    return lbl_802339D8;
}

extern "C" igResult fn_800405C8(void* obj) {
    FLD(void*, obj, 0xA0) = poolAlloc(FLD(void*, obj, 0x100), FLD(igS32, obj, 0x80), 0x10);
    FLD(void*, obj, 0xE4) = FLD(void*, obj, 0xA0);
    for (igS32 i = 0; i < FLD(igS32, obj, 0x64); i++) {
        void* item = FLD(void**, obj, 0x10)[i];
        ((void (*)(void*, void*))VF(item, 0x84))(item, obj);
    }
    return lbl_802339D8;
}

/* Builds and writes the 0x30-byte file header. */
extern "C" igResult fn_8004066C(void* obj) {
    igS32* header = (igS32*)poolAlloc(FLD(void*, obj, 0x100), 0x30, 0x10);
    memset(header, 0, 0x30);
    header[0] = FLD(igS32, obj, 0x68);
    header[1] = FLD(igS32, obj, 0x64);
    header[2] = FLD(igS32, obj, 0x70);
    header[3] = FLD(igS32, obj, 0x6C);
    header[4] = FLD(igS32, obj, 0x80);
    header[5] = FLD(igS32, obj, 0x7C);
    header[6] = FLD(igS32, obj, 0x88);
    header[7] = FLD(igS32, obj, 0x84);
    header[8] = FLD(igS32, obj, 0x78);
    header[9] = FLD(igS32, obj, 0x74);
    header[10] = FLD(igS32, obj, 0x54);
    igU32 flags = FLD(igU32, obj, 0x58);
    if (FLD(igU8, obj, 0xBC))
        flags |= 0x80000000;
    if (FLD(igU8, obj, 0xBD))
        flags |= 0x40000000;
    header[11] = flags;
    if (FLD(igU8, obj, 0x94))
        swapData(FLD(void*, obj, 0xB8), header, 0xC);
    streamWrite(FLD(void*, obj, 0x5C), header, 4, 0xC);
    poolFree(FLD(void*, obj, 0x100), header);
    return lbl_802339D8;
}

/* Writes the blocks; fails when nothing at all was written. */
extern "C" igResult fn_800407B8(void* obj) {
    igS32 a = streamWrite(FLD(void*, obj, 0x5C), FLD(void*, obj, 0xA4), FLD(igS32, obj, 0x78), 1);
    igS32 b = streamWrite(FLD(void*, obj, 0x5C), FLD(void*, obj, 0xD4), FLD(igS32, obj, 0xD8), 1);
    igS32 c = streamWrite(FLD(void*, obj, 0x5C), FLD(void*, obj, 0x98), FLD(igS32, obj, 0x70), 1);
    if (FLD(void*, obj, 0xC8)) {
        streamWrite(FLD(void*, obj, 0x5C), FLD(void*, obj, 0xC8), FLD(igS32, obj, 0xCC), 1);
        poolFree(FLD(void*, obj, 0x100), FLD(void*, obj, 0xC8));
        FLD(void*, obj, 0xC8) = 0;
    }
    igS32 d = streamWrite(FLD(void*, obj, 0x5C), FLD(void*, obj, 0x9C), FLD(igS32, obj, 0x68), 1);
    if (FLD(igS32, obj, 0xC4) > -1) {
        if (FLD(igU8, obj, 0x94))
            swapData(FLD(void*, obj, 0xB8), (igU8*)obj + FLD(igS32, lbl_80233304, 0x8), 1);
        streamWrite(FLD(void*, obj, 0x5C), (igU8*)obj + FLD(igS32, lbl_80233304, 0x8), 4, 1);
    }
    igS32 e = streamWrite(FLD(void*, obj, 0x5C), FLD(void*, obj, 0xA0), FLD(igS32, obj, 0x80), 1);
    if (c + (d + e + ((igS32 (*)(void*))VF(obj, 0x7C))(obj) + a + b) == 0)
        return lbl_802339DC;
    return lbl_802339D8;
}

extern "C" igResult fn_800409A4(void* obj) {
    if (FLD(igS32, obj, 0xB0))
        fn_8003F5B4(obj);
    return lbl_802339D8;
}

/* Frees the write buffers. */
extern "C" igResult fn_800409EC(void* obj) {
    poolFree(FLD(void*, obj, 0x100), FLD(void*, obj, 0x98));
    FLD(void*, obj, 0x98) = 0;
    poolFree(FLD(void*, obj, 0x100), FLD(void*, obj, 0x9C));
    FLD(void*, obj, 0x9C) = 0;
    poolFree(FLD(void*, obj, 0x100), FLD(void*, obj, 0xA0));
    FLD(void*, obj, 0xA0) = 0;
    poolFree(FLD(void*, obj, 0x100), FLD(void*, obj, 0xA4));
    FLD(void*, obj, 0xA4) = 0;
    poolFree(FLD(void*, obj, 0x100), FLD(void*, obj, 0xD4));
    FLD(void*, obj, 0xD4) = 0;
    return lbl_802339D8;
}

extern "C" igResult fn_80040ACC(void* obj) {
    void* list = FLD(void*, obj, 0x1C);
    if (FLD(igS32, list, 0x8) > 0) {
        FLD(igS32, obj, 0xC4) = fn_8002B370(obj, list, 0, 0);
        FLD(igU8, obj, 0xBC) = 1;
    }
    return lbl_802339D8;
}

/* The callees stay out of line, as in retail. */
#pragma dont_inline on
/* Writes the whole file to `source`; returns the item count, 0 on failure. */
extern "C" igS32 fn_80040B38(void* obj, void* source) {
    igResult open;
    fn_8003F72C(&open, obj, source);
    if (open.value == lbl_802339DC.value)
        return 0;
    if (fn_80040ACC(obj).value == lbl_802339DC.value)
        return 0;
    fn_8005C150(obj, lbl_80232B98);
    FLD(igS32, obj, 0x64) = FLD(igS32, obj, 0x8);
    if (lbl_80233394 == 0)
        fn_80045CE0();
    void* swapper = lbl_80233394;
    if (swapper)
        FLD(igU32, swapper, 4) += 1;
    void* old = FLD(void*, obj, 0xB8);
    if (old) {
        FLD(igU32, old, 4) -= 1;
        if (!(FLD(igU32, old, 4) & 0x7FFFFF))
            fn_800590E4((igObject*)old);
    }
    FLD(void*, obj, 0xB8) = swapper;
    if (fn_8003F844(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_8003F950(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_8003F9D8(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_8003FA64(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_8003FEF8(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_80040114(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_8004033C(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_800404E8(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_800405C8(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_8004066C(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_800407B8(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_800409A4(obj).value == lbl_802339DC.value)
        return 0;
    if (fn_800409EC(obj).value == lbl_802339DC.value)
        return 0;
    if (FLD(igU8, obj, 0xFE) == 1) {
        ((igResult (*)(void*))VF(obj, 0x74))(obj);
    }
    return FLD(igS32, obj, 0x64);
}
#pragma dont_inline reset
