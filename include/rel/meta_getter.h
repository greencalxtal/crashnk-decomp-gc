#ifndef REL_META_GETTER_H
#define REL_META_GETTER_H

// Shared by the class getMetaObject / ctor / dtor units of the level-data and
// scene-object classes (REL .text 0x17AEA8..0x17C19C). Names are placeholders:
// offsets, vtable addresses and call targets are the retail ones.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void fn_800A66FC(void* p);
void fn_80057240(void* out, s32 abstract, void* slot, void* parent, void* hook, void* getMeta,
                 const char* name, u32 size, void* create, s32 z1, void* init, s32 z2, void* fields);
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 n);
void* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, void* a, void* b, void* c, s32 idx);
u32 fn_800575B0(u32 x);
extern void* lbl_802329D0; // class table pointer; +0x390 is the field offset, +0x34 the init arg
}

// Counted handle: refcount at +4, released through fn_800590E4 when the low 23 bits hit 0.
static inline void addRef(void* p) {
    if (p) ((u32*)p)[1] += 1;
}

static inline void rel(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// Releases the handle stored at p+off.
static inline void relAt(void* p, u32 off) {
    rel(*(void**)((u8*)p + off));
}

// Counted array: the element count sits 4 bytes before the data, the header 8 bytes before.
static inline void relCounted(void* m) {
    if (m) {
        u32 n = ((u32*)m)[-1] - 1;
        ((u32*)m)[-1] = n;
        if (n == 0) fn_8006BD54(*(void**)((u8*)m - 8), (void*)((u8*)m - 8));
    }
}

static inline void put(void* p, u32 off, u32 v) {
    *(u32*)((u8*)p + off) = v;
}

static inline void setVt(void* p, void* vt) {
    *(void**)p = vt;
}

// Field offset of the class table (lbl_802329D0 + 0x390) and the field loaded from p.
static inline void* fieldOf(void* p) {
    u32 off = *(u32*)((u8*)lbl_802329D0 + 0x390);
    return *(void**)((u8*)p + off);
}

// Once-flags: f[0] is the flag, f[1] the guard byte that is set on first use.
static inline void metaOnce(u8* f) {
    if ((s8)f[1] == 0) {
        f[0] = 0;
        f[1] = 1;
    }
    if (f[0] == 0) f[0] = 1;
}

// Copies the fresh handle sret into *out, keeping both counts balanced.
static inline void metaStore(void** out, void* sret) {
    void* t = sret;
    addRef(t);
    rel(sret);
    *out = t;
    addRef(*out);
    rel(t);
}

#endif
