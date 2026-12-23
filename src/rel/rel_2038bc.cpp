// REL unit .text 0x2038BC..0x204DB4: vvSmokeGenSimple2 scene setup, particle
// reset and load fixup. Names are placeholders.
#include "rel/vv_smoke.h"

// Scene graph object: only the vtable slots used here are named.
struct Node {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void set58(int a);             // 0x58
    virtual void v5C(); virtual void v60();
    virtual void set64(int a, int b);      // 0x64
    virtual void v68(); virtual void v6C(); virtual void v70();
    virtual void set74(int a);             // 0x74
    virtual void set78(int a);             // 0x78
    virtual void v7C();
    virtual void update80();               // 0x80
    virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90();
    virtual void v94(); virtual void v98(); virtual void v9C(); virtual void vA0();
    virtual void vA4();
    virtual u8* allocA8(u32 count);        // 0xA8
    u32 rc;       // 0x04
    float x8;     // 0x08 (bounding sphere of the object made by fn_800ACECC)
    float xC;
    float x10;
    float x14;
    u8 pad18[0x20 - 0x18];
    void* children;    // 0x20
};

// Owning handle: assignment takes a reference and drops the old one.
struct NodeRef {
    Node* p;
    NodeRef() {}
    NodeRef(Node* n) : p(n) {}
    ~NodeRef() { release(); }
    void release() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
    void operator=(const NodeRef& o) {
        Node* n = o.p;
        if (n) n->rc = n->rc + 1;
        release();
        p = n;
    }
};

struct NodeList {
    u8 pad0[8];
    s32 count;     // 0x08
    s32 capacity;  // 0x0C
    void** data;   // 0x10
};

struct SmokeArgs {
    Node* parent;    // 0x00
    Node* reuse;     // 0x04
    u32 mode;        // 0x08
    u8 bC;
    u8 bD;
    u8 bE;
};

// The generator object, addressed by offset (its vtable is Node's).
struct SmokeObj {
    u8 pad0[0x0C];
    NodeRef bounds;      // 0x0C
    u8 pad10[0x20 - 0x10];
    u8 swapData;         // 0x20
    u8 pad21[3];
    u32 count;           // 0x24
    u8* particles;       // 0x28, 0x4C bytes each
    u8* records;         // 0x2C, 0x34 bytes each
    u32 recordCount;     // 0x30
    Node* owner;         // 0x34
};

#define AT(type, off) (*(type*)((u8*)self + (off)))

extern "C" {
Node* fn_800F5AD0(void* pool);
Node* fn_1_1F71A8(void* pool);
Node* fn_80089F80(void* pool);
Node* fn_80089144(void* pool);
Node* fn_80098284(void* pool);
Node* fn_8009ACD8(void* pool);
Node* fn_8008CC54(void* pool);
Node* fn_8008C8E0(void* pool);
Node* fn_800924F0(void* pool);
Node* fn_8008BA80(void* pool);
Node* fn_800ACECC(void* pool);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* obj);
void fn_80112E94(void* parent, void* child);
void fn_1_205334(void* self);
void fn_8011CE18(void* self, u8 flag);
NodeList* fn_1_202F24(void* pool);
void fn_800282F4(NodeList* list, int count, int size);
extern u32 lbl_1_bss_5BE1C;
extern NodeList* lbl_1_bss_5BE18;
extern float lbl_1_rodata_17618;
extern float lbl_1_rodata_1761C;
}

static inline void swapBytes(u8* p, s32 n) {
    u8* b = p + n - 1;
    u8* a = p;
    for (s32 i = 0, j = n - 1; j > i; i++, j--) {
        u8 t = *a;
        *a = *b;
        a++;
        *b = t;
        b--;
    }
}

extern "C" int fn_1_2038BC(SmokeObj* self, SmokeArgs* args) {
    if (args->parent == 0) return 0;
    if (args->reuse == 0) {
        NodeRef root(fn_800F5AD0(fn_8005A8B4(self)));
        NodeRef group(fn_1_1F71A8(fn_8005A8B4(self)));
        NodeRef a(fn_80089F80(fn_8005A8B4(self)));
        NodeRef b(fn_80089144(fn_8005A8B4(self)));
        NodeRef c(fn_80098284(fn_8005A8B4(self)));
        NodeRef d(fn_8009ACD8(fn_8005A8B4(self)));
        NodeRef e(fn_8008CC54(fn_8005A8B4(self)));
        NodeRef f(fn_8008C8E0(fn_8005A8B4(self)));
        NodeRef g(fn_800924F0(fn_8005A8B4(self)));
        NodeRef h(fn_8008BA80(fn_8005A8B4(self)));
        g.p->set74(0);
        a.p->set74(1);
        d.p->set58(0);
        d.p->set74(args->mode != 0);
        c.p->set58(0);
        c.p->set78(args->mode);
        AT(NodeRef, 0x104) = c;
        e.p->set74(args->bD);
        f.p->set74(args->bC);
        if (args->bE) {
            b.p->set74(1);
            b.p->set78(1);
        } else {
            b.p->set74(4);
            b.p->set78(5);
        }
        h.p->set78(0);
        fn_8005B9F8(root.p->children, a.p);
        fn_8005B9F8(root.p->children, c.p);
        fn_8005B9F8(root.p->children, d.p);
        fn_8005B9F8(root.p->children, e.p);
        fn_8005B9F8(root.p->children, f.p);
        fn_8005B9F8(root.p->children, b.p);
        fn_8005B9F8(root.p->children, g.p);
        fn_8005B9F8(root.p->children, h.p);
        root.p->set64(0x40, 1);
        fn_80112E94(args->parent, root.p);
        fn_80112E94(root.p, group.p);
        fn_80112E94(group.p, self);
        self->owner = group.p;
    } else {
        fn_80112E94(args->reuse, self);
        self->owner = args->reuse;
    }
    return 1;
}

struct Record {
    u8 pad0[8];
    u32 f8;
    u8 pad0C[0x28 - 0x0C];
    float f28;
    float f2C;
    u8 pad30[4];
};
struct Particle {
    u8 pad0[0x3C];
    Record* record;
    u8 pad40[0x4C - 0x40];
};

extern "C" void fn_1_203DB4(SmokeObj* self) {
    for (u32 i = 0; i < self->count; i++) {
        ((Particle*)self->particles)[i].record = &((Record*)self->records)[i];
        ((Record*)self->records)[i].f8 = AT(u32, 0x68);
        ((Record*)self->records)[i].f2C = lbl_1_rodata_17618;
        ((Record*)self->records)[i].f28 = lbl_1_rodata_17618;
    }
}

static inline void resetPointers(SmokeObj* self) {
    AT(u8*, 0x58) = (u8*)self + 0x5C;
    AT(u8*, 0x90) = (u8*)self + 0x94;
    AT(u8*, 0xD0) = (u8*)self + 0xC4;
    AT(u32, 0x7C) = 0;
}

#pragma opt_common_subs off
extern "C" void fn_1_203E28(SmokeObj* self, u8 flag) {
    if (!flag) {
        resetPointers(self);
        self->particles = 0;
    } else if (self->swapData) {
        // Retail reverses the whole block, then every word in it (some particle
        // words twice). Kept as is.
        u8* b = (u8*)self;
        swapBytes(b + 0x58, 0xA4);
        swapBytes(b + 0x5C, 4);
        swapBytes(b + 0x60, 4);
        swapBytes(b + 0x64, 4);
        swapBytes(b + 0x68, 4);
        swapBytes(b + 0x6C, 4);
        swapBytes(b + 0x70, 4);
        swapBytes(b + 0x74, 4);
        swapBytes(b + 0x78, 4);
        swapBytes(b + 0x80, 4);
        swapBytes(b + 0x84, 4);
        swapBytes(b + 0x88, 4);
        swapBytes(b + 0x94, 4);
        swapBytes(b + 0x98, 4);
        swapBytes(b + 0x9C, 4);
        swapBytes(b + 0xA0, 4);
        swapBytes(b + 0xA4, 4);
        swapBytes(b + 0xA8, 4);
        swapBytes(b + 0xAC, 4);
        swapBytes(b + 0xB0, 4);
        swapBytes(b + 0xB4, 4);
        swapBytes(b + 0xB8, 4);
        swapBytes(b + 0xBC, 4);
        swapBytes(b + 0xC0, 4);
        swapBytes(b + 0xC4, 4);
        swapBytes(b + 0xC8, 4);
        swapBytes(b + 0xCC, 4);
        swapBytes(b + 0xD4, 4);
        swapBytes(b + 0xD8, 4);
        swapBytes(b + 0xDC, 4);
        swapBytes(b + 0xE0, 4);
        swapBytes(b + 0xE4, 4);
        swapBytes(b + 0xE8, 4);
        swapBytes(b + 0xEC, 4);
        swapBytes(b + 0xF0, 4);
        swapBytes(b + 0xF4, 4);
        swapBytes(b + 0xF8, 4);
        for (u32 n = 0; n < self->count; n++) {
            swapBytes(self->particles + n * 0x4C + 0x0C, 4);
            swapBytes(self->particles + n * 0x4C + 0x10, 4);
            swapBytes(self->particles + n * 0x4C + 0x10, 4);
            swapBytes(self->particles + n * 0x4C + 0x18, 4);
            swapBytes(self->particles + n * 0x4C + 0x1C, 4);
            swapBytes(self->particles + n * 0x4C + 0x1C, 4);
            swapBytes(self->particles + n * 0x4C + 0x24, 4);
            swapBytes(self->particles + n * 0x4C + 0x28, 4);
            swapBytes(self->particles + n * 0x4C + 0x2C, 4);
            swapBytes(self->particles + n * 0x4C + 0x30, 4);
            swapBytes(self->particles + n * 0x4C + 0x34, 4);
            swapBytes(self->particles + n * 0x4C + 0x38, 4);
            swapBytes(self->particles + n * 0x4C + 0x40, 4);
            swapBytes(self->particles + n * 0x4C + 0x44, 4);
            swapBytes(self->particles + n * 0x4C + 0x44, 4);
        }
        resetPointers(self);
        self->records = self->owner->allocA8(self->recordCount);
        ((Node*)self)->update80();
        fn_1_205334(self);
        if (AT(u8, 0x8C) && self->bounds.p == 0) {
            NodeRef sphere(fn_800ACECC(fn_8005A8B4(self)));
            float life = AT(float, 0xF4) / AT(float, 0xF8) +
                         (AT(float, 0xF4) - AT(float, 0xEC)) / AT(float, 0xF0);
            float size = AT(float, 0x6C) > AT(float, 0x70) ? AT(float, 0x6C) : AT(float, 0x70);
            float speed = AT(float, 0xA4) > AT(float, 0xA8) ? AT(float, 0xA4) : AT(float, 0xA8);
            float radius = life * speed + size;
            sphere.p->x8 = AT(float, 0x5C);
            sphere.p->xC = AT(float, 0x60);
            sphere.p->x10 = AT(float, 0x64);
            sphere.p->x14 = radius > lbl_1_rodata_1761C ? radius : lbl_1_rodata_1761C;
            self->bounds = sphere;
        }
    } else {
        resetPointers(self);
    }
    AT(u32, 0x108) = lbl_1_bss_5BE1C % 3;
    lbl_1_bss_5BE1C = lbl_1_bss_5BE1C + 1;
    fn_8011CE18(self, flag);
    ((Node*)self)->set64(0x40, 1);
    if (lbl_1_bss_5BE18 == 0) lbl_1_bss_5BE18 = fn_1_202F24(fn_8005A8B4(self));
    NodeList* list = lbl_1_bss_5BE18;
    s32 n = list->count;
    if (n < list->capacity)
        list->count = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->data[n] = self;
}
#pragma opt_common_subs reset
