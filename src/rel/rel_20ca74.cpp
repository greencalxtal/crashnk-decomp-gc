// REL unit .text 0x20CA74..0x20D144: create, destroy and setters of an object
// holding two pairs of render attributes. Names are placeholders: only offsets,
// slots and call targets are verified.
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
    virtual void apply(Node* a, Node* b, s32 c);
    virtual void setIndex(s32 index);
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void setTarget(Node* target);
    u32 rc;     // 0x4
};

extern "C" void fn_800590E4(void* object);

static inline void release(Node* o) {
    if (o != 0) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct Vec {
    u8 pad00[8];
    s32 count;    // 0x8
    s32 capacity; // 0xC
    Node** items; // 0x10
};

struct Attr : Node {
    u8 pad08[0x48];
    u16 f50;  // 0x50
    u8 f52;   // 0x52
};

struct Mode : Node {
    u8 pad08[0x60];
    Node* items[2];  // 0x68
};

struct Self {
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
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void refresh(s32 flag);
    virtual void vA0();
    virtual void setTarget(Node* target);
    u8 pad04[0x20];
    Node* f24;       // 0x24
    u8 pad28[0xC];
    Node* f34;       // 0x34
    Mode* f38;       // 0x38
    Node* f3C;       // 0x3C
    Attr* f40[2];    // 0x40
    Node* f48[2];    // 0x48
};

struct Root {
    u8 pad00[0x58];
    void* f58;  // 0x58
    u8 pad5C[4];
    void* f60;  // 0x60
};

extern "C" {
extern Root* lbl_1_bss_730;
extern Vec* lbl_1_bss_5CDAC;
void fn_801252E8(Self* self);
Attr* fn_8009A3FC(void* pool);
Node* fn_80098284(void* pool);
Node* fn_8008829C(void* pool);
void fn_8002878C(void* vec, s32 count, Node** data);
void fn_8005B9F8(Node* group, Node* child);
Node* fn_801357EC(void* pool);
void fn_80127380(void* self, s32 pass, s32 on);
void fn_80112FA0(void* self);
void fn_1_20C554(Node* mode, s32 value);
}

struct Ref {
    Node* p;
    Ref(Node* n) : p(n) {}
    Ref(Node* n, int) : p(n) {
        if (p != 0) p->rc++;
    }
    ~Ref() { release(p); }
};

extern "C" Ref fn_1_20CE34(Mode* mode, s32 index);

template <class T>
static inline void assign(T*& slot, Node* node) {
    if (node != 0) node->rc++;
    release(slot);
    slot = (T*)node;
}

extern "C" void fn_1_20CA74(Self* self, u8 full) {
    fn_801252E8(self);
    void* pool = lbl_1_bss_730->f60;
    if (pool == 0) pool = lbl_1_bss_730->f58;
    s32 i;
    for (i = 0; i < 2; i++) {
        release(self->f40[i]);
        self->f40[i] = fn_8009A3FC(pool);
        self->f40[i]->f50 = 3;
        self->f40[i]->f52 = 1;
        self->f40[i]->setIndex((s16)(i + 1));
        release(self->f48[i]);
        self->f48[i] = fn_80098284(pool);
        self->f48[i]->setIndex((s16)(i + 1));
    }
    release(self->f3C);
    self->f3C = fn_80098284(pool);
    self->f3C->setIndex(0);

    Ref group(fn_8008829C(pool));
    s32 count = lbl_1_bss_5CDAC->count;
    Node** items = lbl_1_bss_5CDAC->items;
    for (i = 0; i < count; i++) {
        if (items[i] != 0) items[i]->rc++;
    }
    fn_8002878C(group.p, count, items);
    fn_8005B9F8(group.p, self->f3C);
    for (i = 0; i < 2; i++) {
        fn_8005B9F8(group.p, self->f40[i]);
        fn_8005B9F8(group.p, self->f48[i]);
    }
    if (full) {
        self->f24->apply(group.p, group.p, 0);
    } else {
        Ref target(fn_801357EC(pool));
        target.p->apply(group.p, group.p, 0);
        self->setTarget(target.p);
    }
    fn_80127380(self, 0, 1);
    self->refresh(0);
    if (full) {
        fn_1_20C554(self->f38, 3);
        Node* first = fn_1_20CE34(self->f38, 0).p;
        self->f48[0]->setTarget(first);
        Node* second = fn_1_20CE34(self->f38, 1).p;
        self->f48[1]->setTarget(second);
        self->f3C->setTarget(self->f34);
    }
}

extern "C" Ref fn_1_20CE34(Mode* mode, s32 index) {
    return Ref(mode->items[index], 0);
}

extern "C" void fn_1_20CE60(Self* self) {
    for (s32 i = 0; i < 2; i++) {
        release(self->f40[i]);
        self->f40[i] = 0;
        release(self->f48[i]);
        self->f48[i] = 0;
    }
    release(self->f3C);
    self->f3C = 0;
    release(self->f38);
    self->f38 = 0;
    release(self->f34);
    self->f34 = 0;
    fn_80112FA0(self);
}

extern "C" void fn_1_20CFA4(Self* self, Node* node) {
    assign(self->f34, node);
    self->f3C->setTarget(node);
}

extern "C" void fn_1_20D02C(Self* self, Mode* mode) {
    assign(self->f38, mode);
    self->f48[0]->setTarget(fn_1_20CE34(mode, 0).p);
    self->f48[1]->setTarget(fn_1_20CE34(mode, 1).p);
}
