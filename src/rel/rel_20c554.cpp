// REL unit .text 0x20C554..0x20CA1C: a mode setter and the builder of the
// render group lbl_1_bss_5CDAC. Names are placeholders: only offsets, slots and
// call targets are verified.
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned long u32;
typedef float f32;

struct Node {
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
    virtual void v54();
    virtual void setIndex(s32 index);
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void setMode(s32 mode);
    virtual void setValue(s32 value);
    u32 rc;     // 0x4
};

extern "C" void fn_800590E4(void* object);

static inline void release(Node* o) {
    if (o != 0) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct Object {
    u8 pad00[0x24];
    u32 flags;  // 0x24
};

struct Mode {
    u8 pad00[0x60];
    s32 applied;  // 0x60
    u8 pad64[0xC];
    s32 mode;     // 0x70
};

struct Flagged : Node {
    u8 pad08[4];
    u8 fC;  // 0xC
};

extern "C" {
extern Object* lbl_1_bss_5C9F4;
extern Object* lbl_1_bss_5CA08;
extern Node* lbl_1_bss_5CDAC;
void* fn_8004E1C0();
Node* fn_80100948(void* pool);
Node* fn_8008829C(void* pool);
Node* fn_8009ACD8(void* pool);
Node* fn_8009878C(void* pool);
Node* fn_80086BA8(void* pool);
Node* fn_8009A8B4(void* pool);
Flagged* fn_1_20B45C(void* pool);
void fn_1_20A84C();
void fn_1_20B128();
void fn_1_20BDD4();
void fn_801361BC(void* view, void* object, void* callback);
void fn_8005B9F8(Node* group, Node* child);
}

struct Ref {
    Node* p;
    Ref() : p(0) {}
    Ref(Node* n) : p(n) {}
    ~Ref() { release(p); }
};

extern "C" void fn_1_20C554(Mode* self, s32 mode) {
    self->mode = mode;
    if (mode != 3) self->applied = mode;
}

extern "C" void fn_1_20C568() {
    Ref a;
    Ref b;
    Ref c;
    Ref d;
    Ref view(fn_80100948(fn_8004E1C0()));
    Node* v = view.p;
    if (lbl_1_bss_5C9F4 == 0 || !(lbl_1_bss_5C9F4->flags & 4)) fn_1_20A84C();
    fn_801361BC(v, lbl_1_bss_5C9F4, (void*)fn_1_20BDD4);
    v = view.p;
    if (lbl_1_bss_5CA08 == 0 || !(lbl_1_bss_5CA08->flags & 4)) fn_1_20B128();
    fn_801361BC(v, lbl_1_bss_5CA08, (void*)fn_1_20BDD4);

    void* pool = fn_8004E1C0();
    release(lbl_1_bss_5CDAC);
    lbl_1_bss_5CDAC = fn_8008829C(pool);

    s32 i;
    for (i = 0; i < 3; i++) {
        pool = fn_8004E1C0();
        release(a.p);
        a.p = fn_8009ACD8(pool);
        a.p->setMode(1);
        a.p->setIndex((s16)i);
        fn_8005B9F8(lbl_1_bss_5CDAC, a.p);
    }

    pool = fn_8004E1C0();
    release(d.p);
    d.p = fn_8009878C(pool);
    d.p->setValue(0);
    d.p->setIndex(0);
    fn_8005B9F8(lbl_1_bss_5CDAC, d.p);

    pool = fn_8004E1C0();
    release(b.p);
    b.p = fn_80086BA8(pool);
    b.p->setMode(0);
    fn_8005B9F8(lbl_1_bss_5CDAC, b.p);

    for (i = 1; i < 3; i++) {
        pool = fn_8004E1C0();
        release(d.p);
        d.p = fn_8009878C(pool);
        d.p->setIndex((s16)i);
        d.p->setMode(3);
        fn_8005B9F8(lbl_1_bss_5CDAC, d.p);

        pool = fn_8004E1C0();
        release(c.p);
        c.p = fn_8009A8B4(pool);
        c.p->setIndex((s16)i);
        c.p->setMode(1);
        fn_8005B9F8(lbl_1_bss_5CDAC, c.p);
    }

    Flagged* f = fn_1_20B45C(fn_8004E1C0());
    Ref last(f);
    f->fC = 1;
    fn_8005B9F8(lbl_1_bss_5CDAC, f);
}
