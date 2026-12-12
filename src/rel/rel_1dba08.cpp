// REL unit .text 0x1DBA08..0x1DBD08: build a configuration block on the
// stack, hand it to fn_1_204EF8 and finish initialising arg0.
// fn_1_1DBBF8 fills the block with defaults (the rodata floats at
// lbl_1_rodata_172D0..172E4); fn_1_1DBA08 then overrides the fields listed
// in the retail stores, copies arg1's handle into arg0+0x104 when
// arg1+0xC is set (else records lbl_1_bss_54620 in the block), stores
// arg1+8 at arg0+0x118, calls fn_1_2064B0/fn_1_2064DC with 0, sets the
// byte at arg0+0x120 and calls vtable slots +0x98 and +0xB0. Returns 1.
// Type and member names are local placeholders; the config block is
// accessed by retail offsets.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Config {
    u8 raw[0xD0];
};

struct Obj {
    void** vt;
    u8 pad04[0x104 - 4];
    Rt* f104;       // +0x104
    u8 pad108[0x118 - 0x108];
    s32 f118;       // +0x118
    u8 pad11C[4];
    u8 byte120;     // +0x120
};

struct Arg1 {
    s32 f0;         // +0x00
    s32 f4;         // +0x04
    s32 f8;         // +0x08
    u32 fC;         // +0x0C
    Rt* f10;        // +0x10
};

struct ObjVt {
    u8 pad00[0x98];
    void (*slot98)(void* self, s32 arg);  // +0x98
    u8 pad9C[0xB0 - 0x9C];
    void (*slotB0)(void* self);           // +0xB0
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_204EF8(void* obj, Config* cfg, void* table, f32 value);
void fn_1_2064B0(void* obj, int arg);
void fn_1_2064DC(void* obj, int arg);
void fn_1_1DBBF8(Config* cfg);
extern Rt* lbl_1_bss_54620;
extern f32 lbl_1_rodata_172D0;
extern f32 lbl_1_rodata_172D4;
extern f32 lbl_1_rodata_172D8;
extern f32 lbl_1_rodata_172DC;
extern f32 lbl_1_rodata_172E0;
extern f32 lbl_1_rodata_172E4;
extern f32 lbl_1_rodata_172E8;
extern f32 lbl_1_rodata_172EC;
extern f32 lbl_1_rodata_172F0;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline f32* FP(Config* c, int off) { return (f32*)((u8*)c + off); }
static inline s32* IP(Config* c, int off) { return (s32*)((u8*)c + off); }
static inline u8* BP(Config* c, int off) { return (u8*)c + off; }

extern "C" void fn_1_1DBBF8(Config* c);

extern "C" s32 fn_1_1DBA08(Obj* arg0, Arg1* arg1) {
    Config cfg;
    fn_1_1DBBF8(&cfg);
    f32 v172D4 = lbl_1_rodata_172D4;
    f32 v172D8 = lbl_1_rodata_172D8;
    f32 v172D0 = lbl_1_rodata_172D0;
    f32 v172DC = lbl_1_rodata_172DC;
    f32 v172E4 = lbl_1_rodata_172E4;
    f32 v172E8 = lbl_1_rodata_172E8;
    f32 v172E0 = lbl_1_rodata_172E0;
    f32 v172EC = lbl_1_rodata_172EC;
    f32 v172F0 = lbl_1_rodata_172F0;
    *IP(&cfg, 0x00) = 0xA;
    *FP(&cfg, 0x04) = v172D4;
    *BP(&cfg, 0x08) = 0;
    *FP(&cfg, 0x44) = v172D8;
    *FP(&cfg, 0x48) = v172D8;
    *FP(&cfg, 0x58) = v172DC;
    *FP(&cfg, 0x5C) = v172DC;
    *FP(&cfg, 0x4C) = v172D0;
    *FP(&cfg, 0x50) = v172E0;
    *FP(&cfg, 0x54) = v172E4;
    *FP(&cfg, 0x38) = v172D4;
    *FP(&cfg, 0x3C) = v172D4;
    *FP(&cfg, 0x40) = v172D4;
    *FP(&cfg, 0x2C) = v172D0;
    *FP(&cfg, 0x30) = v172D0;
    *FP(&cfg, 0x34) = v172D0;
    *FP(&cfg, 0x78) = v172E4;
    *FP(&cfg, 0x7C) = v172E8;
    *FP(&cfg, 0x80) = v172EC;
    *FP(&cfg, 0x84) = v172F0;
    if (arg1->fC != 0) {
        Rt* tmp = arg1->f10;
        *IP(&cfg, 0x60) = arg1->f0;
        *IP(&cfg, 0x64) = (s32)arg1->fC;
        keepRef(tmp);
        releaseRef(arg0->f104);
        arg0->f104 = tmp;
    } else {
        *IP(&cfg, 0x60) = arg1->f0;
        *IP(&cfg, 0x68) = (s32)lbl_1_bss_54620;
        *BP(&cfg, 0x6C) = 1;
        *BP(&cfg, 0x6D) = 0;
    }
    *FP(&cfg, 0xB8) = lbl_1_rodata_172D4;
    *FP(&cfg, 0x88) = lbl_1_rodata_172DC;
    *FP(&cfg, 0x8C) = lbl_1_rodata_172DC;
    *FP(&cfg, 0x90) = lbl_1_rodata_172DC;
    *FP(&cfg, 0xBC) = lbl_1_rodata_172D4;
    *FP(&cfg, 0xC0) = lbl_1_rodata_172D4;
    fn_1_204EF8(arg0, &cfg, (void*)&lbl_1_rodata_172DC, lbl_1_rodata_172DC);
    ((ObjVt*)arg0->vt)->slot98(arg0, arg1->f4);
    arg0->f118 = arg1->f8;
    fn_1_2064B0(arg0, 0);
    arg0->byte120 = 1;
    fn_1_2064DC(arg0, 0);
    ((ObjVt*)arg0->vt)->slotB0(arg0);
    return 1;
}

extern "C" void fn_1_1DBBF8(Config* c) {
    f32 f3 = lbl_1_rodata_172D0;
    f32 f2 = lbl_1_rodata_172E4;
    f32 f1 = lbl_1_rodata_172D4;
    f32 f0 = lbl_1_rodata_172E0;
    *FP(c, 0x10) = f3;
    *FP(c, 0x0C) = f3;
    *FP(c, 0x20) = f2;
    *FP(c, 0x1C) = f2;
    *FP(c, 0x18) = f3;
    *FP(c, 0x24) = f3;
    *FP(c, 0x28) = f2;
    *FP(c, 0x14) = f2;
    *IP(c, 0x60) = 0;
    *IP(c, 0x64) = 0;
    *IP(c, 0x68) = 0;
    *BP(c, 0x6C) = 1;
    *BP(c, 0x6D) = 1;
    *BP(c, 0x6E) = 0;
    *IP(c, 0x00) = 0xA;
    *FP(c, 0x04) = f1;
    *BP(c, 0x08) = 0;
    *FP(c, 0x48) = f1;
    *FP(c, 0x44) = f1;
    *FP(c, 0x4C) = f3;
    *FP(c, 0x50) = f0;
    *FP(c, 0x54) = f3;
    *FP(c, 0x38) = f2;
    *FP(c, 0x3C) = f2;
    *FP(c, 0x40) = f2;
    *FP(c, 0x88) = f3;
    *FP(c, 0x8C) = f3;
    *FP(c, 0x90) = f3;
    *FP(c, 0xAC) = f3;
    *FP(c, 0xB0) = f3;
    *FP(c, 0xB4) = f3;
    *FP(c, 0xB8) = f3;
    *FP(c, 0xBC) = f3;
    *FP(c, 0xC0) = f3;
    *FP(c, 0x94) = f3;
    *FP(c, 0x98) = f3;
    *FP(c, 0x9C) = f3;
    *FP(c, 0xA0) = f3;
    *FP(c, 0xA4) = f3;
    *FP(c, 0xA8) = f3;
    *FP(c, 0x2C) = f3;
    *FP(c, 0x30) = f3;
    *FP(c, 0x34) = f3;
    *IP(c, 0x70) = 0;
    *FP(c, 0x58) = f1;
    *FP(c, 0x5C) = f1;
    *BP(c, 0x74) = 0;
    *FP(c, 0x78) = f3;
    *FP(c, 0x7C) = f2;
    *FP(c, 0x80) = f2;
    *FP(c, 0x84) = f2;
    *IP(c, 0xC4) = 0;
    *BP(c, 0xC8) = 1;
}

