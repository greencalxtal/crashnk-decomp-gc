// REL unit .text 0x209000..0x209338: init/clear pair, register gated
// by two byte flags (fn_1_209080) and the timer toggle
// (fn_1_2091C0). Verified against the retail disassembly (the
// fn_1_2091C0 compare is f34 >= f30 via cror eq,gt,eq, not equality;
// fn_8011CE18/fn_80112FA0 take arg0).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b);  // +0x64
};

struct Vt84 {
    u8 pad000[0x84];
    void (*slot84)(void* self, void* a);       // +0x84
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self, void* a);       // +0x80
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self);                // +0x90
    void (*slot94)(void* self);                // +0x94
};

struct Vt2C {
    u8 pad000[0x2C];
    u32 (*slot2C)(void* self);                 // +0x2C
};

struct Arg9000 {
    void** vt;             // +0x00
    u8 pad04[0x20 - 4];
    u8 byte20;             // +0x20
    void* f24;             // +0x24
    void* f28;             // +0x28
    u8 byte2C;             // +0x2C
    u8 pad2D[0x30 - 0x2D];
    f32 f30;               // +0x30
    f32 f34;               // +0x34
    f32 f38;               // +0x38
    f32 f3C;               // +0x3C
    f32 f40;               // +0x40
    f32 f44;               // +0x44
};

struct Arg9080 {
    void* f0;              // +0x00
    u32 f4;                // +0x04
    u8 pad08[0x6C - 8];
    void* f6C;             // +0x6C
    u8 pad70[0xB4 - 0x70];
    f32 fB4;               // +0xB4
    f32 fB8;               // +0xB8
    f32 fBC;               // +0xBC
    f32 fC0;               // +0xC0
    u8 byteC4;             // +0xC4
    u8 byteC5;             // +0xC5
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* arg0);
void fn_80112E94(void* a, void* b);
void fn_80112FA0(void* arg0);
void fn_8011CE18(void* arg0, u8 flag);
void* fn_1_2065CC(int pool);
void* fn_1_2070D8(int pool);
extern u8 lbl_1_bss_5C25C[];
extern f32 lbl_1_rodata_1768C;
extern f32 lbl_1_rodata_17690;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_209000(Arg9000* arg0, u8 flag) {
    arg0->f34 = lbl_1_rodata_1768C;
    fn_8011CE18(arg0, flag);
    ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
}

extern "C" void fn_1_209054(Arg9000* arg0) {
    arg0->f24 = 0;
    arg0->f28 = 0;
    fn_80112FA0(arg0);
}

extern "C" s32 fn_1_209080(Arg9000* arg0, Arg9080* arg1) {
    if (arg0->byte20 != 0 || arg1->f0 == 0)
        return 0;
    if (arg1->byteC4 != 0) {
        arg0->f24 = fn_1_2065CC((int)fn_8005A8B4(arg0));
        if (arg1->f4 == 0)
            arg1->f4 = (u32)arg1->f0;
        Rt* o = (Rt*)arg0->f24;
        ((Vt84*)o->vt)->slot84(o, (char*)arg1 + 4);
        releaseRef(o);
    }
    if (arg1->byteC5 != 0) {
        arg0->f28 = fn_1_2070D8((int)fn_8005A8B4(arg0));
        arg1->f6C = arg0;
        Rt* o = (Rt*)arg0->f28;
        ((Vt80*)o->vt)->slot80(o, (char*)arg1 + 0x6C);
        releaseRef(o);
    }
    fn_80112E94(arg1->f0, arg0);
    arg0->f38 = arg1->fB4;
    arg0->f3C = arg1->fB8;
    arg0->f40 = arg1->fBC;
    arg0->f44 = arg1->fC0;
    return 1;
}

extern "C" s32 fn_1_2091C0(Arg9000* arg0, f32 farg0) {
    arg0->f34 = arg0->f34 + farg0;
    if (!(arg0->f34 < arg0->f30)) {
        arg0->f34 = lbl_1_rodata_1768C;
        if (arg0->byte2C != 0) {
            f32 rnd = (f32)(s32)(((Vt2C*)*(void***)lbl_1_bss_5C25C)->slot2C(lbl_1_bss_5C25C)) / lbl_1_rodata_17690;
            arg0->f30 = (arg0->f44 - arg0->f40) * rnd + arg0->f40;
            Rt* o = (Rt*)arg0->f24;
            if (o != 0)
                ((Vt90*)o->vt)->slot94(o);
        } else {
            f32 rnd = (f32)(s32)(((Vt2C*)*(void***)lbl_1_bss_5C25C)->slot2C(lbl_1_bss_5C25C)) / lbl_1_rodata_17690;
            arg0->f30 = (arg0->f3C - arg0->f38) * rnd + arg0->f38;
            Rt* o = (Rt*)arg0->f24;
            if (o != 0)
                ((Vt90*)o->vt)->slot90(o);
        }
        arg0->byte2C = (arg0->byte2C == 0);
    }
    return 1;
}
