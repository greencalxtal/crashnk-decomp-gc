// REL unit .text 0x1628C4..0x16296C: zeroes self->8->8->0x4C, allocates
// a 0x10-byte node through the allocator vtable +0x1C of self->0 and
// fills it (owner, three successive vtable stores at +4 with the last
// winning, the self->8 pointer at +8, zero at +0xC); the node is
// installed at self->8->0x10 and 8 is returned. Same shape as rel_14fe04.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned long u32;
typedef unsigned char u8;

// allocator object: vptr at 0, alloc is vtable slot 5 (+0x1C)
struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);
};

struct Sink {
    u8 pad0[8];
    void* f8;             // 0x08
    u8 padC[4];
    void* f10;            // 0x10
};

struct Ctx {
    Allocator* f0;
    u32 f4;
    Sink* f8;
};

extern "C" void* lbl_1_data_1C858[];
extern "C" void* lbl_1_data_1C844[];
extern "C" void* lbl_1_data_1DD44[];

extern "C" int fn_1_1628C4(Ctx* ctx) {
    void** sub = (void**)((char*)ctx->f8->f8 + 0x4C);
    *sub = 0;
    Allocator* a = ctx->f0;
    Sink* s = ctx->f8;
    void** o = (void**)a->alloc(0x10);
    void** p = o;
    if (p != 0) {
        p[0] = a;
        p[1] = lbl_1_data_1C858;
        p[2] = s;
        p[3] = (void*)0;
        p[1] = lbl_1_data_1C844;
        p[1] = lbl_1_data_1DD44;
    }
    ctx->f8->f10 = p;
    return 8;
}
