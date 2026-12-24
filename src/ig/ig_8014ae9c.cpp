// Engine unit .text 0x8014AE9C..0x8014B9F4: GUI system model: focus, navigation, key and mouse input.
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

extern "C" igU32 lbl_8024277C, lbl_80242780, lbl_80242784, lbl_80242794, lbl_80242798, lbl_802427A4;
extern "C" igF32 lbl_801E7FD0;
extern "C" void fn_80058A54(void* self);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_8014C0D8(void* pool);
extern "C" void* fn_8014C314(void* pool);
extern "C" void* fn_8014C7FC(void* pool);
extern "C" void fn_80151E38(void* object, void* owner);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A6EE0(void* m, const igF32* t);
extern "C" void fn_8011302C(void** out, void* self, igS32 index);
extern "C" void* fn_80148684(void* self, void* node, igU32 flags);
extern "C" igU8 fn_801486D8(void* self);
extern "C" igU32 fn_8014875C(void* self); // returns a byte; retail forwards r3 unmasked
extern "C" void fn_80148738(void* self, igU32 flag);
extern "C" void fn_8014B264(void* self, void* value);
extern "C" void fn_8014B690(void* self);

extern "C" void fn_8014AE9C(void* self) {
    void* t = FLD(void*, self, 0x14);
    ((void (*)(void*))VFN(t, 0x70))(t);
    t = FLD(void*, self, 0x14);
    ((void (*)(void*, void*))VFN(t, 0x58))(t, FLD(void*, self, 0xC));
    t = FLD(void*, self, 0x14);
    void* r = ((void* (*)(void*))VFN(t, 0x6C))(t);
    setRef(&FLD(void*, self, 0x18), r);
}

extern "C" void fn_8014AF4C(void* self) {
    void* t = FLD(void*, self, 0x8);
    ((void (*)(void*, igS32, void*))VFN(t, 0x31C))(t, 0, (igU8*)FLD(void*, self, 0x10) + 0x60);
    t = FLD(void*, self, 0x18);
    ((void (*)(void*, void*))VFN(t, 0x54))(t, FLD(void*, self, 0x8));
}

extern "C" void fn_8014AFAC(void* self) {
    fn_80058A54(self);
    void* volatile a = 0;
    void* b;
    void* pool = fn_8005A8B4(self);
    releaseRef(a);
    a = fn_8014C0D8(pool);
    fn_80151E38(a, FLD(void*, self, 0xC));
    fn_8005B9F8(FLD(void*, self, 0x10), a);

    b = fn_8014C314(fn_8005A8B4(self));
    FLD(void*, b, 0xC) = self;
    void* volatile bref = b;
    fn_80151E38(b, FLD(void*, self, 0xC));
    fn_8005B9F8(FLD(void*, self, 0x10), bref);

    pool = fn_8005A8B4(self);
    releaseRef(a);
    a = fn_8014C7FC(pool);
    fn_80151E38(a, FLD(void*, self, 0xC));
    fn_8005B9F8(FLD(void*, self, 0x10), a);
    fn_80112E94(FLD(void*, self, 0x14), FLD(void*, self, 0x1C));
    void* v = FLD(void*, self, 0x14);
    setRef(&FLD(void*, FLD(void*, self, 0x8), 0xC), v);
    v = FLD(void*, self, 0xC);
    setRef(&FLD(void*, FLD(void*, self, 0x8), 0x10), v);
    releaseRef(bref);
    releaseRef(a);
}

extern "C" void fn_8014B1AC(void* self, igF32* v) {
    void* d = FLD(void*, self, 0x18);
    igF32 x = FLD(igF32, d, 0xC);
    igF32 y = FLD(igF32, d, 0x10);
    igF32 mat[16];
    fn_800A66FC(mat);
    v[0] -= x;
    v[1] -= y;
    v[2] -= lbl_801E7FD0;
    fn_800A6EE0(mat, v);
    void* t = FLD(void*, self, 0x1C);
    ((void (*)(void*, void*))VFN(t, 0x88))(t, mat);
}

extern "C" void fn_8014B264(void* self, void* value) {
    setRef(&FLD(void*, self, 0xA8), value);
    post(self, 0, lbl_80242798);
}

extern "C" void fn_8014B2FC(void* self, void* value) {
    void* a4 = FLD(void*, FLD(void*, self, 0xC), 0xA4);
    if (a4)
        FLD(void*, a4, 0x8) = 0;
    setRef(&FLD(void*, FLD(void*, self, 0xC), 0xA4), value);
    post(FLD(void*, self, 0xC), 0, lbl_80242794);
    void* list = FLD(void*, FLD(void*, self, 0x14), 0x1C);
    igS32 count = list ? FLD(igS32, list, 0x8) : 0;
    if (count > 1) {
        void* first;
        fn_8011302C(&first, FLD(void*, self, 0x14), 0);
        releaseRef(first);
    }
    if (value) {
        void* t = FLD(void*, self, 0x14);
        ((void (*)(void*, igS32, void*))VFN(t, 0x80))(t, 0, FLD(void*, value, 0x1C));
    }
    if (value)
        FLD(void*, value, 0x8) = self;
}

// Walk up from `node` (or down from the root's first child when node is 0)
// until the parent's handler yields a target, then follow it to the leaf.
extern "C" void* fn_8014B440(void* self, void* node, igU32 flags) {
    void* r;
    if (node) {
        do {
            void* parent = FLD(void*, node, 0x18);
            if (!parent)
                return 0;
            r = fn_80148684(parent, node, flags);
            node = parent;
        } while (!r);
    } else {
        r = FLD(void*, FLD(void*, self, 0xC), 0xA4);
    }
    while (r) {
        node = r;
        r = fn_80148684(r, 0, flags);
    }
    return node;
}

extern "C" void fn_8014B4D4(void* self, igU32 dir) {
    void* first = FLD(void*, FLD(void*, self, 0xC), 0xA8);
    void* node = first;
    igU8 handled = 0;
    if (node) {
        void* obj = FLD(void*, node, 0xC);
        handled = ((igU8 (*)(void*, igU32))VFN(obj, 0x7C))(obj, dir);
    }
    if (!handled) {
        do {
            node = fn_8014B440(self, node, dir);
            if (node == FLD(void*, FLD(void*, self, 0xC), 0xA8) || !node)
                break;
        } while (!fn_801486D8(node));
    }
    fn_8014B264(FLD(void*, self, 0xC), node);
}

extern "C" igS32 fn_8014B580(void* self, igS32 key, igU8 down) {
    if (!FLD(igU8, FLD(void*, self, 0xC), 0xA0))
        return 0;
    igS32 handled = 0;
    switch (key) {
    case 0x81:
        if (down)
            fn_8014B4D4(self, 2);
        handled = 1;
        break;
    case 0x83:
        if (down)
            fn_8014B4D4(self, 3);
        handled = 1;
        break;
    case 0x80:
        if (down)
            fn_8014B4D4(self, 0);
        handled = 1;
        break;
    case 0x82:
        if (down)
            fn_8014B4D4(self, 1);
        handled = 1;
        break;
    case 9:
        if (down)
            fn_8014B4D4(self, 4);
        handled = 1;
        break;
    case 0xD:
    case 0x20:
        if (down)
            fn_8014B690(self);
        handled = 1;
        break;
    }
    return handled;
}

extern "C" void fn_8014B690(void* self) {
    void* node = FLD(void*, FLD(void*, self, 0xC), 0xA8);
    if (node) {
        igU32 state = fn_8014875C(node);
        fn_80148738(node, (igU8)state == 0);
        fn_80148738(node, state);
    }
}

extern "C" igU8 fn_8014B6FC(void* self, igF32 x, igF32 y) {
    void* m = FLD(void*, self, 0xC);
    if (!FLD(igU8, m, 0xA0))
        return 0;
    FLD(igF32, m, 0x14) = x;
    FLD(igF32, m, 0x18) = y;
    post(FLD(void*, self, 0xC), 0, lbl_80242780);
    return FLD(void*, FLD(void*, self, 0xC), 0xB0) != 0;
}

extern "C" igS32 fn_8014B780(void* self, igS32 x, igS32 y) {
    void* m = FLD(void*, self, 0xC);
    FLD(igF32, m, 0xC) = (igF32)x;
    FLD(igF32, m, 0x10) = (igF32)y;
    post(FLD(void*, self, 0xC), 0, lbl_8024277C);
    return 0;
}

extern "C" igS32 fn_8014B80C(void* self) {
    FLD(igU8, FLD(void*, self, 0xC), 0xB4) = 1;
    post(FLD(void*, self, 0xC), 0, lbl_802427A4);
    return 1;
}

extern "C" igU8 fn_8014B864(void* self, igS32 button, igU8 down) {
    void* m = FLD(void*, self, 0xC);
    if (!FLD(igU8, m, 0xA0))
        return 0;
    if (button != 0)
        return 0;
    FLD(igU8, m, 0x1C) = down;
    post(FLD(void*, self, 0xC), 0, lbl_80242784);
    return FLD(void*, FLD(void*, self, 0xC), 0xAC) != 0;
}

extern "C" igS32 fn_8014B8F4(void* self, igS32 unused, igS32 code, igU8 down) {
    if (!FLD(igU8, FLD(void*, self, 0xC), 0xA0))
        return 0;
    igS32 handled = 0;
    switch (code) {
    case 4:
        if (down)
            fn_8014B4D4(self, 2);
        handled = 1;
        break;
    case 6:
        if (down)
            fn_8014B4D4(self, 3);
        handled = 1;
        break;
    case 7:
        if (down)
            fn_8014B4D4(self, 0);
        handled = 1;
        break;
    case 5:
        if (down)
            fn_8014B4D4(self, 1);
        handled = 1;
        break;
    case 8:
        if (down)
            fn_8014B4D4(self, 5);
        handled = 1;
        break;
    case 9:
        if (down)
            fn_8014B4D4(self, 4);
        handled = 1;
        break;
    case 13:
        if (down)
            fn_8014B690(self);
        handled = 1;
        break;
    }
    return handled;
}
