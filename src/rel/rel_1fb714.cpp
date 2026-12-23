// REL unit .text 0x1FB714..0x1FB9F0: setup / teardown of the sprite object
// that registers itself in the shared list lbl_1_bss_5A5B0.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct SpRef {
    void** vt;
    u32 refs;               // low 23 bits
};

struct SpHandle : SpRef {
    f32 x;                  // 0x08
    f32 y;                  // 0x0C
    f32 z;                  // 0x10
    f32 size;               // 0x14
};

struct SpSize {
    u8 pad0[0x18];
    f32 a;                  // 0x18
    f32 b;                  // 0x1C
};

struct SpList : SpRef {
    s32 count;              // 0x08
    s32 capacity;           // 0x0C
    void** data;            // 0x10
};

struct SpSource {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual SpSize* get(s32 index);
    u8 pad4[0x38];
    s32 f3C;                // 0x3C
};

struct SpObj;

struct SpTarget {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void attach(void* object);
};

struct SpVt {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void setFlags(int flags, int on);
};

struct SpObj : SpVt {
    u8 pad4[8];
    SpHandle* handle;       // 0x0C
    u8 pad10[0xC];
    SpSize* size;           // 0x1C
    f32 x;                  // 0x20
    f32 y;                  // 0x24
    f32 z;                  // 0x28
    s32 index;              // 0x2C
    SpSource* source;       // 0x30
    u8 pad34[4];
    void* buffer;           // 0x38
};

extern "C" {
void* fn_8005A8B4(void* self);
void fn_8005A814(void* self, void* block);
void fn_800590E4(void* p);
SpHandle* fn_800ACECC(void* pool);
SpList* fn_1_1FA6BC(void* pool);
void fn_8011CE18(void* self, u8 flag);
void fn_8011CDF8(void* self);
void fn_800282F4(void* list, s32 count, s32 size);
void fn_800288A4(void* list, s32 index);
extern SpList* lbl_1_bss_5A5B0;
}

static inline void spRelease(SpRef* r) {
    if (r != 0) {
        r->refs--;
        if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
    }
}

struct SpPtr {
    SpHandle* p;
    SpPtr(SpHandle* h) : p(h) {}
    ~SpPtr() { spRelease(p); }
};

static inline void spAssign(SpHandle*& dst, const SpPtr& src) {
    if (src.p != 0) src.p->refs++;
    spRelease(dst);
    dst = src.p;
}

extern "C" void fn_1_1FB714(SpObj* self, u8 flag) {
    self->size = 0;
    if (flag) {
        if (self->index >= 0) {
            self->size = self->source->get(self->index);
            self->source->f3C = 1;
        }
        if (self->handle == 0) {
            SpPtr h(fn_800ACECC(fn_8005A8B4(self)));
            h.p->x = self->x;
            h.p->y = self->y;
            h.p->z = self->z;
            h.p->size = self->size->a > self->size->b ? self->size->a : self->size->b;
            spAssign(self->handle, h);
        }
    }
    fn_8011CE18(self, flag);
    self->setFlags(0x40, 1);
    if (lbl_1_bss_5A5B0 == 0) {
        lbl_1_bss_5A5B0 = fn_1_1FA6BC(fn_8005A8B4(self));
    }
    SpList* list = lbl_1_bss_5A5B0;
    s32 n = list->count;
    if (n < list->capacity) {
        list->count = n + 1;
    } else {
        fn_800282F4(list, n + 1, 4);
    }
    list->data[n] = self;
}

struct SpKey {
    void* p;
};

static inline s32 spFind(SpList* list, SpKey item) {
    for (s32 i = 0; i < list->count; i++) {
        if (item.p == list->data[i]) return i;
    }
    return -1;
}

extern "C" void fn_1_1FB8D4(SpObj* self) {
    self->source = 0;
    if (self->buffer != 0) fn_8005A814(self, self->buffer);
    fn_8011CDF8(self);
    SpKey item;
    item.p = self;
    s32 i = spFind(lbl_1_bss_5A5B0, item);
    if (i >= 0) fn_800288A4(lbl_1_bss_5A5B0, i);
    if (lbl_1_bss_5A5B0->count == 0) {
        lbl_1_bss_5A5B0->refs--;
        if ((lbl_1_bss_5A5B0->refs & 0x7FFFFF) == 0) fn_800590E4(lbl_1_bss_5A5B0);
        lbl_1_bss_5A5B0 = 0;
    }
}

extern "C" int fn_1_1FB9B4(void* self, SpTarget* target) {
    target->attach(self);
    return 0;
}
