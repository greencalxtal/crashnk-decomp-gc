// REL unit .text 0x1F8484..0x1F8C4C: load and release of the multi sprite
// group. The load step byte-swaps the 32-bit words of its point and sprite
// arrays in place (little-endian asset data on the big-endian console).

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

struct Obj {
    void** vt;
    u32 rc;
    u32 f8;
    u32 fC;
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A648(void* self, u32 size);
void fn_8005A814(void* self, void* block);
void fn_8011CE18(void* self, u8 load);
void fn_80112FA0(void* self);
void fn_800DE3D0();
void fn_1_1F8C4C(void* self);
struct Device {
    u8 pad0[0x24];
    u32 flags;    // 0x24
};
extern Device* lbl_8023ADA8;
}

struct Ref {
    Obj* p;
    Ref(Obj* o) {
        p = o;
        if (p) p->rc = p->rc + 1;
    }
    ~Ref() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

struct List {
    u32 f0, f4;
    s32 count;    // 0x08
    u32 fC;
    Obj** data;   // 0x10
};

struct SpriteArray {
    u32 f0, f4;
    u32 count;    // 0x08
    u8* data;     // 0x0C, 0x34 bytes (13 words) per sprite
};

struct Group {
    void** vt;
    u8 pad4[0x20 - 4];
    List* objects;       // 0x20
    u8 pad24[0x2C - 0x24];
    u32 extraCount;      // 0x2C
    u32 pointCount;      // 0x30
    u8* points;          // 0x34, 0x20 bytes (8 words) per point
    List* arrays;        // 0x38
    u32 f3C;
    Obj* current;        // 0x40
    u32 f44;
    u32 f48;
    u32 f4C;
    void* extra;         // 0x50
};

static inline void swapWord(u8* p) {
    u8* b = p + 3;
    u8* a = p;
    for (s32 i = 0, j = 3; j > i; i++, j--) {
        u8 t = *a;
        *a = *b;
        a++;
        *b = t;
        b--;
    }
}

static inline void ensureDevice() {
    if (lbl_8023ADA8 == 0 || (lbl_8023ADA8->flags & 4) == 0) fn_800DE3D0();
}

typedef void (*DeviceFn)(Obj* self, Device* device);

extern "C" void fn_1_1F8484(Group* g, u8 load) {
    if (!load) {
        g->f3C = 0;
    } else {
        for (u32 n = 0; n < g->pointCount; n++) {
            swapWord(&g->points[n * 0x20]);
            swapWord(&g->points[n * 0x20 + 0x4]);
            swapWord(&g->points[n * 0x20 + 0x8]);
            swapWord(&g->points[n * 0x20 + 0xC]);
            swapWord(&g->points[n * 0x20 + 0x10]);
            swapWord(&g->points[n * 0x20 + 0x14]);
            swapWord(&g->points[n * 0x20 + 0x18]);
            swapWord(&g->points[n * 0x20 + 0x1C]);
        }
        for (u32 k = 0; k < g->arrays->count; k++) {
            SpriteArray* a = (SpriteArray*)g->arrays->data[k];
            u32 count = a->count;
            u8* data = a->data;
            for (u32 n = 0; n < count; n++) {
                u8* s = data + n * 0x34;
                swapWord(s + 0x8);
                swapWord(s + 0xC);
                swapWord(s + 0x10);
                swapWord(s + 0x14);
                swapWord(s + 0x18);
                swapWord(s + 0x1C);
                swapWord(s + 0x20);
                swapWord(s + 0x24);
                swapWord(s + 0x28);
                swapWord(s + 0x2C);
                swapWord(s + 0x30);
            }
        }
        g->extra = fn_8005A648(g, g->extraCount << 4);
    }
    g->f48 = 1000;
    fn_8011CE18(g, load);
    ((void (*)(Group*, u32, u32))g->vt[0x64 / 4])(g, 0x40, 1);
    if (g->objects->count > 0) {
        Obj* first = (Obj*)g->objects->data[0]->fC;
        u32 flags = *((u32* (*)(Obj*))first->vt[0x58 / 4])(first);
        if ((flags & 1) == 0 || (flags & 2) != 0 || (flags & 4) == 0 || ((flags >> 16) & 0xF) != 1) {
            if (first) first->rc = first->rc + 1;
            Obj* old = g->current;
            if (old) {
                old->rc = old->rc - 1;
                if ((old->rc & 0x7FFFFF) == 0) fn_800590E4(old);
            }
            g->current = first;
            Obj* t = g->current;
            ensureDevice();
            ((DeviceFn)t->vt[0x48 / 4])(t, lbl_8023ADA8);
            fn_1_1F8C4C(g);
            t = g->current;
            ensureDevice();
            ((DeviceFn)t->vt[0x44 / 4])(t, lbl_8023ADA8);
        }
    }
}

extern "C" void fn_1_1F8B60(Group* g) {
    if (g->pointCount != 0) fn_8005A814(g, g->points);
    if (g->extraCount != 0) fn_8005A814(g, g->extra);
    for (s32 i = 0; i < g->arrays->count; i++) {
        Ref a(g->arrays->data[i]);
        fn_8005A814(g, (void*)a.p->fC);
        a.p->fC = 0;
    }
    fn_80112FA0(g);
}
