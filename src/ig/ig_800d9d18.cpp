// ig unit .text 0x800D9D18-0x800DA4E8: attribute lookup in a geometry's list
// (+0x10) and the conversion of a vertex array into a freshly built one.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

struct AttrList {
    igU8 _00[8];
    igS32 count;    // 0x08
    igU8 _0C[4];
    void** data;    // 0x10
};

struct Vec2 {
    igF32 x, y;
};

extern "C" {
extern igMetaObject* lbl_8023AD40;
extern void* lbl_80239990;
extern void* lbl_802399C8;
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_8005A8B4(void* self);
void* fn_800DE390(void* pool);
void* fn_800DCFD0(void* pool);
}

#pragma auto_inline off

extern "C" void* fn_800D9D18(void* attrs, igS32 type, igS32 index) {
    void* found = 0;
    for (igS32 i = 0; i < FLD(AttrList*, attrs, 0x10)->count; i++) {
        void* a = FLD(AttrList*, attrs, 0x10)->data[i];
        if (!(a && fn_8005A5AC(a, lbl_8023AD40)))
            a = 0;
        if (type == FLD(igS32, a, 0x10) && (igU32)index == FLD(igU32, a, 0x14)) {
            found = a;
            break;
        }
    }
    return found;
}

typedef void* (*MetaFn)(void*);

extern "C" void* fn_800D9DD0(void* attrs, igS32 index) {
    void* a = fn_800D9D18(attrs, 1, index);
    if (a) {
        void* meta = lbl_80239990;
        if (meta == VFN(FLD(void*, a, 0xC), 0x4C, MetaFn)(FLD(void*, a, 0xC)))
            return FLD(void*, FLD(void*, a, 0xC), 8);
        meta = lbl_802399C8;
        if (meta == VFN(FLD(void*, a, 0xC), 0x4C, MetaFn)(FLD(void*, a, 0xC)))
            return FLD(void*, FLD(void*, a, 0xC), 8);
    }
    return 0;
}

typedef void (*FlagsFn)(void*, igU32*);
typedef igU32 (*CountFn)(void*, igS32);
typedef igS32 (*UsageFn)(void*);
typedef void (*BuildFn)(void*, igU32*, igU32, igS32, void*);
typedef void* (*GetPtr)(void*, igU32);
typedef void (*SetPtr)(void*, igU32, void*);
typedef igF32 (*GetWeight)(void*, igU32, igU32);
typedef void (*SetWeight)(void*, igU32, igU32, igF32);
typedef igU32 (*GetWord)(void*, igU32, igU32);
typedef void (*SetWord)(void*, igU32, igU32, igU32);
typedef igF32 (*GetFloat)(void*, igU32);
typedef void (*SetFloat)(void*, igU32, igF32);
typedef void (*GetVec2)(void*, igU32, Vec2*);
typedef void (*SetVec2)(void*, igU32, Vec2*);

/* Copies one per-vertex pointer channel: src slot `get`, dst slot `set`. */
static inline void copyChannel(void* src, void* dst, igU32 n, int get, int set) {
    for (igU32 i = 0; i < n; i++) {
        void* v = VFN(src, get, GetPtr)(src, i);
        VFN(dst, set, SetPtr)(dst, i, v);
    }
}

extern "C" igS32 fn_800D9E74(void* self, igS32 a4, igS32 a5, igS32 a6, void* a7) {
    igObject* built = (igObject*)fn_800DE390(fn_8005A8B4(self));
    if (!built)
        return 0;
    igObject* info = (igObject*)fn_800DCFD0(fn_8005A8B4(self));
    if (!info) {
        built->release();
        return 0;
    }
    if (self)
        ((igObject*)self)->addRef();
    if (FLD(igObject*, info, 0xC))
        FLD(igObject*, info, 0xC)->release();
    FLD(void*, info, 0xC) = self;

    igU32 flags = 0;
    VFN(info, 0xDC, FlagsFn)(info, &flags);
    igU32 n = VFN(self, 0x58, CountFn)(self, 0);
    igS32 usage = VFN(info, 0x60, UsageFn)(info);
    VFN(built, 0x54, BuildFn)(built, &flags, n, usage, a7);

    if (flags & 1)
        copyChannel(info, built, n, 0x6C, 0x68);
    if (flags & 2)
        copyChannel(info, built, n, 0x78, 0x74);
    if (flags & 4)
        copyChannel(info, built, n, 0x9C, 0x98);
    if ((flags >> 4) & 0xF) {
        for (igU32 i = 0; i < n; i++) {
            for (igU32 j = 0; j < ((flags >> 4) & 0xF); j++) {
                igF32 w = VFN(info, 0xA8, GetWeight)(info, j, i);
                VFN(built, 0xA8, SetWeight)(built, j, i, w);
            }
        }
    }
    if ((flags >> 8) & 0xF) {
        for (igU32 i = 0; i < n; i++) {
            for (igU32 j = 0; j < ((flags >> 8) & 0xF); j++) {
                igU32 v = VFN(info, 0xB0, GetWord)(info, j, i);
                VFN(built, 0xB4, SetWord)(built, j, i, v);
            }
        }
    }
    if (flags & 0x800000)
        copyChannel(info, built, n, 0x90, 0x8C);
    if (flags & 0x400000)
        copyChannel(info, built, n, 0x84, 0x80);
    igU32 kind = (flags >> 20) & 3;
    if (kind != 0) {
        if (kind == 1) {
            for (igU32 i = 0; i < n; i++) {
                igF32 v = VFN(info, 0xC4, GetFloat)(info, i);
                VFN(built, 0xC8, SetFloat)(built, i, v);
            }
        } else if (kind == 2) {
            for (igU32 i = 0; i < n; i++) {
                Vec2 v;
                VFN(info, 0xCC, GetVec2)(info, i, &v);
                Vec2 copy = v;
                VFN(built, 0xD0, SetVec2)(built, i, &copy);
            }
        }
    }
    if ((flags >> 16) & 0xF) {
        for (igU32 i = 0; i < n; i++) {
            for (igU32 j = 0; j < ((flags >> 16) & 0xF); j++) {
                igU32 v = VFN(info, 0xBC, GetWord)(info, j, i);
                VFN(built, 0xBC, SetWord)(built, j, i, v);
            }
        }
    }

    built->addRef();
    if (FLD(igObject*, self, 0xC))
        FLD(igObject*, self, 0xC)->release();
    FLD(igObject*, self, 0xC) = built;
    info->release();
    built->release();
    return 1;
}

extern "C" void fn_800DA488(void* self) {
    FLD(igU8, self, 0x10) = 0;
    if (FLD(igObject*, self, 0x14))
        FLD(igObject*, self, 0x14)->release();
    FLD(igObject*, self, 0x14) = 0;
}
