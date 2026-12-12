// REL unit .text 0x16A238..0x16A744: smoothing helpers and the
// fn_1_16A300 constructor. fn_1_16A238 eases +4/+0 toward a clamped
// delta (3/4 decay plus quarter correction) and accumulates at
// +0x1C; fn_1_16A2A0 accumulates at +0x20; fn_1_16A2B0 converts the
// accumulators to per-1000 rates when the timestamp passes the
// previous stamp by more than 0x7D0. fn_1_16A300 builds the object:
// two 12-byte node-pool rings through allocator slot 0x1C, an 0xA0
// blob through fn_1_1776D0, and a sound object via fn_1_176E10
// (when the stack pair equals lbl_1_bss_490A0) or an 0x8C object
// probing slot 0x10, finished through fn_1_16A794.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern s32 fn_1_16A794(void* holder, void* obj, s32 a, s32 b);
extern void* fn_1_176E10(void* obj, void* holder, void* pair);
extern void* fn_1_1776D0(void* holder, void* holder2, s32 flag);
extern char lbl_1_data_1E204;
extern char lbl_1_data_1E228;
}

struct Rel16A238Pair {
    s32 f0;
    u16 f4;
};

extern "C" Rel16A238Pair lbl_1_bss_490A0;

struct Rel16A238Big {
    u8 pad0[4];
    void* f4;
    u8 pad8[8];
    s32 f10;
};

extern "C" Rel16A238Big* lbl_1_bss_49064;

struct Rel16A238Smooth {
    s32 f0;
    s32 f4;
    u32 f8;
    u32 fC;
    s32 f10;
    s32 f14;
    u32 f18;
    s32 f1C;
    s32 f20;
};

struct Rel16A300Pool {
    void* f0;        // 0x00 holder
    void* f4;        // 0x04 pool base
    void* f8;        // 0x08 head
    void* fC;        // 0x0C (base+0xC)
    void* f10;       // 0x10 head copy
    s32 f14;         // 0x14
    s32 f18;         // 0x18 count
};

struct Rel16A300Wrap {
    void* f0;        // 0x00 holder
    void* f4;        // 0x04 pool
    void* f8;        // 0x08
};

struct Rel16A300Obj {
    void* f0;        // 0x00 holder
    s32 f4;          // 0x04
    u8 pad8[4];
    s32 fC;          // 0x0C
    void* f10;       // 0x10 wrap
    s32 f14;         // 0x14
    s32 f18;         // 0x18
    s32 f1C;         // 0x1C
    s32 f20;         // 0x20
    s32 f24;         // 0x24
    s32 f28;         // 0x28
    Rel16A300Pool* f2C;   // 0x2C pool2
    void* f30;       // 0x30 blob
    s32 f34;         // 0x34
    s32 f38;         // 0x38
    void* f3C;       // 0x3C
};

typedef void* (*Rel16A300Alloc)(void* holder, u32 size);
typedef u8 (*Rel16A300Slot10)(void* obj);
#define REL16A300_ALLOC(holder, size) \
    ((Rel16A300Alloc)(*(void***)holder)[0x1C / 4])(holder, size)

static void Rel16A300BuildPool(Rel16A300Pool* pool, void* holder, s32 count) {
    char* base;
    char* node;
    s32 i;
    s32 off;
    pool->f0 = holder;
    pool->f18 = count;
    pool->f14 = 0;
    pool->f4 = REL16A300_ALLOC(holder, (count + 2) * 0xC);
    base = (char*)pool->f4;
    pool->f10 = base;
    *(void**)base = base;
    *(void**)(base + 4) = base;
    pool->f8 = base;
    i = 1;
    off = 0xC;
    for (;;) {
        if (!(i < count + 2)) {
            break;
        }
        i++;
        node = base + off;
        *(void**)node = node + 0xC;
        off += 0xC;
        *(void**)(node + 4) = node - 0xC;
    }
    *(void**)(base + 0x10) = base + count * 0xC + 0xC;
    *(void**)(base + count * 0xC + 0xC) = base + 0xC;
    pool->fC = base + 0xC;
}

extern "C" void fn_1_16A238(Rel16A238Smooth* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 delta = arg2 - arg3;
    if (delta < 0) {
        delta = 0;
    }
    self->f4 = (self->f4 * 3) / 4 + (delta - self->f14) / 4;
    self->f14 = delta;
    self->f0 = delta / 4 + (self->f0 * 3) / 4;
    self->f1C = self->f1C + arg1;
}

extern "C" void fn_1_16A2A0(Rel16A238Smooth* self, s32 arg1) {
    self->f20 = self->f20 + arg1;
}

extern "C" void fn_1_16A2B0(Rel16A238Smooth* self, u32 arg1) {
    u32 prev = self->f18;
    if (arg1 > prev + 0x7D0) {
        self->fC = (self->f20 * 0x3E8) / (arg1 - prev);
        self->f20 = 0;
        self->f8 = (self->f1C * 0x3E8) / (arg1 - self->f18);
        self->f1C = 0;
        self->f18 = arg1;
    }
}

extern "C" void* fn_1_16A300(Rel16A300Obj* self, void* holder, s32 arg2, s32 arg3, s32 arg4,
                             s32 arg5, s32 arg6, s32 arg7, Rel16A238Pair* pair) {
    Rel16A238Big* big = lbl_1_bss_49064;
    s32 flag = 1;
    void* r;
    Rel16A300Wrap* wrap;
    if (pair->f0 == lbl_1_bss_490A0.f0 && pair->f4 == lbl_1_bss_490A0.f4) {
        flag = 0;
    }
    self->f0 = holder;
    self->f4 = 1;
    self->fC = arg5;
    self->f18 = arg4;
    self->f1C = 0x14;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f34 = 0;
    self->f38 = arg3;
    big->f4 = self;
    r = REL16A300_ALLOC(holder, 0xA0);
    if (r != 0) {
        r = fn_1_1776D0(holder, holder, flag);
    }
    self->f3C = r;
    wrap = (Rel16A300Wrap*)REL16A300_ALLOC(holder, 0xC);
    if (wrap != 0) {
        Rel16A300Pool* pool1;
        wrap->f0 = holder;
        wrap->f8 = 0;
        pool1 = (Rel16A300Pool*)REL16A300_ALLOC(holder, 0x1C);
        if (pool1 != 0) {
            Rel16A300BuildPool(pool1, holder, 1);
            wrap->f4 = pool1;
        }
    }
    self->f10 = wrap;
    if (pair->f0 == lbl_1_bss_490A0.f0 && pair->f4 == lbl_1_bss_490A0.f4) {
        r = REL16A300_ALLOC(holder, 0x98);
        if (r != 0) {
            r = fn_1_176E10(r, holder, pair);
        }
        self->f14 = fn_1_16A794(holder, r, arg6, arg7);
    } else {
        void* o = REL16A300_ALLOC(holder, 0x8C);
        if (o != 0) {
            *(void**)o = 0;
            *(void**)((char*)o + 4) = &lbl_1_data_1E228;
            *(void**)((char*)o + 4) = &lbl_1_data_1E204;
        }
        if (((Rel16A300Slot10)(*(void***)((char*)o + 4))[0x10 / 4])(o) == 0) {
            self->f4 = 0;
        }
        self->f14 = fn_1_16A794(holder, o, arg6, arg7);
        big->f10 = self->f14;
    }
    {
        Rel16A300Pool* pool2 = (Rel16A300Pool*)REL16A300_ALLOC(holder, 0x1C);
        if (pool2 != 0) {
            Rel16A300BuildPool(pool2, holder, arg2);
        }
        self->f2C = pool2;
    }
    self->f30 = REL16A300_ALLOC(holder, arg3 * 0xC);
    return self;
}
