// REL unit .text 0x164FF4..0x165194: state dispatch of a handle object,
// the same shape as rel_153608/rel_15f6cc. Reads a state through a
// virtual call, releases the pending object when the handle has one,
// then for state 3 allocates a 16-byte reference object through the
// allocator at ctx->0, fills it (owner, vtable chain, target, 8 at +0xC)
// and installs it on ctx->8; state 2 installs the DD08 node with 1.
// -1 clears it.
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

// handle payload: vptr at +4, get is slot 2 (+0x10), release slot 1 (+0x0C)
struct InnerBase { u32 pad0; };
struct Inner : InnerBase {
    virtual void v0();
    virtual void release();
    virtual int get();
};

struct Handle {
    u8 pad0[0xC];
    Inner* fC;
    Inner* f10;
};

struct Sink {
    u8 pad0[0x10];
    void* f10;
};

struct Ctx {
    Allocator* f0;
    u32 f4;
    Sink* f8;
    u32 fC;
    Handle* f10;
};

extern "C" void* lbl_1_data_1C858[];
extern "C" void* lbl_1_data_1C844[];
extern "C" void* lbl_1_data_1DD1C[];
extern "C" void* lbl_1_data_1DD08[];

extern "C" int fn_1_164FF4(Ctx* ctx) {
    u32 state;
    Handle* h = ctx->f10;
    state = h->fC->get();
    if (h->f10 != 0) {
        h->fC->release();
        h->fC = h->f10;
        h->f10 = 0;
    }
    if (state == 3) {
        Allocator* a = ctx->f0;
        Sink* s = ctx->f8;
        void** o = (void**)a->alloc(0x10);
        if (o != 0) {
            o[0] = a;
            o[1] = lbl_1_data_1C858;
            o[2] = s;
            o[3] = (void*)8;
            o[1] = lbl_1_data_1C844;
            o[1] = lbl_1_data_1DD1C;
        }
        ctx->f8->f10 = o;
        return 8;
    }
    if (state == 2) {
        Allocator* a = ctx->f0;
        Sink* s = ctx->f8;
        void** o = (void**)a->alloc(0x10);
        if (o != 0) {
            o[0] = a;
            o[1] = lbl_1_data_1C858;
            o[2] = s;
            o[3] = (void*)1;
            o[1] = lbl_1_data_1C844;
            o[1] = lbl_1_data_1DD08;
        }
        ctx->f8->f10 = o;
        return 1;
    }
    if (state == 0xFFFFFFFFu) {
        ctx->f8->f10 = 0;
        return -1;
    }
    if (state == 0xFFFFFFFFu) {
        ctx->f8->f10 = 0;
        return -1;
    }
    return state;
}
