// REL unit .text 0x1F8C4C..0x1F8FB8: (re)initialises the shared quad buffer of
// the multi sprite group (six vertices per extra sprite).

typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

// vertex buffer and material objects; only the slots used here are named
struct Obj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void setup(u32* flags, u32 count, s32 a, s32 b); // 0x54
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void getPosition(s32 index, Vec3* v); // 0x68
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void start(s32 a, s32 b, s32 c); // 0x90
    virtual void v94();
    virtual void setColor(s32 index, u32 color); // 0x98
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void store(s32 stream, s32 index, Vec3* v); // 0xBC
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void resize(u32* flags, u32 count, s32 a, s32 b); // 0xDC
    u32 rc;     // 0x04
    u32 f8;
    Obj* child; // 0x0C, counted reference
};

extern "C" {
void fn_800590E4(void* p);
u32 fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, Obj* obj);
Obj* fn_8009001C(u32 heap);
Obj* fn_800DE390(u32 heap);
extern const f32 lbl_1_rodata_174D0;
}

static inline void addRef(Obj* o) {
    if (o) o->rc = o->rc + 1;
}

static inline void release(Obj* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void assign(Obj*& dst, Obj* src) {
    addRef(src);
    release(dst);
    dst = src;
}

struct Ref {
    Obj* p;
    Ref() : p(0) {}
    ~Ref() { release(p); }
};

struct List {
    u32 f0, f4;
    s32 count;  // 0x08
    u32 fC;
    Obj** data; // 0x10
};

struct Group {
    void** vt;
    char pad4[0x20 - 4];
    List* objects;  // 0x20
    char pad24[0x2C - 0x24];
    u32 extraCount; // 0x2C
    char pad30[0x40 - 0x30];
    Obj* current;   // 0x40
    u32 f44;
    u32 f48;
};

static inline void setFlags(u32& flags) {
    flags |= 1;
    flags &= ~2;
    flags |= 4;
    flags &= ~0xF0000;
    flags |= 0x10000;
}

static inline void clearBuffer(Obj* buffer, s32 count) {
    Vec3 v;
    v.x = v.y = v.z = lbl_1_rodata_174D0;
    for (s32 i = 0; i < count; i++) {
        buffer->getPosition(i, &v);
        buffer->setColor(i, 0xFF00);
        buffer->store(0, i, &v);
    }
}

extern "C" s32 fn_1_1F8C4C(Group* g) {
    Ref holder;
    u32 flags = 0;
    Ref unused;
    if (g->objects->count > 0) {
        setFlags(flags);
        g->current->resize(&flags, g->extraCount * 6, 2, 0);
        assign(holder.p, g->objects->data[0]);
        assign(holder.p->child, g->current);
    } else {
        u32 heap = fn_8005A8B4(g);
        release(holder.p);
        holder.p = fn_8009001C(heap);
        heap = fn_8005A8B4(g);
        release(g->current);
        g->current = fn_800DE390(heap);
        setFlags(flags);
        g->current->setup(&flags, g->extraCount * 6, 2, 0);
        assign(holder.p->child, g->current);
        holder.p->start(3, 0, 0);
        fn_8005B9F8(g->objects, holder.p);
    }
    clearBuffer(g->current, g->extraCount * 6);
    g->f48 = 0;
    return 1;
}
