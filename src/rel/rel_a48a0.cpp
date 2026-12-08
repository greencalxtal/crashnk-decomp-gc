// REL unit .text 0xA48A0..0xA5260 (7 functions + the TU's static initializer
// __sinit_rel_a48a0_cpp at 0xA5230, from rel/float_statics.h),
// .ctors 0x280..0x284.
//
// A box-shaped trigger: a subclass of rel_a451c.cpp's Item (vtable
// lbl_1_data_10428) that owns a collision box (handle at +0x14). The box
// comes from the level's axis-aligned or oriented box lists, or from the
// bounds of a model part. Every frame it tests the position of each listed
// object against the box and updates that object's bit. Type, member and
// helper names are local placeholders: only offsets and vtable slots are
// verified from the retail code.
//
// vtable lbl_1_data_10428 (0x28 bytes of retail .data, not defined here):
//     +08 fn_1_A5150  +0C fn_1_A45C0  +10 fn_1_A4FC0  +14 fn_1_A45EC
//     +18 fn_1_A36F4  +1C fn_1_A4724  +20 fn_1_A4924  +24 fn_1_A51BC
//
// .rodata 0x14D70..0x14D80 (0.5f, 0.0f, 1e6f, -1e6f) belongs to this unit.
// .bss 0x24708..0x24720: 12 unreferenced bytes, then the three float statics
// (the initializer stores at +0xC).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// 12 bytes of .bss ahead of the float statics: nothing in .text references
// them, but retail's pool puts the floats at +0xC.
static unsigned long sUnknown[3];

#include "rel/float_statics.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

struct Group;
struct Source;
struct Collision;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    f32 X() const { return x; }
    f32 Y() const { return y; }
    f32 Z() const { return z; }
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    void set(double ax, double ay, double az) { x = ax; y = ay; z = az; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vec3 operator*(f32 s) const { Vec3 r; r.x = s * x; r.y = s * y; r.z = s * z; return r; }
    Vec3 operator+(const Vec3& o) const { Vec3 r; r.x = x + o.x; r.y = y + o.y; r.z = z + o.z; return r; }
    Vec3 operator-(const Vec3& o) const { Vec3 r; r.x = x - o.x; r.y = y - o.y; r.z = z - o.z; return r; }
};

struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    Vec4(const Vec4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4& operator=(const Vec4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    Vec4& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
} __attribute__((aligned(16)));

struct ItemBase {
    Allocator* allocator;   // 0x00
};

struct Item : ItemBase {
    virtual void release();             // +0x08
    virtual void v1(void* arg);         // +0x0C
    virtual void update();              // +0x10
    virtual void setEnabled(u8 flag);   // +0x14
    virtual void v4();                  // +0x18
    virtual void v5(void* object);      // +0x1C
    virtual void load(const char* name); // +0x20
    Group* group;           // 0x08
    u8 enabled;             // 0x0C
    u32 mask;               // 0x10
};

struct BoxItem : Item {
    Collision* collision;   // 0x14
};

struct Object {
    u8 pad0[8];
    u8 type;                // 0x08
    u8 pad9[7];
    Vec3 pos;               // 0x10
    u8 pad1C[0x1C];
    u32 flags;              // 0x38
    Vec3 getPos2() const { Vec3 r(pos); return r; }
};

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    Object* object;         // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* list;
    NodeRef cur;
    ListIt() : list(0), cur(0) {}
};

struct Iterator : ListIt {
    u32 mask;               // 0x08
    u8 type;                // 0x0C

    Iterator() : mask(0xFFFFFFFF), type(0xFF) {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Object* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

// level box shapes
struct Box {
    u8 pad0[8];
    const char* name;       // 0x08
    Vec3 pos;               // 0x0C
    Vec3 size;              // 0x18
};

struct OrientedBox {
    u8 pad0[8];
    const char* name;       // 0x08
    Vec3 axis;              // 0x0C
    f32 angle;              // 0x18
    Vec3 center;            // 0x1C
    Vec3 size;              // 0x28
};

struct BoxArray {
    u8 pad0[8];
    s32 count;              // 0x08
    u8 padC[4];
    Box** items;            // 0x10
    Box* get(s32 i) const { return items[i]; }
};

struct OrientedBoxArray {
    u8 pad0[8];
    s32 count;              // 0x08
    u8 padC[4];
    OrientedBox** items;    // 0x10
    OrientedBox* get(s32 i) const { return items[i]; }
};

struct Level {
    u8 pad0[8];
    OrientedBoxArray* orientedBoxes;  // 0x08
    u8 padC[4];
    BoxArray* boxes;                  // 0x10
};

struct Mesh {
    u8 pad0[0x14];
    u32 vertCount;          // 0x14
};

struct Part {
    u8 pad0[0x14];
    s32 type;               // 0x14
    u8 pad18[0x1E0 - 0x18];
    Mesh* mesh;             // 0x1E0
};

// parts of type 4 and 0x400 carry a mesh
struct MeshPart : Part {};

struct Model {
    u8 pad0[0x18];
    signed char flag : 1; signed char other : 7;
    u8 pad19[0x28C - 0x19];
    s32 partCount;          // 0x28C
    Part** parts;           // 0x290
};

extern "C" double cos(double);
extern "C" double sin(double);

struct Quat {
    f32 w;
    Vec4 v;
    Quat(Vec4 axis, f32 angle) {
        w = cos(0.5f * angle);
        v = axis;
        v *= sin(0.5f * angle);
    }
};

extern "C" Level* lbl_1_bss_4A268;
extern "C" void* lbl_1_bss_B130;
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_data_10428[10];

extern "C" void fn_80006E00(void* ptr);
extern "C" void fn_1_A4550(Item* self, Allocator* allocator, Group* group);
extern "C" Item* fn_1_A4578(Item* self, short flags);
extern "C" void fn_1_A47C8(Item* self, Object* object, u8 flag);
extern "C" void fn_1_179B38(Source* src, s32 line, s32 column, char* out, s32 size);
extern "C" Iterator fn_1_2D79C(void* manager, s32 a, u8 b);
extern "C" int fn_8003D81C(const char* a, const char* b);
extern "C" Collision* fn_1_13A638(Allocator* allocator, const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d, s32 e);
extern "C" void fn_1_13A6D8(Collision* collision);
extern "C" u8 fn_1_13AD88(Collision* collision, Vec3* point);
extern "C" Vec4 fn_1_17E3C(Quat* q, Vec4* v);
extern "C" void fn_1_17D24(Quat* q, Vec4* v);
extern "C" s32 fn_1_231290(void* a, void* b);
extern "C" Model* fn_1_23147C(void* a, void* b, s32 index);
extern "C" const char* fn_1_231510(void* a, Model* model);
extern "C" void fn_1_23188C(void* a, Model* model);
extern "C" Vec4 fn_1_28AC68(Part* part, u32 index);

extern "C" u8 fn_1_A4970(BoxItem* self, const char* name);
extern "C" u8 fn_1_A4D38(BoxItem* self, const char* name);

extern "C" BoxItem* fn_1_A48A0(BoxItem* self, Allocator* allocator, Group* group, Source* src, s32 line) {
    char buf[256];
    fn_1_A4550(self, allocator, group);
    *(void**)((u8*)self + 4) = lbl_1_data_10428;
    self->collision = 0;
    fn_1_179B38(src, line, 2, buf, 256);
    self->load(buf);
    return self;
}

extern "C" void fn_1_A4924(BoxItem* self, const char* name) {
    if (!fn_1_A4970(self, name)) {
        fn_1_A4D38(self, name);
    }
}

extern "C" u8 fn_1_A4970(BoxItem* self, const char* name) {
    Box* box;
    OrientedBox* obox;
    Level* level = lbl_1_bss_4A268;
    if (level == 0) {
        return 0;
    }
    for (s32 i = 0; i < level->boxes->count; i++) {
        box = level->boxes->get(i);
        if (fn_8003D81C(box->name, name) == 0) {
            Vec3 min = box->pos;
            min -= box->size * 0.5f;
            Vec3 max = min + box->size;
            Vec3 a(min.x, min.y, min.z);
            Vec3 b(max.x, min.y, min.z);
            Vec3 c(min.x, max.y, min.z);
            Vec3 d(min.x, min.y, max.z);
            self->collision = fn_1_13A638(self->allocator, a, b, c, d, 0);
            return 1;
        }
    }
    for (s32 i = 0; i < level->orientedBoxes->count; i++) {
        obox = level->orientedBoxes->get(i);
        if (fn_8003D81C(obox->name, name) == 0) {
            Vec3 base = obox->center;
            // accessors, not members: retail's float register order needs them
            Vec4 size(obox->size.X(), obox->size.Y(), obox->size.Z());
            Quat q(Vec4(obox->axis.X(), obox->axis.Y(), obox->axis.Z()), obox->angle);
            Vec4 r = fn_1_17E3C(&q, &size);
            Vec3 half(r.x * 0.5f, r.y * 0.5f, r.z * 0.5f);
            base = base - half;
            Vec4 ex(size.x, 0.0f, 0.0f);
            Vec4 ey(0.0f, size.y, 0.0f);
            Vec4 ez(0.0f, 0.0f, size.z);
            fn_1_17D24(&q, &ex);
            fn_1_17D24(&q, &ey);
            fn_1_17D24(&q, &ez);
            self->collision = fn_1_13A638(self->allocator, Vec3(base.x, base.y, base.z),
                                          Vec3(base.x + ex.x, base.y + ex.y, base.z + ex.z),
                                          Vec3(base.x + ey.x, base.y + ey.y, base.z + ey.z),
                                          Vec3(base.x + ez.x, base.y + ez.y, base.z + ez.z), 0);
            return 1;
        }
    }
    return 0;
}

// The retail register allocation depends on the shape used here: every local
// declared up front in this order, a cast to a part subclass, and the vertex
// read through a Vec3 reference.
extern "C" u8 fn_1_A4D38(BoxItem* self, const char* name) {
    void* scene = lbl_1_bss_60E68;
    void* list = *(void**)((u8*)lbl_1_bss_B130 + 8);
    Part* p;
    Mesh* mesh;
    u32 k;
    s32 j;
    s32 i;
    Model* model;
    for (i = 0; i < fn_1_231290(scene, list); i++) {
        model = fn_1_23147C(scene, list, i);
        if (fn_8003D81C(fn_1_231510(scene, model), name) == 0) {
            for (j = 0; j < model->partCount; j++) {
                p = model->parts[j];
                if (p->type == 0x400 || p->type == 4) {
                    MeshPart* part = (MeshPart*)p;
                    mesh = part->mesh;
                    if (model->flag) {
                        f32 minX, maxX, minY, maxY, minZ, maxZ;
                        minX = minY = minZ = 1000000.0f;
                        maxX = maxY = maxZ = -1000000.0f;
                        for (k = 0; k < mesh->vertCount; k++) {
                            Vec4 v = fn_1_28AC68(part, k);
                            // the reference keeps v in memory, as in retail
                            const Vec3& vert = *(const Vec3*)&v;
                            if (vert.x < minX) minX = vert.x;
                            if (vert.y < minY) minY = vert.y;
                            if (vert.z < minZ) minZ = vert.z;
                            if (vert.x > maxX) maxX = vert.x;
                            if (vert.y > maxY) maxY = vert.y;
                            if (vert.z > maxZ) maxZ = vert.z;
                        }
                        Vec3 a(minX, minY, minZ);
                        Vec3 b(maxX, minY, minZ);
                        Vec3 c(minX, maxY, minZ);
                        Vec3 d(minX, minY, maxZ);
                        self->collision = fn_1_13A638(self->allocator, a, b, c, d, 0);
                        fn_1_23188C(lbl_1_bss_60E68, model);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

extern "C" void fn_1_A4FC0(BoxItem* self) {
    Iterator it;
    Vec3 p;
    if (self->enabled && self->collision) {
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Object* object = it.cur.node->object;
            // a named-return accessor bound to a reference and a set() taking
            // doubles: retail keeps two copies of pos and an frsp'd third
            const Vec3& pos = object->getPos2();
            p.set(pos.x, pos.y, pos.z);
            fn_1_A47C8(self, object, fn_1_13AD88(self->collision, &p));
            it.next(mask, type);
        }
    }
}

static inline void Destroy(BoxItem* self) {
    *(void**)((u8*)self + 4) = lbl_1_data_10428;
    if (self->collision != 0) {
        fn_1_13A6D8(self->collision);
    }
    fn_1_A4578(self, 0);
}

extern "C" void fn_1_A5150(BoxItem* self) {
    if (self != 0) {
        Destroy(self);
    }
    self->allocator->free(self);
}

extern "C" BoxItem* fn_1_A51BC(BoxItem* self, short flags) {
    if (self != 0) {
        Destroy(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
