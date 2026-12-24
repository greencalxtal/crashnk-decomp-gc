// Engine unit .text 0x8014A7E4..0x8014AE98: controller update, selection change and event handling.
#include "ig/ig_twins.h"

#pragma auto_inline off

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

struct EventMsg {
    igS32 kind;
    void* source;
    igU32 id;
};
extern "C" void fn_8014F1B4(void* self, void* msg);

static inline void post(void* to, void* source, igU32 id) {
    EventMsg msg;
    msg.kind = 2;
    msg.source = source;
    msg.id = id;
    fn_8014F1B4(to, &msg);
}

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}
static inline void addRefNZ(void* p) {
    if (p) ((igObject*)p)->addRef();
}
static inline void setRef(void** slot, void* value) {
    addRefNZ(value);
    releaseRef(*slot);
    *slot = value;
}

extern "C" void* lbl_80242770;
extern "C" igU32 lbl_80242798, lbl_8024279C, lbl_802427A0;
extern "C" igF32 lbl_801E7FD8, lbl_801E7FDC;
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_80112758(void* self);
extern "C" void fn_80112580(void* self, igU32 value);
extern "C" void fn_801152A8(void* self);
extern "C" void fn_800AB840(void* self, const igF32* a, const igF32* b);
extern "C" void fn_800AB954(void* self, void* out);
extern "C" void* fn_801485D8(void* self);
extern "C" igU8 fn_801486D8(void* self);
extern "C" void fn_80148714(void* self, igU32 flag);
extern "C" void fn_801486E4(void* self, igU32 flag);
extern "C" void fn_80148738(void* self, igU32 flag);
extern "C" void fn_801491E0(void* self, igU32 value);
extern "C" void fn_8014B264(void* self, void* value);

extern "C" void fn_8014A7E4(void* self, const void* ev) {
    igU32 value = FLD(const igU32, ev, 0x8);
    if (FLD(const igF32, ev, 0x14) <= FLD(igF32, self, 0x18)) {
        FLD(igU8, self, 0x1C) = 1;
        FLD(igF32, self, 0x18) = FLD(const igF32, ev, 0x14);
        void* found = fn_80112758(fn_8005A8B4(self));
        void* volatile local = found;
        addRefNZ(found);
        releaseRef(FLD(void*, self, 0x20));
        FLD(void*, self, 0x20) = found;
        releaseRef(local);
        fn_80112580(FLD(void*, self, 0x20), value);
    }
}

extern "C" void fn_8014A8BC(void* self, void* obj) {
    void* selected = 0;
    if (FLD(void*, obj, 0xA4)) {
        fn_801152A8(FLD(void*, self, 0x10));
        igF32 a[3];
        a[0] = FLD(igF32, obj, 0x14);
        a[1] = FLD(igF32, obj, 0x18);
        a[2] = lbl_801E7FD8;
        igF32 b[3];
        b[0] = FLD(igF32, obj, 0x14);
        b[1] = FLD(igF32, obj, 0x18);
        b[2] = lbl_801E7FDC;
        fn_800AB840(FLD(void*, self, 0x14), a, b);
        fn_800AB954(FLD(void*, self, 0x14), (igU8*)self + 0x24);
        FLD(igF32, self, 0x18) = FLD(igF32, FLD(void*, self, 0x14), 0x20);
        FLD(igU8, self, 0x1C) = 0;
        releaseRef(FLD(void*, self, 0x20));
        FLD(void*, self, 0x20) = 0;
        lbl_80242770 = self;
        void* t = FLD(void*, self, 0x10);
        ((void (*)(void*, void*))VFN(t, 0x58))(t, FLD(void*, FLD(void*, obj, 0xA4), 0x1C));
        lbl_80242770 = 0;
        if (FLD(igU8, self, 0x1C))
            selected = fn_801485D8(FLD(void*, self, 0x20));
    }
    addRefNZ(selected);
    releaseRef(FLD(void*, obj, 0xAC));
    FLD(void*, obj, 0xAC) = selected;
    post(obj, self, lbl_8024279C);
}

extern "C" void fn_8014AD80(void* self, void* node, void* stop, igU32 flag);
extern "C" void* fn_8014ADEC(void* self, void* node);

extern "C" void fn_8014AA44(void* self, const void* ev) {
    void* m = FLD(void*, self, 0x8);
    igU32 id = FLD(const igU32, ev, 0x8);
    if (id == lbl_8024279C) {
        void* n = FLD(void*, m, 0xAC);
        void* old = FLD(void*, self, 0xC);
        if (old != n) {
            if (old)
                fn_80148714(old, 0);
            if (n)
                fn_80148714(n, 1);
        }
        if (n && fn_801486D8(n) && n != FLD(void*, m, 0xA8))
            fn_8014B264(m, n);
        setRef(&FLD(void*, self, 0xC), n);
    } else if (id == lbl_80242798) {
        void* n = FLD(void*, m, 0xA8);
        void* stop = fn_8014ADEC(self, n);
        if (FLD(void*, self, 0x10)) {
            fn_801486E4(FLD(void*, self, 0x10), 0);
            fn_8014AD80(self, FLD(void*, self, 0x10), stop, 0);
        }
        if (n) {
            fn_801486E4(n, 1);
            fn_8014AD80(self, n, stop, 1);
        }
        setRef(&FLD(void*, self, 0x10), n);
    } else if (id == lbl_802427A0) {
        void* old = FLD(void*, self, 0x14);
        void* n = FLD(void*, m, 0xB0);
        if (old)
            fn_80148738(old, 0);
        if (n)
            fn_80148738(n, 1);
        setRef(&FLD(void*, self, 0x14), n);
    } else if (FLD(const igS32, ev, 0) == 0) {
        setRef(&FLD(void*, self, 0x14), FLD(void*, m, 0xB0));
        setRef(&FLD(void*, self, 0x10), FLD(void*, m, 0xA8));
        setRef(&FLD(void*, self, 0xC), FLD(void*, m, 0xAC));
        if (FLD(void*, self, 0x14))
            fn_80148738(FLD(void*, self, 0x14), 1);
        if (FLD(void*, self, 0x10))
            fn_801486E4(FLD(void*, self, 0x10), 1);
        if (FLD(void*, self, 0xC))
            fn_80148714(FLD(void*, self, 0xC), 1);
    }
}

extern "C" void fn_8014AD80(void* self, void* node, void* stop, igU32 flag) {
    if (node && node != stop) {
        fn_801491E0(FLD(void*, node, 0x10), flag);
        fn_8014AD80(self, FLD(void*, node, 0x18), stop, flag);
    }
}

extern "C" void* fn_8014ADEC(void* self, void* node) {
    if (!node)
        return 0;
    if (!FLD(igU8, FLD(void*, node, 0x10), 0x1C))
        node = fn_8014ADEC(self, FLD(void*, node, 0x18));
    return node;
}

extern "C" void fn_800A6E3C(void* dst, void* src);
extern "C" void fn_800FD04C(void* a, void* b);

extern "C" void fn_8014AE3C(void* self) {
    void* obj = FLD(void*, self, 0x14);
    ((void (*)(void*, void*))VFN(obj, 0x64))(obj, FLD(void*, self, 0x8));
    igF32 mat[16];
    fn_800A6E3C(mat, (igU8*)FLD(void*, self, 0x10) + 0x20);
    fn_800FD04C(FLD(void*, self, 0x14), mat);
}
