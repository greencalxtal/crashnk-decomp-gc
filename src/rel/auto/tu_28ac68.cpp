// main_rel unit .text 0x28AC68-0x28C830
// Havok triangle-mesh collidable: vertex accessors, triangle normal, lazy
// creation of the acceleration structures (mesh +0x1E4..+0x1F4) and the
// shape cast / ray cast of a collector against the mesh, with its helpers.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

// Cast query built by fn_1_28C830 (+0x10 start, +0x20 end, +0x30 length,
// +0x40 direction, +0x50/+0x60 bounds, +0x70 word).
struct Query {
    char* vtable;
    u8 pad4[0xC];
    Vec4 start;     // 0x10
    Vec4 end;       // 0x20
    f32 length;     // 0x30
    u8 pad34[0xC];
    Vec4 dir;       // 0x40
    Vec4 min;       // 0x50
    Vec4 max;       // 0x60
    u32 word70;     // 0x70
};

struct HitRecord {
    char* vtable;
    u32 pad4;
    f32 fraction;   // 0x08
    u32 padC;
    Vec4 normal;    // 0x10
    char* body;     // 0x20
    f32 value;      // 0x24
    s32 key;        // 0x28
};

struct CastShape {
    u8 pad0[0x10];
    Vec4 start;     // 0x10
    Vec4 end;       // 0x20
    f32 length;     // 0x30
    u8 pad34[0xC];
    Vec4 dir;       // 0x40
};

struct Collector {
    virtual void v08();
    virtual u8 addHit(HitRecord* hit);
    u8 pad4[0x3C];
    f32 maxLength;  // 0x40
    u8 pad44[0x3C];
    s32 castType;   // 0x80
    u8 pad84[0xC];
    CastShape shape; // 0x90
    u8 padE0[0x30];
    u8 stopAtFirst; // 0x110
};

// hkArray of triangle pointers.
struct TriList {
    u32 cap;
    s32 count;
    u16** data;
};

struct MoppKey {
    u32 key;
    u32 extra;
};

struct KeyArray {
    MoppKey* data;
    s32 count;
    u32 cap;        // top bit: data is the in-place buffer
    MoppKey buf[128];
};

struct RayHit {
    s32 key;
    f32 fraction;
    u32 pad8[2];
    Vec4 pos;
    Vec4 normal;
};

struct RayVM {
    u8 pad[0x60];
} __attribute__((aligned(16)));

struct AabbQuery {
    u8 pad[0x30];
} __attribute__((aligned(16)));

struct Mat {
    u8 pad[0x40];
} __attribute__((aligned(16)));

extern f32 __float_nan;
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_33DF8[];
extern char lbl_1_data_33E14[];

extern "C" {
void fn_1_2334E8(void* arg0);
void fn_1_2493F0(void);
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
void fn_1_236F64(void* p, u32 size, int n);
void* fn_1_264330(void);
void* fn_1_2643F0(void* a, void* mesh);
void fn_1_264544(void* a, void* mesh);
void* fn_1_264928(void* a, void* mesh);
void fn_1_264A80(void* a, void* mesh);
void* fn_1_264BF0(void* a, void* mesh);
void fn_1_264D48(void* a, void* mesh);
void* fn_1_264ED0(void* a, void* mesh);
void fn_1_2650A0(void* a, void* mesh);
void* fn_1_265268(void* a, void* mesh);
void fn_1_2653EC(void* a, void* mesh);
void fn_1_267268(void* list, int minus1);
void fn_1_26E990(void* dst, void* src);
u8 fn_1_284468(void* tree, void* query, TriList* out, void* node);
void* fn_1_288638(void* p);
u8 fn_1_28D280(void* tree, void* query, TriList* out);
void* fn_1_28C830(void* out, void* shape, void* transform);
void fn_1_28C96C(void* tri, void* out, void* verts);
void fn_1_28EE64(void* self);
u8 fn_1_2AD1E0(void* vm, void* mesh, void* code, const Vec4* start, const Vec4* end, void* out);
void fn_1_2AFAD4(void* query, const void* code, const f32* min, const f32* max, void* hits,
                 f32 tolerance);
u32 fn_1_2EDC64(void* mesh, void* point, void* dir, u32 flag);
void fn_1_2F1884(void* out, void* src);
void fn_1_2F1D44(void* out, void* transform, void* vec);
void fn_1_2F1DAC(void* out, void* transform, void* point);
f32 fn_1_38098(f32* v);

void fn_1_28AC68(Vec4* out, char* self, s32 index);
void fn_1_28ACCC(Vec4* out, char* self, s32 tri);
void fn_1_28AF00(Vec4* out, char* self, s32 index);
u32 fn_1_28AF40(char* self, Vec4* point);
void fn_1_28AFDC(char* self);
void fn_1_28B02C(char* self);
void fn_1_28B07C(char* self);
void fn_1_28B0CC(char* self);
void fn_1_28B11C(char* self);
u8 fn_1_28B16C(char* self, Collector* collector);
u8 fn_1_28BF98(Query* query, Vec4* verts, u16* tri, f32* fraction);
void fn_1_28C2DC(Query* query, CastShape* shape, void* transform);
u8 fn_1_28C3CC(Vec4* point, Vec4* verts, u16* tri);
void fn_1_28C614(Vec4* out, Query* query, f32 t);
f32 fn_1_28C654(u16* tri, Vec4* verts);
f32 fn_1_28C69C(Vec4* a, Vec4* b, Vec4* c);
}

#define MESH(self) (*(char**)((self) + 0x1E0))
#define VERTS(mesh) (*(Vec4**)((mesh) + 0x18))
#define TRICOUNT(mesh) (*(s32*)((mesh) + 0x20))
#define TRIS(mesh) (*(u16**)((mesh) + 0x24))

static inline int fpclassify_f(f32 x) {
    switch ((*(s32*)&x) & 0x7F800000) {
    case 0x7F800000:
        if ((*(s32*)&x) & 0x007FFFFF)
            return 1;
        else
            return 2;
    case 0:
        if ((*(s32*)&x) & 0x007FFFFF)
            return 5;
        else
            return 3;
    }
    return 4;
}

static inline f32 sqrtMsl(f32 x) {
    if (x > 0.0f) {
        f64 g = __frsqrte((f64)x);
        g = 0.5 * g * (3.0 - g * g * x);
        g = 0.5 * g * (3.0 - g * g * x);
        g = 0.5 * g * (3.0 - g * g * x);
        return (f32)(x * g);
    } else if (x < 0.0) {
        return __float_nan;
    } else if (fpclassify_f(x) == 1) {
        return __float_nan;
    }
    return x;
}

static inline void normalize(f32& x, f32& y, f32& z) {
    f32 len = sqrtMsl(x * x + y * y + z * z);
    if (0.0f != len) {
        f32 s = 1.0f / len;
        x *= s;
        y *= s;
        z *= s;
    }
}

static inline f32 dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline f32 absf(f32 x) {
    return (f32)__fabs(x);
}

static inline int straddles(f32 a, f32 b) {
    return (a <= 0.0f && b >= 0.0f) || (a >= 0.0f && b <= 0.0f);
}

extern "C" void fn_1_28AC68(Vec4* out, char* self, s32 index) {
    Vec4* v = VERTS(MESH(self)) + index;
    fn_1_28EE64(self);
    fn_1_2F1DAC(out, self + 0x150, v);
}

extern "C" void fn_1_28ACCC(Vec4* out, char* self, s32 index) {
    char* mesh = MESH(self);
    u16* tri = TRIS(mesh) + index * 3;
    Vec4* verts = VERTS(mesh);
    Vec4* p0 = &verts[tri[0]];
    Vec4* p1 = &verts[tri[1]];
    Vec4* p2 = &verts[tri[2]];
    f32 ax = p2->x - p1->x;
    f32 bx = p0->x - p1->x;
    f32 by = p0->y - p1->y;
    f32 ay = p2->y - p1->y;
    f32 bz = p0->z - p1->z;
    f32 az = p2->z - p1->z;
    Vec4 n; // w is never written by retail
    n.z = ax * by - ay * bx;
    n.y = az * bx - ax * bz;
    n.x = ay * bz - az * by;
    normalize(n.x, n.y, n.z);
    fn_1_28EE64(self);
    fn_1_2F1D44(out, self + 0x150, &n);
}

extern "C" void fn_1_28AF00(Vec4* out, char* self, s32 index) {
    fn_1_2F1DAC(out, self + 0x60, VERTS(MESH(self)) + index);
}

extern "C" u32 fn_1_28AF40(char* self, Vec4* point) {
    Vec4 p;
    Vec4 tmp;
    Vec4 dir; // w is never written by retail
    fn_1_2F1DAC(&tmp, self + 0xA0, point);
    p = tmp;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    return fn_1_2EDC64(MESH(self), &p, &dir, 0);
}

extern "C" void fn_1_28AFDC(char* self) {
    if (*(void**)(self + 0x1E4) == 0) {
        fn_1_264544(fn_1_264330(), MESH(self));
        *(void**)(self + 0x1E4) = fn_1_2643F0(fn_1_264330(), MESH(self));
    }
}

extern "C" void fn_1_28B02C(char* self) {
    if (*(void**)(self + 0x1E8) == 0) {
        fn_1_264A80(fn_1_264330(), MESH(self));
        *(void**)(self + 0x1E8) = fn_1_264928(fn_1_264330(), MESH(self));
    }
}

extern "C" void fn_1_28B07C(char* self) {
    if (*(void**)(self + 0x1EC) == 0) {
        fn_1_264D48(fn_1_264330(), MESH(self));
        *(void**)(self + 0x1EC) = fn_1_264BF0(fn_1_264330(), MESH(self));
    }
}

extern "C" void fn_1_28B0CC(char* self) {
    if (*(void**)(self + 0x1F0) == 0) {
        fn_1_2650A0(fn_1_264330(), MESH(self));
        *(void**)(self + 0x1F0) = fn_1_264ED0(fn_1_264330(), MESH(self));
    }
}

extern "C" void fn_1_28B11C(char* self) {
    if (*(void**)(self + 0x1F4) == 0) {
        fn_1_2653EC(fn_1_264330(), MESH(self));
        *(void**)(self + 0x1F4) = fn_1_265268(fn_1_264330(), MESH(self));
    }
}

static inline void initHit(HitRecord& hit) {
    hit.vtable = lbl_1_data_3CF0;
    hit.vtable = lbl_1_data_33E14;
}

static inline void destroyHit(HitRecord& hit) {
    hit.vtable = lbl_1_data_33E14;
    hit.vtable = lbl_1_data_3CF0;
}

static inline void destroyQuery(Query& query) {
    query.vtable = lbl_1_data_33DF8;
    query.vtable = lbl_1_data_3CF0;
}

static inline void freeKeys(KeyArray& keys) {
    if (!(keys.cap & 0x80000000)) {
        fn_1_236F64(keys.data, keys.cap << 3, 4);
    }
}

extern "C" u8 fn_1_28B16C(char* self, Collector* collector) {
    CastShape* shape = &collector->shape;
    void* code = *(void**)(self + 0x1E4);
    f32 value = *(f32*)(*(char**)(self + 0x18) + 0x1B8);
    u8 anyHit = 0;

    if (code != 0) {
        u16* tris = TRIS(MESH(self));
        Vec4 start;
        Vec4 end;
        KeyArray keys;
        s32 useRay;

        fn_1_28EE64(self);
        fn_1_2F1DAC(&start, self + 0x190, &collector->shape.start);
        fn_1_28EE64(self);
        fn_1_2F1DAC(&end, self + 0x190, &collector->shape.end);
        keys.data = keys.buf;
        keys.count = 0;
        keys.cap = 0x80000080;

        if (collector->castType == 0) {
            f32 size = 1.5f;
            void* world = *(void**)(*(char**)(self + 0x18) + 0x24);
            if (world != 0 && fn_1_288638(world) != 0) {
                size = *(f32*)((char*)fn_1_288638(*(void**)(*(char**)(self + 0x18) + 0x24)) + 0x88);
            }
            useRay = collector->maxLength > 2.0f * size;
        } else if (collector->castType == 1) {
            useRay = 1;
        } else {
            useRay = 0;
        }

        if ((u8)useRay == 1) {
            RayVM vm;
            RayHit rayHit;
            u8 found;
            // the VM's start/end vectors (+0x30) are constructed by the caller
            fn_80007024(vm.pad + 0x30, (void*)fn_1_2493F0, 0, sizeof(Vec4), 2);
            found = fn_1_2AD1E0(&vm, MESH(self), code, &start, &end, &rayHit);
            if (found) {
                s32 key;
                Vec4 normal;
                HitRecord hit;
                fn_1_38098(&rayHit.normal.x);
                key = rayHit.key;
                fn_1_28EE64(self);
                fn_1_2F1D44(&normal, self + 0x150, &rayHit.normal);
                initHit(hit);
                hit.fraction = rayHit.fraction * shape->length;
                hit.normal = normal;
                hit.body = self;
                hit.value = value;
                hit.key = key;
                collector->addHit(&hit);
                destroyHit(hit);
            }
            freeKeys(keys);
            return found;
        }

        {
            AabbQuery aabb;
            s32 count;
            s32 i;

            fn_1_2AFAD4(&aabb, code, &start.x, &end.x, &keys, 0.0f);
            count = keys.count;
            if (count == 0) {
                freeKeys(keys);
                return 0;
            }
            for (i = 0; i < count; i++) {
                Vec4* verts = VERTS(MESH(self));
                u16* tri = tris + keys.data[i].key * 3;
                Vec4* v0 = &verts[tri[0]];
                Vec4* v1 = &verts[tri[1]];
                Vec4* v2 = &verts[tri[2]];
                Vec4 n;
                Vec4 p;
                Vec4 e0, e1, e2;
                f32 d, da, db, t, s, limit;

                fn_1_28C96C(tri, &n, verts);
                d = dot(n, *v0);
                da = dot(n, start) - d;
                db = dot(n, end) - d;
                if (absf(da - db) < 0.000001f) {
                    continue;
                }
                if (!straddles(da, db)) {
                    continue;
                }
                t = da / (da - db);
                s = 1.0f - t;
                p.x = s * start.x + t * end.x;
                p.y = s * start.y + t * end.y;
                p.z = s * start.z + t * end.z;
                e0.x = v0->x - p.x;
                e0.y = v0->y - p.y;
                e0.z = v0->z - p.z;
                e1.x = v1->x - p.x;
                e1.y = v1->y - p.y;
                e1.z = v1->z - p.z;
                limit = -0.0001f * dot(n, n);
                if (!((e0.y * e1.z - e0.z * e1.y) * n.x + (e0.z * e1.x - e0.x * e1.z) * n.y +
                          (e0.x * e1.y - e0.y * e1.x) * n.z >=
                      limit)) {
                    continue;
                }
                e2.x = v2->x - p.x;
                e2.y = v2->y - p.y;
                e2.z = v2->z - p.z;
                if (!((e1.y * e2.z - e1.z * e2.y) * n.x + (e1.z * e2.x - e1.x * e2.z) * n.y +
                          (e1.x * e2.y - e1.y * e2.x) * n.z >=
                      limit)) {
                    continue;
                }
                if (!((e2.y * e0.z - e2.z * e0.y) * n.x + (e2.z * e0.x - e2.x * e0.z) * n.y +
                          (e2.x * e0.y - e2.y * e0.x) * n.z >=
                      limit)) {
                    continue;
                }
                {
                    Vec4 unit = n;
                    Vec4 normal;
                    HitRecord hit;
                    s32 key;
                    fn_1_38098(&unit.x);
                    key = keys.data[i].key;
                    fn_1_28EE64(self);
                    fn_1_2F1D44(&normal, self + 0x150, &unit);
                    initHit(hit);
                    hit.fraction = t * collector->maxLength;
                    hit.normal = normal;
                    hit.body = self;
                    hit.value = value;
                    hit.key = key;
                    collector->addHit(&hit);
                    destroyHit(hit);
                    anyHit = 1;
                }
            }
            freeKeys(keys);
            return anyHit;
        }
    } else {
        s32 mode;
        TriList list;
        Mat xform;
        Mat xformCopy;
        Query query;
        void* rot;
        u8 flag;

        flag = *(u8*)(*(char**)(self + 0x18) + 0x18) & 0x80;
        if (*(s32*)(self + 0x14) == 0x400 &&
            !(TRICOUNT(MESH(self)) >= 0x32 && flag != 0 && *(void**)(self + 0x1E8) != 0)) {
            mode = 0;
        } else if (flag != 0 && *(void**)(self + 0x1E8) != 0) {
            mode = 1;
        } else if (*(void**)(self + 0x1EC) != 0) {
            mode = 2;
        } else {
            mode = 3;
        }
        list.cap = 0;
        list.count = 0;
        list.data = 0;
        fn_1_28EE64(self);
        rot = self + 0x150;
        fn_1_2F1884(&xform, rot);
        fn_1_26E990(&xformCopy, &xform);
        fn_1_28C830(&query, shape, &xformCopy);

        switch (mode) {
        case 0: {
            s32 count = TRICOUNT(MESH(self));
            s32 i;
            for (i = 0; i != count; i++) {
                u16* tri = TRIS(MESH(self)) + i * 3;
                Vec4 n;
                Vec4 point;
                f32 d, da, db, t;

                fn_1_28C96C(tri, &n, VERTS(MESH(self)));
                fn_1_38098(&n.x);
                d = fn_1_28C654(tri, VERTS(MESH(self)));
                da = dot(query.start, n) - d;
                db = dot(query.end, n) - d;
                if (absf(da) < 0.000001f) {
                    da = 0.0f;
                }
                if (absf(db) < 0.000001f) {
                    db = 0.0f;
                }
                if (absf(da - db) < 0.000001f) {
                    continue;
                }
                if (!straddles(da, db)) {
                    continue;
                }
                t = da / (da - db) * query.length;
                {
                    Vec4 tmp;
                    fn_1_28C614(&tmp, &query, t);
                    point = tmp;
                }
                if (fn_1_28C3CC(&point, VERTS(MESH(self)), tri)) {
                    Vec4 normal;
                    HitRecord hit;
                    fn_1_2F1D44(&normal, rot, &n);
                    initHit(hit);
                    hit.fraction = t;
                    hit.normal = normal;
                    hit.body = self;
                    hit.value = value;
                    hit.key = -1;
                    flag = collector->addHit(&hit);
                    destroyHit(hit);
                    if (flag) {
                        fn_1_28C2DC(&query, shape, &xformCopy);
                    }
                    anyHit = 1;
                    if (collector->stopAtFirst != 0 || 0.0f == query.length) {
                        destroyQuery(query);
                        fn_1_267268(&list, -1);
                        return 1;
                    }
                }
            }
            destroyQuery(query);
            fn_1_267268(&list, -1);
            return anyHit;
        }
        case 1: {
            void* tree = *(void**)(self + 0x1E8);
            if (!fn_1_284468(tree, &query, &list, *(void**)tree)) {
                destroyQuery(query);
                fn_1_267268(&list, -1);
                return 0;
            }
            break;
        }
        case 2:
            if (!fn_1_28D280(*(void**)(self + 0x1EC), &query, &list)) {
                destroyQuery(query);
                fn_1_267268(&list, -1);
                return 0;
            }
            break;
        case 3: {
            s32 count = TRICOUNT(MESH(self));
            s32 i;
            for (i = 0; i != count; i++) {
                u16* tri = TRIS(MESH(self)) + i * 3;
                f32 fraction;
                if (fn_1_28BF98(&query, VERTS(MESH(self)), tri, &fraction)) {
                    Vec4 n;
                    Vec4 normal;
                    HitRecord hit;
                    fn_1_28C96C(tri, &n, VERTS(MESH(self)));
                    fn_1_38098(&n.x);
                    fn_1_2F1D44(&normal, rot, &n);
                    initHit(hit);
                    hit.fraction = fraction;
                    hit.normal = normal;
                    hit.body = self;
                    hit.value = value;
                    hit.key = -1;
                    flag = collector->addHit(&hit);
                    destroyHit(hit);
                    if (flag) {
                        fn_1_28C2DC(&query, shape, &xformCopy);
                    }
                    if (collector->stopAtFirst != 0) {
                        destroyQuery(query);
                        fn_1_267268(&list, -1);
                        return anyHit;
                    }
                    anyHit = 1;
                }
            }
            destroyQuery(query);
            fn_1_267268(&list, -1);
            return anyHit;
        }
        }

        {
            u16** it = list.data;
            u16** last = it + list.count;
            for (; it != last; it++) {
                u16* tri = *it;
                f32 fraction;
                if (fn_1_28BF98(&query, VERTS(MESH(self)), tri, &fraction)) {
                    Vec4 n;
                    Vec4 normal;
                    HitRecord hit;
                    s32 key;
                    fn_1_28C96C(tri, &n, VERTS(MESH(self)));
                    fn_1_38098(&n.x);
                    key = (*it - TRIS(MESH(self))) / 3;
                    fn_1_2F1D44(&normal, rot, &n);
                    initHit(hit);
                    hit.fraction = fraction;
                    hit.normal = normal;
                    hit.body = self;
                    hit.value = value;
                    hit.key = key;
                    flag = collector->addHit(&hit);
                    destroyHit(hit);
                    if (flag) {
                        fn_1_28C2DC(&query, shape, &xformCopy);
                    }
                    if (collector->stopAtFirst != 0) {
                        destroyQuery(query);
                        fn_1_267268(&list, -1);
                        return anyHit;
                    }
                    anyHit = 1;
                }
            }
            destroyQuery(query);
            fn_1_267268(&list, -1);
            return anyHit;
        }
    }
}

extern "C" u8 fn_1_28BF98(Query* query, Vec4* verts, u16* tri, f32* fraction) {
    Vec4* p0 = &verts[tri[0]];
    Vec4* p1 = &verts[tri[1]];
    Vec4* p2 = &verts[tri[2]];
    f32 ax = p2->x - p1->x;
    f32 bx = p0->x - p1->x;
    f32 bz = p0->z - p1->z;
    f32 az = p2->z - p1->z;
    f32 by = p0->y - p1->y;
    f32 ay = p2->y - p1->y;
    Vec4 n; // w is never written by retail
    Vec4 point;
    f32 d, da, db;

    n.y = az * bx - ax * bz;
    n.x = ay * bz - az * by;
    n.z = ax * by - ay * bx;
    normalize(n.x, n.y, n.z);
    d = fn_1_28C654(tri, verts);
    da = dot(query->start, n) - d;
    db = dot(query->end, n) - d;
    if (absf(da - db) < 0.000001f) {
        return 0;
    }
    if (!straddles(da, db)) {
        return 0;
    }
    *fraction = da / (da - db) * query->length;
    point.x = query->start.x + *fraction * query->dir.x;
    point.y = query->start.y + *fraction * query->dir.y;
    point.z = query->start.z + *fraction * query->dir.z;
    point.w = n.w;
    return fn_1_28C3CC(&point, verts, tri);
}

extern "C" void fn_1_28C2DC(Query* query, CastShape* shape, void* transform) {
    Vec4 start;
    Vec4 end;
    Vec4 dir;
    fn_1_2F1DAC(&start, transform, &shape->start);
    query->start.x = start.x;
    query->start.y = start.y;
    query->start.z = start.z;
    query->start.w = start.w;
    fn_1_2F1DAC(&end, transform, &shape->end);
    query->end.x = end.x;
    query->end.y = end.y;
    query->end.z = end.z;
    query->end.w = end.w;
    query->length = shape->length;
    fn_1_2F1D44(&dir, transform, &shape->dir);
    query->dir.x = dir.x;
    query->dir.y = dir.y;
    query->dir.z = dir.z;
    query->dir.w = dir.w;
    fn_1_2334E8(query);
}

// Is the point inside the triangle (all three edge cross products along the normal)?
extern "C" u8 fn_1_28C3CC(Vec4* point, Vec4* verts, u16* tri) {
    Vec4* A = &verts[tri[0]];
    Vec4* B = &verts[tri[1]];
    Vec4* C = &verts[tri[2]];
    Vec4 a, b, c;
    f32 ux, uy, uz, wx, wy, wz, nx, ny, nz;

    a.x = A->x - point->x;
    a.y = A->y - point->y;
    a.z = A->z - point->z;
    b.x = B->x - point->x;
    b.y = B->y - point->y;
    b.z = B->z - point->z;
    ux = A->x - B->x;
    uy = A->y - B->y;
    uz = A->z - B->z;
    wx = C->x - B->x;
    wy = C->y - B->y;
    wz = C->z - B->z;
    nx = wy * uz - wz * uy;
    ny = wz * ux - wx * uz;
    nz = wx * uy - wy * ux;
    if ((a.y * b.z - a.z * b.y) * nx + (a.z * b.x - a.x * b.z) * ny +
            (a.x * b.y - a.y * b.x) * nz <
        0.0f) {
        return 0;
    }
    c.x = C->x - point->x;
    c.y = C->y - point->y;
    c.z = C->z - point->z;
    if ((b.y * c.z - b.z * c.y) * nx + (b.z * c.x - b.x * c.z) * ny +
            (b.x * c.y - b.y * c.x) * nz <
        0.0f) {
        return 0;
    }
    return !((c.y * a.z - c.z * a.y) * nx + (c.z * a.x - c.x * a.z) * ny +
                 (c.x * a.y - c.y * a.x) * nz <
             0.0f);
}

extern "C" void fn_1_28C614(Vec4* out, Query* query, f32 t) {
    out->x = query->start.x + t * query->dir.x;
    out->y = query->start.y + t * query->dir.y;
    out->z = query->start.z + t * query->dir.z;
}

extern "C" f32 fn_1_28C654(u16* tri, Vec4* verts) {
    return fn_1_28C69C(&verts[tri[0]], &verts[tri[1]], &verts[tri[2]]);
}

// Plane offset of the triangle: dot of its unit normal with the first vertex.
extern "C" f32 fn_1_28C69C(Vec4* a, Vec4* b, Vec4* c) {
    f32 ex = c->x - b->x;
    f32 fx = a->x - b->x;
    f32 fz = a->z - b->z;
    f32 ez = c->z - b->z;
    f32 fy = a->y - b->y;
    f32 ey = c->y - b->y;
    f32 ny = ez * fx - ex * fz;
    f32 nx = ey * fz - ez * fy;
    f32 nz = ex * fy - ey * fx;
    normalize(nx, ny, nz);
    return nx * a->x + ny * a->y + nz * a->z;
}
