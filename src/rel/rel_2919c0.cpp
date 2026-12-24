// REL unit .text 0x2919C0..0x292030 (Havok physics: body shape factory).
//
// fn_1_2919C0 builds the collision shape a def describes, appends it to the
// body's shape vector at +0x288 and refreshes the body's mass data
// (fn_1_290C98 with 0 for a massless shape, fn_1_292F50 otherwise). Placed
// shapes are moved by -centre of mass (+0x2A0) first. Names are local
// placeholders: only offsets, call targets and constants come from retail.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

// Packed 3x3 rotation and translation, 12 floats; 0x40 bytes with its padding.
struct Transform {
    f32 rot[9];  // 0x00
    Vec3 pos;    // 0x24
    f32 pad[4];  // 0x30, never read or written

    Transform() {}
    Transform(const f32* rows, const Vec3& t) {
        rot[0] = rows[0];
        rot[1] = rows[1];
        rot[2] = rows[2];
        rot[3] = rows[4];
        rot[4] = rows[5];
        rot[5] = rows[6];
        rot[6] = rows[8];
        rot[7] = rows[9];
        rot[8] = rows[10];
        pos.x = t.x;
        pos.y = t.y;
        pos.z = t.z;
    }
    Transform(const Transform& o) {
        f32 r0 = o.rot[0], r1 = o.rot[1], r2 = o.rot[2];
        f32 r3 = o.rot[3], r4 = o.rot[4], r5 = o.rot[5];
        f32 r6 = o.rot[6], r7 = o.rot[7], r8 = o.rot[8];
        f32 x = o.pos.x, y = o.pos.y, z = o.pos.z;
        rot[0] = r0;
        rot[1] = r1;
        rot[2] = r2;
        rot[3] = r3;
        rot[4] = r4;
        rot[5] = r5;
        rot[6] = r6;
        rot[7] = r7;
        rot[8] = r8;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
} __attribute__((aligned(16)));

struct Block30 {
    u32 w[12];
};

struct Quad {
    f32 x, y, z, w;
};

struct Shape {
    void* vt;         // 0x000
    u32 size;         // 0x004
    u8 pad008[0xE8];  // 0x008
    Block30 fF0;      // 0x0F0
    Quad f120;        // 0x120
    f32 f130;         // 0x130
    f32 mass;         // 0x134
    u8 pad138[0xA8];  // 0x138
    u32 f1E0;         // 0x1E0
    u8 f1E4;          // 0x1E4
};

struct ShapeVec {
    void* alloc;   // 0x0
    u32 count;     // 0x4
    Shape** data;  // 0x8
};

struct Body {
    u8 pad000[0x288];
    ShapeVec shapes;  // 0x288
    u8 pad294[0xC];
    Vec3 com;         // 0x2A0
};

enum ShapeType { SHAPE_GEOMETRY, SHAPE_SPHERE, SHAPE_TYPE2, SHAPE_PLANE, SHAPE_TYPE4 };

struct ShapeDef {
    s32 type;  // 0x00
};

struct GeometryDef : ShapeDef {
    void* geometry;   // 0x04
    u8 pad08[8];
    Transform xform;  // 0x10
    f32 mass;         // 0x50
    u8 flag;          // 0x54
};

struct SphereDef : ShapeDef {
    f32 radius;       // 0x04
    u8 pad08[8];
    Transform xform;  // 0x10
    f32 mass;         // 0x50
};

struct Type2Def : ShapeDef {
    u32 f04;          // 0x04
    u8 pad08[8];
    Transform xform;  // 0x10
    u8 flag;          // 0x50
};

struct PlaneDef : ShapeDef {
    u8 pad04[0xC];
    Quad normal;  // 0x10
    f32 dist;     // 0x20
};

struct Type4Def : ShapeDef {
    u8 pad04[0xC];
    Quad f10;         // 0x10
    Block30 f20;      // 0x20
    f32 mass;         // 0x50
    f32 f54;          // 0x54
    u8 pad58[8];
    Transform xform;  // 0x60
    u32 fA0;          // 0xA0
};

extern "C" {
extern const f32 lbl_1_rodata_1B060;  // 0.0f
extern f32 lbl_1_bss_68BC0[12];       // identity rotation, 3 rows of 4
extern Vec3 lbl_1_bss_68C50;          // origin
extern f32 lbl_1_bss_68C70[];         // identity quaternion
extern char lbl_1_data_366E8[];
extern char lbl_1_data_36900[];

void* fn_1_236D64(int size, int align);
void fn_1_23A1C8(void* vec, void* pos, u32 n, Shape** value);
void* fn_1_28A8A4(void* self, void* body, void* geometry, void* xform, s32 type, f32 mass);
void* fn_1_28DEE0(void* self, void* body, void* normal, f32 dist);
void* fn_1_28EB44(void* self, s32 type, void* body, const void* xform, f32 mass);
void fn_1_28ED14(void* self, void* xform);
void fn_1_290C98(void* body, f32 mass);
void fn_1_292F50(void* body);
void* fn_1_294EB4(void* self, void* body, void* xform, f32 radius, f32 mass);
void fn_1_2F1F24(void* out, void* a, void* b);
void fn_1_2F2114(void* rot, void* quat);

Shape* fn_1_2919C0(Body* body, ShapeDef* def);
}

static inline Shape* allocShape(u32 size) {
    Shape* s = (Shape*)fn_1_236D64(size, 8);
    s->size = size;
    return s;
}

struct Type2Shape : Shape {
    u8 pad1E8[8];

    static void* operator new(u32 size) { return allocShape(size); }
    Type2Shape(Body* body, u32 f04, const Transform& xform) {
        fn_1_28EB44(this, 0x100, body, &xform, lbl_1_rodata_1B060);
        vt = lbl_1_data_366E8;
        f1E0 = f04;
        f1E4 = 0;
    }
};

struct Type4Shape : Shape {
    u8 pad1E8[8];

    static void* operator new(u32 size) { return allocShape(size); }
    Type4Shape(Body* body, const Transform& xform, const Type4Def* d) {
        fn_1_28EB44(this, 0x2000, body, &xform, d->mass);
        vt = lbl_1_data_36900;
        f1E0 = d->fA0;
        f120 = d->f10;
        fF0 = d->f20;
        f130 = d->f54;
    }
};

static inline void addShape(Body* body, Shape** s) {
    fn_1_23A1C8(&body->shapes, body->shapes.data + body->shapes.count, 1, s);
}

static inline void refreshMass(Body* body, f32 mass) {
    if (lbl_1_rodata_1B060 == mass) {
        fn_1_290C98(body, lbl_1_rodata_1B060);
    } else {
        fn_1_292F50(body);
    }
}

// The def's transform relative to the body's centre of mass.
static inline Transform toBody(Body* body, Transform* xform) {
    Vec3 pos;
    pos.x = -body->com.x;
    pos.y = -body->com.y;
    pos.z = -body->com.z;
    Transform a;
    fn_1_2F2114(&a, lbl_1_bss_68C70);
    a.pos = pos;
    Transform out;
    fn_1_2F1F24(&out, &a, xform);
    return out;
}

extern "C" Shape* fn_1_2919C0(Body* body, ShapeDef* def) {
    switch (def->type) {
    case SHAPE_GEOMETRY: {
        GeometryDef* d = (GeometryDef*)def;
        s32 type = 4;
        if (d->flag) {
            type = 0x400;
        }
        Transform xform = toBody(body, &d->xform);
        Shape* s = allocShape(0x200);
        if (s) {
            fn_1_28A8A4(s, body, d->geometry, &xform, type, d->mass);
        }
        Shape* item = s;
        addShape(body, &item);
        refreshMass(body, d->mass);
        return item;
    }
    case SHAPE_SPHERE: {
        SphereDef* d = (SphereDef*)def;
        Transform xform = toBody(body, &d->xform);
        Shape* s = allocShape(0x1F0);
        if (s) {
            fn_1_294EB4(s, body, &xform, d->radius, d->mass);
        }
        Shape* item = s;
        addShape(body, &item);
        refreshMass(body, d->mass);
        fn_1_292F50(body);
        return item;
    }
    case SHAPE_TYPE2: {
        Type2Def* d = (Type2Def*)def;
        fn_1_290C98(body, lbl_1_rodata_1B060);
        Shape* item = new Type2Shape(body, d->f04, Transform(lbl_1_bss_68BC0, lbl_1_bss_68C50));
        fn_1_28ED14(item, &d->xform);
        item->f1E4 = d->flag;
        addShape(body, &item);
        return item;
    }
    case SHAPE_PLANE: {
        PlaneDef* d = (PlaneDef*)def;
        Shape* s = allocShape(0x200);
        if (s) {
            fn_1_28DEE0(s, body, &d->normal, d->dist);
        }
        Shape* item = s;
        addShape(body, &item);
        fn_1_290C98(body, lbl_1_rodata_1B060);
        return item;
    }
    case SHAPE_TYPE4: {
        Type4Def* d = (Type4Def*)def;
        Transform xform = toBody(body, &d->xform);
        Shape* item = new Type4Shape(body, xform, d);
        addShape(body, &item);
        refreshMass(body, item->mass);
        return item;
    }
    }
    return 0;
}
