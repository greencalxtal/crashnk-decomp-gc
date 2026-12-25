// REL unit .text 0xBA650..0xBA84C (weapons: missile item).
//
// fn_1_BA650 runs the fn_1_B7744 base constructor with the incoming
// arguments, stores the vtable pair at lbl_1_data_11218 / +0x10, clears the
// +0xB0..+0xBC fields, creates the missile sound/effect object at +0x74
// through fn_1_231B68, the linked object at +0x70 through fn_1_9C624, copies
// the transform fields from the +0x78 sub-object into +0x50/+0x60..+0x6C and
// hands them to fn_1_2D77C. fn_1_BA7A0 is the deleting destructor: vtable pair,
// fn_1_2D78C, virtual slot 0x30 on +0x70, fn_1_230F80 on +0x74, base destroy
// and fn_80006E00 when the signed short flag is positive.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ba650.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct Obj {
    void* unk0;    // 0x00
    void* vt;      // 0x04
    u8 pad8[0x30 - 0x8];
    void* vt30;    // 0x30
    u8 pad34[0x50 - 0x34];
    f32 f50;       // 0x50
    u8 pad54[0x60 - 0x54];
    f32 f60;       // 0x60
    f32 f64;       // 0x64
    f32 f68;       // 0x68
    f32 f6C;       // 0x6C
    void* s70;     // 0x70
    void* s74;     // 0x74
    u8 pad78[0xB0 - 0x78];
    f32 fB0;       // 0xB0
    f32 fB4;       // 0xB4
    u8 bB8;        // 0xB8
    u8 bB9;        // 0xB9
    u8 padBA[2];
    u32 uBC;       // 0xBC
};

struct Sub78 {
    u8 pad0[0x2C];
    void* p2C;     // 0x2C
};

struct Outer78 {
    u8 pad0[0x78];
    Sub78* s;      // 0x78
};

struct Inner94 {
    u8 pad0[0x40];
    f32 f40;       // 0x40
    u8 pad44[0x50 - 0x44];
    f32 f50;       // 0x50
    f32 f54;       // 0x54
    f32 f58;       // 0x58
    f32 f5C;       // 0x5C
};

extern "C" {
extern char lbl_1_data_11210[];
extern char lbl_1_data_11218[];
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_967C;
extern f32 lbl_1_rodata_15248;
extern f32 lbl_1_rodata_1524C;
extern f32 lbl_1_rodata_15250;
extern f32 lbl_1_rodata_15254;

void fn_1_B7744(void* self, void* a2, s32 a3, void* a4, s32 a5, s32 a6,
                void* a7, f32 f1, f32 f2);
void fn_1_B77C4(void* self, s32 a);
void* fn_1_231B68(void* mgr, char* name, void* a, f32* block, void** addr,
                  s32 one, f32 x, f32 y);
void* fn_1_9C624(void* a, void* b, void* c);
void fn_1_2D77C(void* mgr, void* obj, f32 a, f32 b, f32 c, f32 d);
void fn_1_2D78C(void* mgr);
void fn_1_230F80(void* mgr, void* obj);
void fn_80006E00(void* p);

void* fn_1_BA650(Obj* self, void* a2, void* a3, void* a4) {
    fn_1_B7744(self, a2, 0x25, a3, 0xE, 8, a4, lbl_1_rodata_15248,
               lbl_1_rodata_1524C);
    self->vt = lbl_1_data_11218;
    self->vt30 = lbl_1_data_11218 + 0x10;
    self->fB0 = lbl_1_rodata_15250;
    self->fB4 = lbl_1_rodata_15250;
    self->bB8 = 1;
    self->bB9 = 1;
    self->uBC = 0;
    f32 block[3];
    block[0] = lbl_1_rodata_15250;
    block[1] = lbl_1_rodata_15250;
    block[2] = lbl_1_rodata_15250;
    self->s74 = fn_1_231B68(lbl_1_bss_60E68, lbl_1_data_11210, a3, block,
                           &lbl_1_bss_60E68, 1, lbl_1_rodata_1524C,
                           lbl_1_rodata_15254);
    self->s70 = fn_1_9C624(self->unk0, self->s74, self);

    Inner94* in = *(Inner94**)(*(char**)((Outer78*)a4)->s->p2C + 0x94);
    self->f50 = in->f40;
    self->f60 = in->f50;
    self->f64 = in->f54;
    self->f68 = in->f58;
    self->f6C = in->f5C;
    fn_1_2D77C(lbl_1_bss_967C, in, in->f50, in->f54, in->f58, in->f5C);
    return self;
}

void* fn_1_BA7A0(Obj* self, s16 flag) {
    if (self != 0) {
        self->vt = lbl_1_data_11218;
        self->vt30 = lbl_1_data_11218 + 0x10;
        fn_1_2D78C(lbl_1_bss_967C);
        void** obj = (void**)self->s70;
        void** vt = (void**)*obj;
        void (*fn)(void*) = (void (*)(void*))vt[0x30 / 4];
        fn(obj);
        fn_1_230F80(lbl_1_bss_60E68, self->s74);
        self->s74 = 0;
        fn_1_B77C4(self, 0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
}
