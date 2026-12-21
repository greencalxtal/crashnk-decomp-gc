// REL unit .text 0xC150..0xDA84 (boot/shell: network-style bit-stream
// message handlers; auto unit tu_00c150).
//
// All three functions read from a bit stream object (data pointer at +4,
// bit position at +0xC, bit limit at +0x10). Retail inlines a byte-wise bit
// copier for every field: it assembles the value low bit first and returns 0
// without consuming anything when the read would run past the limit. The
// retail temporaries are big-endian words that are byte-swapped afterwards,
// which nets out to the plain low-bit-first value, so the helper below
// returns that value directly (no dependence on host byte order).
//
//   fn_1_C150: read one flag bit into self+5, then queue self on the queue
//              pointed to by self+8 (fn_1_9550 appends one entry).
//   fn_1_C1C0: read a 6-bit magnitude and a sign bit into self+8, queue self
//              on the queue at self+0x10, then (when the shell singleton
//              lbl_1_bss_12C5C exists) dispatch on the value 0..7 to switch
//              scene/camera/UI state through the engine singletons.
//   fn_1_C6A8: read a race-setup record (3,5,5,4,5,4,6,5,10,1,32,6,5,5,5,1,1
//              bits plus a per-slot 6-bit list), store it in self+0x48..0x88,
//              queue self at self+0xD0 and, when the manager is in state 7 and
//              the track or mode changed, reset the manager's pending queues.
//
// Names are placeholders: only offsets and call targets are verified from
// retail (build/GCNE7D/main_rel/asm/auto/tu_00c150.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct BitStream {
    u8 pad0[4];
    u8* data;   // 0x04
    u8 pad8[4];
    u32 pos;    // 0x0C
    u32 limit;  // 0x10
};

struct VT {
    void* v[4];
    void (*slot10)(void*);  // 0x10
};

struct Obj {
    u8 pad0[4];
    VT* vt;     // 0x04
    u8 pad8[0x24];
    u8 f2C;     // 0x2C
    u8 pad2D[0xF];
    u8 f3C;     // 0x3C
};

struct Mgr {
    u8 pad0[0x4C];
    s32 f4C;       // 0x4C
    u8 pad50[0x10];
    s32 f60;       // 0x60
    s32 f64;       // 0x64
    u8 pad68[4];
    void* q6C;     // 0x6C
    u8 pad70[0x1D];
    u8 f8D;        // 0x8D
    u8 pad8E[2];
    void* q90;     // 0x90
    u8 pad94[0xE8];
    s32 f17C;      // 0x17C
    s32 f180;      // 0x180
    s32 f184;      // 0x184
};

struct Msg5 {
    u8 pad0[5];
    u8 f5;
    u8 pad6[2];
    void* q8;      // 0x08
};

struct Msg6 {
    u8 pad0[4];
    u32 f4;
    s32 f8;        // 0x08
    u8 padC[4];
    void* q10;     // 0x10
};

struct Race {
    u8 pad0[0x40];
    u32 f40;
    u8 pad44[4];
    u32 f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74;
    u8 f78;
    u8 pad79[3];
    u32 f7C;
    u8 f80, f81;
    u8 pad82[2];
    u32 f84;
    u8 f88;
    u8 pad8C[0x44];
    void* qD0;     // 0xD0
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_4AD4;
extern void* lbl_1_bss_7178;
extern Obj* lbl_1_bss_84C0;
extern void* lbl_1_bss_C50C;
extern u32 lbl_1_bss_12C5C;
extern void* lbl_1_bss_1ED2C;
extern s32 lbl_1_data_1DB0;
extern u8 lbl_1_data_1DB4;

void fn_1_9550(void* queue, void* value);
void fn_1_E477C(void*, int);
void fn_1_E7B84(void*);
void* fn_1_258D0(void*);
void fn_1_25AC4(void*, int);
void* fn_1_258D8(void*);
void fn_1_2614C(void*, int);
void fn_1_4E1C4(u32);
void fn_1_10B60(void*);
void fn_1_1073C(void*, int);
void fn_1_1F28EC(int);
void fn_1_13D38(void*, int);
void fn_1_139D4(void*, void*);
void fn_1_13A54(void*);
void fn_1_104860(void*);
void fn_1_3C454(void*, void*);
void fn_1_3C49C(void*);
void fn_1_104020(void*);
void fn_1_102F00(void*);
void fn_1_10476C(void*);
void fn_1_103B9C(void*);
void fn_1_20A74(void*);
void fn_1_80D70(void*, int, u32);
}

static u8 readBit(BitStream* bs) {
    u32 pos = bs->pos;
    if (pos + 1 > bs->limit) {
        return 0;
    }
    bs->pos = pos + 1;
    return (u8)((bs->data[pos >> 3] & (1 << (pos & 7))) != 0);
}

static u32 readBits(BitStream* bs, u32 n) {
    u32 pos = bs->pos;
    if (pos + n > bs->limit) {
        return 0;
    }
    u32 out = 0;
    for (u32 k = 0; k < n; k++) {
        u32 bit = (bs->data[(pos + k) >> 3] >> ((pos + k) & 7)) & 1;
        out |= bit << k;
    }
    bs->pos = pos + n;
    return out;
}

extern "C" void fn_1_C150(Msg5* self, BitStream* bs) {
    self->f5 = readBit(bs);
    fn_1_9550(self->q8, self);
}

extern "C" void fn_1_C1C0(Msg6* self, BitStream* bs) {
    s32 v = (s32)readBits(bs, 6);
    if (readBit(bs) != 0) {
        v = -v;
    }
    self->f8 = v;
    fn_1_9550(self->q10, self);
    if (lbl_1_bss_12C5C == 0) {
        return;
    }
    Obj* o = *(Obj**)((u8*)lbl_1_bss_84C0 + 0x10);
    if ((u32)v > 7) {
        return;
    }
    Mgr* m = (Mgr*)lbl_1_bss_28B0;
    switch (v) {
    case 0:
        fn_1_E477C(lbl_1_bss_3AEC0, 0);
        o->vt->slot10(o);
        fn_1_25AC4(fn_1_258D0(lbl_1_bss_84C0), 0);
        fn_1_2614C(fn_1_258D8(lbl_1_bss_84C0), 0);
        o->f3C = 1;
        fn_1_4E1C4(lbl_1_bss_12C5C);
        break;
    case 1:
        fn_1_10B60(lbl_1_bss_4604);
        fn_1_1073C(lbl_1_bss_4604, 1);
        fn_1_1F28EC(1);
        fn_1_13D38(lbl_1_bss_4AD4, 1);
        ((Obj*)lbl_1_bss_4604)->f2C = 1;
        fn_1_139D4(lbl_1_bss_4AD4, lbl_1_bss_4604);
        break;
    case 3:
        fn_1_104860(lbl_1_bss_43CDC);
        ((Obj*)lbl_1_bss_4604)->f2C = 0;
        fn_1_3C454(lbl_1_bss_C50C, lbl_1_bss_4604);
        fn_1_10B60(lbl_1_bss_4604);
        fn_1_1073C(lbl_1_bss_4604, m->f4C);
        fn_1_1F28EC(m->f4C);
        fn_1_13D38(lbl_1_bss_4AD4, m->f4C);
        fn_1_E477C(lbl_1_bss_3AEC0, 1);
        fn_1_E7B84(lbl_1_bss_3AEC0);
        fn_1_13A54(lbl_1_bss_4AD4);
        break;
    case 5:
        if (m->f180 == 5) {
            fn_1_E477C(lbl_1_bss_3AEC0, 1);
            fn_1_E7B84(lbl_1_bss_3AEC0);
            fn_1_104020(lbl_1_bss_43CDC);
        }
        fn_1_102F00(lbl_1_bss_43CDC);
        break;
    case 6:
        if (m->f180 == 0 && m->f184 == 0) {
            fn_1_102F00(lbl_1_bss_43CDC);
        }
        fn_1_10476C(lbl_1_bss_43CDC);
        o->vt->slot10(o);
        o->f3C = 0;
        fn_1_25AC4(fn_1_258D0(lbl_1_bss_84C0), 1);
        fn_1_2614C(fn_1_258D8(lbl_1_bss_84C0), 1);
        break;
    case 7:
        fn_1_E477C(lbl_1_bss_3AEC0, 0);
        fn_1_3C49C(lbl_1_bss_C50C);
        fn_1_25AC4(fn_1_258D0(lbl_1_bss_84C0), 0);
        fn_1_2614C(fn_1_258D8(lbl_1_bss_84C0), 0);
        o->f3C = 1;
        break;
    }
}

extern "C" void fn_1_C6A8(Race* self, BitStream* bs) {
    u32 old40 = self->f40;
    u32 a = readBits(bs, 3);
    u32 b = readBits(bs, 5);
    u32 c = readBits(bs, 5);
    u32 d = readBits(bs, 4);
    u32 e = readBits(bs, 5);
    u32 count = readBits(bs, 4);
    u32 g = readBits(bs, 6);
    u32 h = readBits(bs, 5);
    u32 i = readBits(bs, 10);
    u32 j = readBit(bs);
    u32 k = readBits(bs, 32);
    u32 l = readBits(bs, 6);
    u32 m5 = readBits(bs, 5);
    u32 n5 = readBits(bs, 5);
    u32 o5 = readBits(bs, 5);
    u32 p = readBit(bs);
    u32 q = readBit(bs);
    for (u32 slot = 0; (s32)slot < (s32)count; slot++) {
        u32 v = readBits(bs, 6);
        fn_1_80D70(lbl_1_bss_1ED2C, (int)slot, v);
    }
    self->f48 = b;
    self->f4C = c;
    self->f50 = d;
    self->f54 = e;
    self->f58 = count;
    self->f5C = l;
    self->f60 = m5;
    self->f64 = n5;
    self->f68 = o5;
    self->f6C = g;
    self->f70 = h;
    self->f74 = i;
    self->f78 = (u8)j;
    self->f7C = k;
    self->f80 = (u8)p;
    self->f81 = 0;
    self->f84 = a;
    self->f88 = (u8)q;
    // Retail passes a third argument (the zero just stored at +0x81); the
    // queue append ignores it.
    fn_1_9550(self->qD0, self);
    Mgr* mgr = (Mgr*)lbl_1_bss_28B0;
    if (mgr->f60 == 7 && (mgr->f17C != (s32)c || a != old40)) {
        mgr->f64 = lbl_1_data_1DB0;
        fn_1_9550(mgr->q6C, (u8*)mgr + 0x5C);
        mgr->f8D = lbl_1_data_1DB4;
        fn_1_9550(mgr->q90, (u8*)mgr + 0x88);
        fn_1_103B9C(lbl_1_bss_43CDC);
        fn_1_20A74(lbl_1_bss_7178);
    }
}
