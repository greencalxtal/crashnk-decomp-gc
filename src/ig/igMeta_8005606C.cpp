// Engine unit .text 0x8005606C..0x800564E0: meta object constructor, its
// instantiation helpers and the instance-side helpers of the same TU
// (fn_8005606C, fn_800561AC, fn_800561D8, fn_800562CC, fn_80056390,
// fn_8005645C).
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" {
extern void* lbl_801FA1D8;
extern void* lbl_802333A8;
extern void* lbl_802334E4;

void fn_800589A4(void* self);
void* fn_80046988(int size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* table, const char* text);
void* fn_800463D4(void* a, void* b);
void fn_80046340(void* a, void* b);
void fn_80058A78(void* object, void* meta);
void fn_80058B68(void* object, void* meta);
void fn_80056588(void* object, igMetaField* field);
void* fn_800561D8(igMetaObject* meta, void* pool);
}

#define FIELD(p, t, off) (*(t*)((char*)(p) + (off)))

static inline void releaseString(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" void* fn_8005606C(void* object) {
    fn_800589A4(object);
    FIELD(object, void*, 0x00) = &lbl_801FA1D8;
    FIELD(object, igU32, 0x1C) = 0;
    FIELD(object, igU32, 0x28) = 0;
    FIELD(object, igU32, 0x30) = 0;
    FIELD(object, igU32, 0x34) = 0;
    FIELD(object, igU32, 0x38) = 0;
    FIELD(object, igU32, 0x3C) = 0;
    FIELD(object, igU32, 0x40) = 0;
    FIELD(object, igU32, 0x44) = 0;
    FIELD(object, igU8, 0x18) = 0;
    FIELD(object, igU8, 0x19) = 1;
    if (lbl_802333A8 == 0) {
        void* table = fn_80046988(0x10);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    char* text = fn_800468DC(lbl_802333A8, 0);
    releaseString(FIELD(object, char*, 0x1C));
    FIELD(object, char*, 0x1C) = text;
    FIELD(object, igU8, 0x1A) = 0;
    FIELD(object, igU32, 0x10) = 1;
    FIELD(object, igU32, 0x14) = 0;
    FIELD(object, igU32, 0x0C) = 0;
    FIELD(object, igU32, 0x08) = 0;
    FIELD(object, void*, 0x28) = fn_800463D4(0, 0);
    FIELD(object, igU32, 0x20) = 0;
    FIELD(object, igU32, 0x2C) = 0;
    FIELD(object, igU32, 0x24) = 0;
    FIELD(object, igU32, 0x48) = (igU32)-1;
    FIELD(object, igU32, 0x4C) = 0;
    FIELD(object, igU32, 0x50) = 0;
    FIELD(object, igU32, 0x54) = 0;
    FIELD(object, igU32, 0x58) = 0;
    FIELD(object, igU16, 0x5C) = 4;
    return object;
}

extern "C" void* fn_800561AC(igMetaObject* meta) {
    return fn_800561D8(meta, lbl_802334E4);
}

typedef void* (*MetaFactory)(void* pool);
typedef void* (*PoolFactory)(void* pool, igS32 size);
typedef igMetaObject* (*MetaHook)(igMetaObject* meta);

#pragma auto_inline off
extern "C" void* fn_800561D8(igMetaObject* meta, void* pool) {
    if (!(FIELD(meta, igU32, 0x24) & 4))
        return 0;
    MetaHook hook = (MetaHook)FIELD(meta, void*, 0x3C);
    if (hook != 0)
        return fn_800561D8(hook(meta), pool);
    if (FIELD(meta, igU8, 0x1A) == 1)
        return 0;
    if (pool == 0)
        pool = lbl_802334E4;
    void* result;
    if (FIELD(lbl_802329D0, igU8, 0x00) == 0) {
        MetaFactory factory = (MetaFactory)FIELD(meta, void*, 0x54);
        result = factory(pool);
    } else {
        igS32 base = FIELD(meta, igS32, 0x20);
        PoolFactory factory = (PoolFactory)((void**)*(void**)pool)[45];
        result = (char*)factory(pool, base + FIELD(meta, igS32, 0x48)) + base;
        if (result != 0)
            fn_80058A78(result, meta);
    }
    return result;
}

extern "C" void* fn_800562CC(igMetaObject* meta, void* pool) {
    if (!(FIELD(meta, igU32, 0x24) & 4))
        return 0;
    MetaHook hook = (MetaHook)FIELD(meta, void*, 0x3C);
    if (hook != 0)
        return fn_800562CC(hook(meta), pool);
    if (FIELD(meta, igU8, 0x1A) == 1)
        return 0;
    if (pool == 0)
        pool = lbl_802334E4;
    igS32 base = FIELD(meta, igS32, 0x20);
    PoolFactory factory = (PoolFactory)((void**)*(void**)pool)[45];
    void* result = (char*)factory(pool, base + FIELD(meta, igS32, 0x48)) + base;
    if (result != 0)
        fn_80058B68(result, meta);
    return result;
}

extern "C" void fn_80056390(void* object, igMetaObject* meta) {
    if (meta != 0) {
        if (FIELD(meta, void*, 0x34) == 0)
            FIELD(meta, void*, 0x34) = fn_800463D4(FIELD(lbl_802329D0, void*, 0x34), meta);
        fn_80046340(FIELD(meta, void*, 0x34), object);
        FIELD(object, void*, 0x38) = meta;
        FIELD(object, igU32, 0x60) = FIELD(FIELD(object, void*, 0x38), igU32, 0x60);
        FIELD(object, igU16, 0x5C) = FIELD(FIELD(object, void*, 0x38), igU16, 0x5C);
        FIELD(object, igU32, 0x20) = FIELD(FIELD(object, void*, 0x38), igU32, 0x20);
        FIELD(object, igU32, 0x48) = FIELD(FIELD(object, void*, 0x38), igU32, 0x48);
        igS32 count = FIELD(meta->_fields, igS32, 0xC);
        for (igS32 i = 0; i < count; i++)
            fn_80056588(object, fn_80056674(meta, i));
    }
}

extern "C" igS32 fn_8005645C(void* object, igU8 recurse) {
    igS32 total = FIELD(object, igS32, 0x2C);
    if (recurse != 0) {
        void* list = FIELD(object, void*, 0x34);
        if (list != 0) {
            igS32 count = FIELD(list, igS32, 0xC);
            for (igS32 i = 0; i < count; i++)
                total += fn_8005645C(FIELD(FIELD(list, void*, 0x8), void*, i * 4), 1);
        }
    }
    return total;
}

#pragma auto_inline on
