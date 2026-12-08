// REL unit .text 0xA5260..0xA5B54 (7 functions + the TU's static initializer
// __sinit_rel_a5260_cpp at 0xA5B24, from rel/float_statics.h),
// .ctors 0x284..0x288, .bss 0x24AF8..0x24B04.
//
// A trigger volume: a subclass of rel_a451c.cpp's Item (vtable
// lbl_1_data_10450) with a box collision (handle at +0x30). It attaches a
// reference-counted scene node to a named object, follows that node's matrix
// and, once the node has been still for more than 10 frames, updates the bit
// of each listed object inside the volume. It can also post an event (type 14)
// once. Type, member and helper names are local placeholders: only offsets
// and vtable slots are verified from the retail code.
//
// vtable lbl_1_data_10450 (0x28 bytes of retail .data, not defined here):
//     +08 fn_1_A5AE0  +0C fn_1_A45C0  +10 fn_1_A54D0  +14 fn_1_A45EC
//     +18 fn_1_A5B18  +1C fn_1_A4724  +20 fn_1_A5884  +24 fn_1_A53C4
//
// .rodata 0x14D80..0x14D88 (0.5f and 4 bytes of padding) belongs to this unit.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    void set(double ax, double ay, double az) { x = ax; y = ay; z = az; }
};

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
    virtual ~Item();                    // +0x24
    Group* group;           // 0x08
    u8 enabled;             // 0x0C
    u32 mask;               // 0x10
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


struct Matrix {
    f32 m[4][4];
};

struct Shape {
    virtual void v0();
};

struct RefNode {
    // vtable at +0
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void setMatrix(const Matrix* m);   // +0x88
    u32 refs;               // 0x04
};

extern "C" void fn_800590E4(RefNode* node);
extern "C" RefNode* fn_80130544(void* x);

struct RefPtr {
    RefNode* ptr;
    ~RefPtr() { Release(); }
    void Release() {
        RefNode* p = ptr;
        if (p != 0) {
            p->refs--;
            if ((p->refs & 0x7FFFFF) == 0) {
                fn_800590E4(p);
            }
        }
    }
    void Init(RefNode* p) { ptr = p; if (ptr != 0) ptr->refs++; }
    void Reset() { Release(); ptr = 0; }
    void Create(void* x) { Release(); ptr = fn_80130544(x); }
};

struct Collision2;

struct TriggerItem : Item {
    u8 pending;             // 0x14
    u8 once;                // 0x15
    u8 fire;                // 0x16
    s32 id;                 // 0x18
    s32 sub;                // 0x1C
    s32 bufCount;           // 0x20
    void* buf;              // 0x24
    RefPtr node;            // 0x28
    u32 stillCount;         // 0x2C
    Collision2* collision;  // 0x30
    virtual ~TriggerItem();
};

extern "C" void* lbl_1_data_1D70[];
extern "C" void* lbl_1_data_1D54[];
extern "C" void* lbl_1_data_3790[];

struct EventBase {
    Allocator* allocator;
    void* vtable;
    unsigned short type;
    EventBase(Allocator* a, unsigned short t) : allocator(a) { vtable = lbl_1_data_1D70; type = t; }
};

struct EventMid : EventBase {
    EventMid(Allocator* a, unsigned short t) : EventBase(a, t) { vtable = lbl_1_data_1D54; }
};

struct TriggerEvent : EventMid {
    s32 id;
    s32 unk10;
    s32 unk14;
    TriggerEvent(Allocator* a, s32 i) : EventMid(a, 14) { vtable = lbl_1_data_3790; id = i; unk10 = 0; unk14 = -1; }
    void* operator new(unsigned long size, Allocator* a) { return a->alloc(size); }
};

// The box types of fn_1_A5884. Retail's register allocation needs set() to
// take references and the copies to go through the accessors.
struct V3 {
    f32 x, y, z;
    f32 X() const { return x; }
    f32 Y() const { return y; }
    f32 Z() const { return z; }
    void set(const f32& ax, const f32& ay, const f32& az) { x = ax; y = ay; z = az; }
    V3& operator=(const V3& v) { set(v.X(), v.Y(), v.Z()); return *this; }
    V3& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    V3& operator+=(const V3& o) { x += o.x; y += o.y; z += o.z; return *this; }
};

struct Box2 {
    u8 pad0[8];
    const char* name;       // 0x08
    V3 pos;                 // 0x0C
    V3 size;                // 0x18
};

struct Quat4 {
    f32 x, y, z, w;
    f32 X() const { return x; }
    f32 Y() const { return y; }
    f32 Z() const { return z; }
    f32 W() const { return w; }
    void set(const f32& ax, const f32& ay, const f32& az, const f32& aw) { x = ax; y = ay; z = az; w = aw; }
};

struct RotBox {
    u8 pad0[8];
    const char* name;       // 0x08
    Quat4 rot;              // 0x0C
    V3 pos;                 // 0x1C
    V3 size;                // 0x28
};

struct BoxArray {
    u8 pad0[8];
    s32 count;              // 0x08
    u8 padC[4];
    Box2** items;          // 0x10
    Box2* get(s32 i) const { return items[i]; }
};

struct RotBoxArray {
    u8 pad0[8];
    s32 count;              // 0x08
    u8 padC[4];
    RotBox** items;        // 0x10
    RotBox* get(s32 i) const { return items[i]; }
};

struct Level {
    u8 pad0[0xC];
    RotBoxArray* rotBoxes;  // 0x0C
    BoxArray* boxes;        // 0x10
};

struct Global730 {
    u8 pad0[0x60];
    void* unk60;
};

struct Global84C0 {
    u8 pad0[0x78];
    u8 unk78;
};

struct Global80242144 {
    u8 pad0[8];
    s32 matrixOffset;
};

extern "C" Level* lbl_1_bss_4A268;
extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_bss_2B3D4;
extern "C" Global730* lbl_1_bss_730;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_48F78;
extern "C" void* lbl_802408D8;
extern "C" Global80242144* lbl_80242144;
extern "C" Matrix lbl_80239A30;
extern "C" void* lbl_1_data_10450[10];

extern "C" void fn_80006E00(void* ptr);
extern "C" void fn_1_A4550(Item* self, Allocator* allocator, Group* group);
extern "C" Item* fn_1_A4578(Item* self, short flags);
extern "C" void fn_1_A47C8(Item* self, Object* object, u8 flag);
extern "C" void fn_1_179B38(Source* src, s32 line, s32 column, char* out, s32 size);
extern "C" s32 fn_1_179780(Source* src, s32 line, s32 column);
extern "C" u8 fn_1_179E94(Source* src, s32 line, s32 column);
extern "C" Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
extern "C" int fn_8003D81C(const char* a, const char* b);
extern "C" s32 fn_1_AAAC0(void* a, const char* name);
extern "C" void* fn_1_AAB3C(void* a, s32 id);
extern "C" Shape* fn_1_6C3DC(void* a, s32 sub);
extern "C" u8 fn_8005A5AC(Shape* s, void* type);
extern "C" void fn_80112E94(Shape* s, RefNode* node);
extern "C" Global84C0* fn_1_258D0(void* a);
extern "C" void fn_1_1698D0(void* a, EventBase* e);
extern "C" void fn_800A6E3C(Matrix* dst, const Matrix* src);
extern "C" u8 fn_800A69EC(const Matrix* a, const Matrix* b);
extern "C" void fn_800A66FC(Matrix* m);
extern "C" void fn_800A6EE0(Matrix* m, const V3* t);
extern "C" void fn_800A76F8(Matrix* m, const Quat4* q);
extern "C" Collision2* fn_1_13B0B0(Allocator* a, Matrix* m, f32 x0, f32 x1, f32 y0, f32 y1, f32 z0, f32 z1);
extern "C" void fn_1_13B158(Collision2* c);
extern "C" void fn_1_13B1BC(Collision2* c, Matrix* m);
extern "C" u8 fn_1_13B1E0(Collision2* c, Vec3* p);

extern "C" void fn_1_A5860(TriggerItem* self, Matrix* m);

static inline Shape* CastShape(Shape* s) {
    if (s != 0 && fn_8005A5AC(s, lbl_802408D8)) {
        return s;
    }
    return 0;
}

extern "C" TriggerItem* fn_1_A5260(TriggerItem* self, Allocator* allocator, Group* group, Source* src, s32 line) {
    char shape[256];
    char name[256];
    fn_1_A4550(self, allocator, group);
    *(void**)((u8*)self + 4) = lbl_1_data_10450;
    self->pending = 0;
    self->once = 0;
    self->fire = 0;
    self->id = -1;
    self->sub = -1;
    self->bufCount = 0;
    self->buf = 0;
    self->node.Init(0);
    self->stillCount = 0;
    self->collision = 0;
    fn_1_179B38(src, line, 2, shape, 256);
    self->load(shape);
    self->once = fn_1_179780(src, line, 3) != 0;
    fn_1_179B38(src, line, 4, name, 256);
    self->id = fn_1_AAAC0(lbl_1_bss_2B3D4, name);
    if (self->id == -1) {
        return self;
    }
    self->sub = !fn_1_179E94(src, line, 5) ? fn_1_179780(src, line, 5) : 0;
    self->pending = 1;
    return self;
}

extern "C" TriggerItem* fn_1_A53C4(TriggerItem* self, short flags) {
    if (self != 0) {
        *(void**)((u8*)self + 4) = lbl_1_data_10450;
        self->node.Reset();
        if (self->bufCount > 0) {
            self->allocator->free(self->buf);
            self->buf = 0;
            self->bufCount = 0;
        }
        if (self->collision != 0) {
            fn_1_13B158(self->collision);
            self->collision = 0;
        }
        self->node.~RefPtr();
        fn_1_A4578(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A54D0(TriggerItem* self) {
    if (self->enabled && self->collision) {
        if (self->pending) {
            self->pending = 0;
            Shape* shape = CastShape(fn_1_6C3DC(fn_1_AAB3C(lbl_1_bss_2B3D4, self->id), self->sub));
            if (shape != 0) {
                self->node.Create(lbl_1_bss_730->unk60);
                self->node.ptr->setMatrix(&lbl_80239A30);
                fn_80112E94(shape, self->node.ptr);
            }
            self->fire = self->once;
        }
        if (self->fire) {
            if (fn_1_258D0(lbl_1_bss_84C0)->unk78) {
                self->fire = 0;
                Allocator* allocator = self->allocator;
                s32 id = self->id;
                fn_1_1698D0(lbl_1_bss_48F78, new (allocator) TriggerEvent(allocator, id));
            }
        }
        if (self->node.ptr != 0) {
            Matrix m2;
            Matrix m1;
            fn_800A6E3C(&m1, (Matrix*)((u8*)self->node.ptr + lbl_80242144->matrixOffset));
            fn_800A6E3C(&m2, &m1);
            if (fn_800A69EC(&m2, &lbl_80239A30)) {
                self->stillCount++;
            } else {
                fn_1_A5860(self, &m2);
                if (self->stillCount > 10) {
                    Iterator it;
                    it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
                    u8 type = it.type;
                    u32 mask = it.mask;
                    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
                        Object* object = it.cur.node->object;
                        Vec3 p;
                        const Vec3& pos = object->getPos2();
                        p.set(pos.x, pos.y, pos.z);
                        fn_1_A47C8(self, object, fn_1_13B1E0(self->collision, &p));
                        it.next(mask, type);
                    }
                }
                self->stillCount++;
            }
        }
    }
}

extern "C" void fn_1_A5860(TriggerItem* self, Matrix* m) {
    fn_1_13B1BC(self->collision, m);
}

// center and half-extent from a box's corner and size
static inline void CenterExtent(V3& center, V3& extent) {
    extent *= 0.5f;
    center += extent;
}

// The retail code depends on the shape used here: separate locals declared in
// this order (their stack order), the compound operators behind an inline
// helper, and the extent read back through a Vec3 reference, which keeps it
// in memory.
extern "C" u8 fn_1_A5884(TriggerItem* self, const char* name) {
    Box2* box;
    RotBox* rbox;
    Level* level = lbl_1_bss_4A268;
    if (level == 0) {
        return 0;
    }
    for (s32 i = 0; i < level->boxes->count; i++) {
        box = level->boxes->get(i);
        if (fn_8003D81C(box->name, name) == 0) {
            Matrix m;
            V3 center;
            V3 size;
            center = box->pos;
            size = box->size;
            CenterExtent(center, size);
            fn_800A66FC(&m);
            fn_800A6EE0(&m, &center);
            const Vec3& e = *(const Vec3*)&size;
            self->collision = fn_1_13B0B0(self->allocator, &m, -e.x, e.x, -e.y, e.y, -e.z, e.z);
            return 1;
        }
    }
    for (s32 i = 0; i < level->rotBoxes->count; i++) {
        rbox = level->rotBoxes->get(i);
        if (fn_8003D81C(rbox->name, name) == 0) {
            Matrix m;
            V3 center;
            Quat4 rot;
            V3 size;
            center = rbox->pos;
            rot.set(rbox->rot.X(), rbox->rot.Y(), rbox->rot.Z(), rbox->rot.W());
            size = rbox->size;
            CenterExtent(center, size);
            fn_800A66FC(&m);
            fn_800A6EE0(&m, &center);
            fn_800A76F8(&m, &rot);
            const Vec3& e = *(const Vec3*)&size;
            self->collision = fn_1_13B0B0(self->allocator, &m, -e.x, e.x, -e.y, e.y, -e.z, e.z);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_1_A5AE0(TriggerItem* self) {
    delete self;
}

extern "C" void fn_1_A5B18(TriggerItem* self) {
    self->stillCount = 0;
}
