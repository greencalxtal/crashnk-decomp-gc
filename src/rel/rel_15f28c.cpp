// REL unit .text 0x15F28C..0x15F42C: state dispatch of a handle object, the
// variant that installs refcount 0x1E for state 3 (state 2 keeps 1). Reads a
// state through a virtual call, releases the pending object when the handle
// has one, then allocates a 16-byte reference object through the allocator at
// ctx->0, fills it (owner, vtable chain, target, refcount) and installs it on
// ctx->8; -1 clears it. 3 identical copies elsewhere in the REL.
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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

// handle payload: vptr at +4 (non-virtual base with one word first),
// get is slot 2 (+0x10), release slot 1 (+0x0C)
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
extern "C" void* lbl_1_data_1D9DC[];
extern "C" void* lbl_1_data_1D9C8[];

extern "C" int fn_1_15F28C(Ctx* ctx) {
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
            o[3] = (void*)0x1E;
            o[1] = lbl_1_data_1C844;
            o[1] = lbl_1_data_1D9DC;
        }
        ctx->f8->f10 = o;
        return 0x1E;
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
            o[1] = lbl_1_data_1D9C8;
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
