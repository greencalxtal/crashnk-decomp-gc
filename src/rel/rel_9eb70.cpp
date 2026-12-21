// REL unit .text 0x9EB70..0x9ECE4: constructor: stores the allocator (arg),
// clears +4/+0x30, then allocates and constructs the +0x28 object by the
// type id at lbl_1_bss_27C0->0x58 (0: base object with vtable lbl_1_data_FFD8,
// 15: 0x18-byte variant, 12..14 and 16..17: A0E40, default: A01A8), clears
// +8..+0x28 and runs fn_1_9EDE4.

extern "C" {
void* memset(void*, int, unsigned);

struct Alloc {  // vtable at +0, alloc is slot 0x1C
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(int size);  // vtable +0x1C
};
struct Cfg {
    char pad[0x58];
    int type;  // 0x58
};
struct Obj4 {
    int pad;
    void* vt;  // 4
};
struct Self {
    Alloc* alloc;  // 0
    int f4;
    char pad[0x28 - 8];
    void* obj;  // 0x28
    int pad2;
    int f30;  // 0x30
};

void* fn_1_A01A8(void* p, Alloc* a);
void* fn_1_A086C(void* p, Alloc* a);
void* fn_1_A0E40(void* p, Alloc* a);
int fn_1_9EDE4(Self*);
extern Cfg* lbl_1_bss_27C0;
extern char lbl_1_data_FFD8[];

Self* fn_1_9EB70(Self* self, Alloc* a) {
    self->alloc = a;
    self->f4 = 0;
    self->f30 = 0;
    switch (lbl_1_bss_27C0->type) {
    case 0: {
        Obj4* o = (Obj4*)a->alloc(0x14);
        if (o != 0) {
            fn_1_A01A8(o, a);
            o->vt = lbl_1_data_FFD8;
        }
        self->obj = o;
        break;
    }
    case 15: {
        void* o = a->alloc(0x18);
        if (o != 0)
            o = fn_1_A086C(o, a);
        self->obj = o;
        break;
    }
    case 12:
    case 13:
    case 14:
    case 16:
    case 17: {
        void* o = a->alloc(0x14);
        if (o != 0)
            o = fn_1_A0E40(o, a);
        self->obj = o;
        break;
    }
    default: {
        void* o = a->alloc(0x14);
        if (o != 0)
            o = fn_1_A01A8(o, a);
        self->obj = o;
        break;
    }
    }
    memset((char*)self + 8, 0, 0x20);
    fn_1_9EDE4(self);
    return self;
}
}
