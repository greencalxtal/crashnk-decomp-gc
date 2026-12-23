// main_rel unit .text 0x15D150-0x15D38C: state dispatch of a memory-card style
// object (same family as rel_1533e8.cpp): picks the next 16-byte reference
// object from the current state and installs it on ctx->8. Names are
// placeholders: only offsets, symbols and callees are verified from retail.

typedef unsigned long u32;
typedef unsigned char u8;

// allocator object: vptr at 0, alloc is vtable slot +0x1C
struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);
};

// vptr at +4 (non-virtual base with one word first)
struct InnerBase { u32 pad0; };

// limit at +0x88, pending count at +0x8C
struct Dev : InnerBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual u32 capacity();
    virtual u32 count();
};

// needed size at +0x30
struct File : InnerBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual u32 size();
    u8 pad8[0x1C - 8];
    Dev* f1C;
    u8 pad20[0x34 - 0x20];
    u32 state;
};

struct Sink {
    u8 pad0[8];
    File* f8;
    u32 fC;
    void* f10;
};

struct Ctx {
    Allocator* f0;
    u32 f4;
    Sink* f8;
};

extern "C" void* lbl_1_data_1C844[];
extern "C" void* lbl_1_data_1C858[];
extern "C" void* lbl_1_data_1D978[];
extern "C" void* lbl_1_data_1DA90[];
extern "C" void* lbl_1_data_1DAA4[];
extern "C" void* lbl_1_data_1DB6C[];

inline void* makeRef(Allocator* a, Sink* s, u32 n, void** vt) {
    void** o = (void**)a->alloc(0x10);
    if (o != 0) {
        o[0] = a;
        o[1] = lbl_1_data_1C858;
        o[2] = s;
        o[3] = (void*)n;
        o[1] = lbl_1_data_1C844;
        o[1] = vt;
    }
    return o;
}

extern "C" int fn_1_15D150(Ctx* ctx) {
    Sink* s = ctx->f8;
    File* f = s->f8;
    u32 state = f->state;
    if (state == 5) {
        Dev* d = f->f1C;
        u32 need = f->size();
        if (d->capacity() >= need && ctx->f8->f8->f1C->count() >= 1) {
            void* o = makeRef(ctx->f0, ctx->f8, 0x18, lbl_1_data_1D978);
            ctx->f8->f10 = o;
        } else {
            void* o = makeRef(ctx->f0, ctx->f8, 1, lbl_1_data_1DAA4);
            ctx->f8->f10 = o;
        }
    } else if (state == 0x12) {
        void* o = makeRef(ctx->f0, s, 1, lbl_1_data_1DB6C);
        ctx->f8->f10 = o;
    } else {
        void* o = makeRef(ctx->f0, s, 0, lbl_1_data_1DA90);
        ctx->f8->f10 = o;
    }
    return 1;
}
