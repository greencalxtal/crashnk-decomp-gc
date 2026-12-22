// Havok physics: the simulation island's contact bookkeeping, shared by
// src/rel/rel_270648.cpp and src/rel/rel_270d60.cpp. Names are local
// placeholders: only offsets, call targets and constants come from retail.
#ifndef REL_HAVOK_ISLAND_H
#define REL_HAVOK_ISLAND_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Entity;
struct Body;
struct Contact;

struct Pair {
    Entity* a;  // 0x00
    Entity* b;  // 0x04

    Pair() {}
    Pair(Entity* x, Entity* y) : a(x), b(y) {}
    // Unordered comparison: {a, b} is the same pair as {b, a}.
    bool same(const Pair& o) const {
        if (a == o.a && b == o.b) {
            return true;
        }
        if (b == o.a && a == o.b) {
            return true;
        }
        return false;
    }
    inline Body* otherBody(const Body* body) const;
};

static inline Pair* findPair(Pair* p, Pair* e, const Pair& key) {
    while (p != e && !p->same(key)) {
        p++;
    }
    return p;
}

// Empty tag passed by value: retail copies one uninitialised stack byte.
struct RangeTag {};

template <class T>
struct Vec {
    u32 cap;   // 0x00
    u32 size;  // 0x04
    T* data;   // 0x08

    T* begin() { return data; }
    T* end() { return data + size; }
    inline void push(const T& v);
};

// Vec with an owning destructor (the ones that live on the stack).
extern "C" void fn_1_236D24(void* p);
template <class T>
struct OwnVec : Vec<T> {
    OwnVec() {
        this->cap = 0;
        this->size = 0;
        this->data = 0;
    }
    ~OwnVec() {
        if (this->data != 0) {
            fn_1_236D24(this->data);
        }
    }
    // Never heap allocated; keeps mwcc's weak destructor off __dl__FPv.
    static void operator delete(void* p) { fn_1_236D24(p); }
};

// Only declared: the vtable belongs to the classes derived from it.
struct Body {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void setActive(s32 on, s32 b);        // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void collect(Vec<Entity*>* out);      // 0x28: appends the entities
    u8 pad04[0x14];
    s8 fHigh : 1;   // 0x18, mask 0x80
    s8 fMid : 1;    // mask 0x40: active
    s8 fLow : 1;    // mask 0x20
    s8 fRest : 5;

    bool active() const { return fMid; }
    bool fixed() const { return fLow | fHigh; }
};

struct Mat44 {
    f32 m[4][4];
};

struct Tri {
    u16 v[3];
};

struct Mesh {
    u8 pad00[0x18];
    f32 (*verts)[4];  // 0x18
    u8 pad1C[8];
    Tri* tris;        // 0x24
};

struct Entity {
    u8 pad00[0x14];
    s32 f14;       // 0x14: first sort key
    Body* body;    // 0x18
    u8 pad1C[0x34];
    u32 f50;       // 0x50: second sort key
    u8 pad54[4];
    u8 f58;        // 0x58: nonzero = no contacts are recorded
    u8 pad59[0xF7];
    Mat44 mat;     // 0x150
    u8 pad190[0x50];
    Mesh* mesh;    // 0x1E0
    u8 pad1E4[8];
    void* tree;    // 0x1EC
};

struct Vec4 {
    f32 x, y, z, w;

    Vec4() {}
    Vec4(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    Vec4(const Vec4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    Vec4& operator=(const Vec4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
} __attribute__((aligned(16)));

inline Body* Pair::otherBody(const Body* body) const {
    if (a->body == body) {
        return b->body;
    }
    return a->body;
}

// Events. The constructors and destructors install each class's vtable in
// turn; retail keeps every store.
extern "C" {
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3CFC[];
extern char lbl_1_data_3D08[];
extern char lbl_1_data_3D14[];
extern char lbl_1_data_36238[];
extern char lbl_1_data_36244[];
void fn_1_236F64(void* object, u32 size, s32 pool);
}

struct Event {
    void* vt;    // 0x00
    u32 f04;     // 0x04: allocation size, only set on heap objects

    Event() { vt = lbl_1_data_3CF0; }
    ~Event() { vt = lbl_1_data_3CF0; }
    static void operator delete(void* p) { fn_1_236F64(p, ((Event*)p)->f04, 0x10); }
};

// 0x80-byte contact record.
struct Contact : Event {
    Pair pair;    // 0x08
    Vec4 f10;     // 0x10
    Vec4 pos;     // 0x20
    u8 pad30[0x20];
    u8 f50;       // 0x50
    u8 pad51[0x17];
    s32 triA;     // 0x68
    s32 triB;     // 0x6C
    u8 pad70[0x10];

    Contact() : pair(0, 0) {
        vt = lbl_1_data_3D14;
        f50 = 0;
        triA = -1;
        triB = -1;
    }
    ~Contact() { vt = lbl_1_data_3D14; }
};

struct World {
    u8 pad00[0x44];
    Vec<Pair> v44;     // 0x44: entity pairs to test
    u8 pad50[0xC];
    Vec<Pair> v5C;     // 0x5C: touching pairs
    Vec<Body*> v68;    // 0x68: bodies to visit
    Vec<Body*> v74;    // 0x74: bodies visited
    u8 pad80[0x18];
    Vec<Pair> v98;     // 0x98: pairs added by fn_1_270648
    u8 padA4[0xC];
    Vec<Pair> vB0;     // 0xB0: known pairs
    u8 padBC[0xC];
    Vec<Pair> vC8;     // 0xC8: pairs of this step
    Vec<Pair> vD4;     // 0xD4: pairs of the last step
    Vec<Pair> vE0;     // 0xE0: pairs with both bodies at rest
    u8 padEC[0xC];
    Vec<Contact> vF8;  // 0xF8
};

extern "C" {
void fn_1_23A1C8(Vec<Body*>* v, Body** pos, u32 n, Body* const* value);
void fn_1_2632EC(Vec<Pair>* v, Pair* pos, u32 n, const Pair* value);
void fn_1_274AA0(Vec<Contact>* v, Contact* pos, u32 n, const Contact* value);
void fn_1_383CC(Vec<Pair>* v);  // clear
}

template <>
inline void Vec<Pair>::push(const Pair& v) {
    fn_1_2632EC(this, end(), 1, &v);
}
template <>
inline void Vec<Contact>::push(const Contact& v) {
    fn_1_274AA0(this, end(), 1, &v);
}
template <>
inline void Vec<Body*>::push(Body* const& v) {
    fn_1_23A1C8(this, end(), 1, &v);
}

#endif
