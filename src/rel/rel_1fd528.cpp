// REL unit .text 0x1FD528..0x1FDCF8: rand-pair generator
// (fn_1_1FD528), gated dispatch (fn_1_1FD644), matrix copy
// (fn_1_1FD6F4/fn_1_1FD7F8), slot74 configuration (fn_1_1FD884/
// fn_1_1FDA04) and registration (fn_1_1FDBD4). Verified against
// the retail disassembly (fn_8005A5AC takes (obj, *meta-global);
// slot 0x74 on the f7C object takes four extra args).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);        // +0x74
    void (*slot78)(void* self, s32 a);        // +0x78
};

struct Vt74x {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a, s32 b, s32 c, s32 d); // +0x74
};

struct Vt1C {
    u8 pad000[0x1C];
    void* (*slot1C)(void* self, s32 a);       // +0x1C
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b); // +0x64
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x20 - 4];
    s32 f20;          // +0x20
    f32 f24;          // +0x24
    f32 f28;          // +0x28
    f32 f2C;          // +0x2C
    f32 f30;          // +0x30
    f32 f34;          // +0x34
    f32 f38;          // +0x38
    f32 f3C;          // +0x3C
    f32 f40;          // +0x40
    f32 f44;          // +0x44
    f32 f48;          // +0x48
    f32 f4C;          // +0x4C
    f32 f50;          // +0x50
    f32 f54;          // +0x54
    f32 f58;          // +0x58
    Rt* f5C;          // +0x5C
    Rt* f60;          // +0x60
    Rt* f64; // +0x64
    Rt* f68;          // +0x68
    Rt* f6C;          // +0x6C
    Rt* f70;          // +0x70
    Rt* f74;          // +0x74
    Rt* f78;          // +0x78
    Rt* f7C;          // +0x7C
    Rt* f80;          // +0x80
};

struct Arg44 {
    u8 pad00[0x3C];
    s32 f3C;   // +0x3C
};

struct Glob730 {
    u8 pad00[0x54];
    u32 f54;   // +0x54
    u8 pad58[0x60 - 0x58];
    u32 f60;   // +0x60
};

extern "C" {
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_80112E94(void* a, void* b);
void* fn_80100948(void* a, void* b, s32 c);
void fn_801361BC(void* self, void* meta, void* fn, void* slot);
void* fn_1_136A10(u32 pool, s32 flag);
void* fn_1_1FCDDC(void* mem, void* pool);
void fn_1_1FBF08();
void fn_1_1FECE8(void* slot, void* fn, s32 arg);
void fn_1_1FDF34(void* a, void* b);
s32 rand();
extern u8 lbl_1_bss_5AE38;
extern void* lbl_1_bss_5A928;
extern void* lbl_8023F728;
extern Glob730* lbl_1_bss_730;
extern void* lbl_1_bss_5B204;
extern u8 lbl_1_bss_5AE2C[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void call74Seq(Self* arg0) {
    *(f32*)((char*)arg0->f60 + 0x10) = arg0->f28;
    ((Vt74*)arg0->f68->vt)->slot74(arg0->f68, 1);
    ((Vt74*)arg0->f6C->vt)->slot74(arg0->f6C, 0);
    ((Vt74*)arg0->f70->vt)->slot74(arg0->f70, 0);
    ((Vt74*)arg0->f74->vt)->slot74(arg0->f74, 1);
    ((Vt74*)arg0->f78->vt)->slot74(arg0->f78, 4);
    ((Vt74*)arg0->f78->vt)->slot78(arg0->f78, 5);
    ((Vt74x*)arg0->f7C->vt)->slot74(arg0->f7C, 1, 1, 1, 0);
    ((Vt74*)arg0->f80->vt)->slot74(arg0->f80, 0);
    Rt* v = arg0->f5C;
    *(f32*)((char*)v + 4) = arg0->f30;
    *(f32*)((char*)v + 8) = arg0->f34;
    *(f32*)((char*)v + 0xC) = arg0->f38;
    *(f32*)((char*)v + 0x10) = arg0->f3C;
    *(f32*)((char*)v + 0x14) = arg0->f40;
    *(f32*)((char*)v + 0x18) = -arg0->f44;
    *(f32*)((char*)v + 0x1C) = -arg0->f48;
    *(f32*)((char*)v + 0x20) = -arg0->f4C;
    *(f32*)((char*)v + 0x24) = arg0->f44;
    *(f32*)((char*)v + 0x28) = arg0->f48;
    *(f32*)((char*)v + 0x2C) = arg0->f4C;
}

extern "C" void fn_1_1FD528(f32* arg0, f32* arg1) {
    if (arg0[0] > -0.99f && arg0[0] < 0.99f && arg0[1] > -0.99f && arg0[1] < 0.99f) {
        f32 r1 = (f32)rand();
        f32 t = 2.0f * r1 / 32767.0f;
        arg1[0] = t - 1.0f;
        arg1[1] = (2.0f * (f32)rand() / 32767.0f) - 1.0f;
        return;
    }
    arg1[0] = 0.0f;
    arg1[1] = 0.0f;
}

extern "C" s32 fn_1_1FD644(u32 arg0, u32 arg1) {
    if (lbl_1_bss_5AE38 != 0)
        return 0;
    u32 var31 = 0;
    if (arg0 != 0 && fn_8005A5AC((void*)arg0, lbl_8023F728) != 0)
        var31 = arg0;
    u32 var3 = 0;
    if (arg1 != 0 && fn_8005A5AC((void*)arg1, lbl_1_bss_5A928) != 0)
        var3 = arg1;
    fn_1_1FDF34((void*)var3, (void*)var31);
    return 0;
}

extern "C" void fn_1_1FDA04(Self* arg0);

extern "C" s32 fn_1_1FD6F4(Self* arg0, Arg44* arg1) {
    Rt* o = *(Rt**)((char*)arg1 + 0x38);
    if (o != 0) {
        ((Vt64*)o->vt)->slot64(o, 0x40, 1);
        ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
        fn_80112E94(o, arg0);
    }
    arg0->f28 = *(f32*)((char*)arg1 + 4);
    arg0->f2C = *(f32*)((char*)arg1 + 8);
    arg0->f30 = *(f32*)((char*)arg1 + 0xC);
    arg0->f34 = *(f32*)((char*)arg1 + 0x10);
    arg0->f38 = *(f32*)((char*)arg1 + 0x14);
    arg0->f3C = *(f32*)((char*)arg1 + 0x18);
    arg0->f40 = *(f32*)((char*)arg1 + 0x1C);
    arg0->f44 = *(f32*)((char*)arg1 + 0x20);
    arg0->f48 = *(f32*)((char*)arg1 + 0x24);
    arg0->f4C = *(f32*)((char*)arg1 + 0x28);
    arg0->f50 = *(f32*)((char*)arg1 + 0x2C);
    arg0->f54 = *(f32*)((char*)arg1 + 0x30);
    arg0->f58 = *(f32*)((char*)arg1 + 0x34);
    arg0->f20 = arg1->f3C;
    arg0->f24 = *(f32*)((char*)arg1 + 0);
    fn_1_1FDA04(arg0);
    return 1;
}

extern "C" s32 fn_1_1FD7F8(Self* arg0, Arg44* arg1) {
    arg0->f28 = *(f32*)((char*)arg1 + 4);
    arg0->f2C = *(f32*)((char*)arg1 + 8);
    arg0->f30 = *(f32*)((char*)arg1 + 0xC);
    arg0->f34 = *(f32*)((char*)arg1 + 0x10);
    arg0->f38 = *(f32*)((char*)arg1 + 0x14);
    arg0->f3C = *(f32*)((char*)arg1 + 0x18);
    arg0->f40 = *(f32*)((char*)arg1 + 0x1C);
    arg0->f44 = *(f32*)((char*)arg1 + 0x20);
    arg0->f48 = *(f32*)((char*)arg1 + 0x24);
    arg0->f4C = *(f32*)((char*)arg1 + 0x28);
    arg0->f50 = *(f32*)((char*)arg1 + 0x2C);
    arg0->f54 = *(f32*)((char*)arg1 + 0x30);
    arg0->f58 = *(f32*)((char*)arg1 + 0x34);
    call74Seq(arg0);
    return 1;
}

extern "C" void fn_1_1FD884(Self* arg0) {
    call74Seq(arg0);
}

extern "C" void fn_1_1FDA04(Self* arg0) {
    void* poolObj = fn_1_136A10(lbl_1_bss_730->f54, 1);
    void* v = ((Vt1C*)*(void***)poolObj)->slot1C(poolObj, 0x40);
    if (v != 0)
        v = fn_1_1FCDDC(v, poolObj);
    arg0->f5C = (Rt*)v;
    call74Seq(arg0);
}

extern "C" void fn_1_1FDBD4() {
    *(u32*)(lbl_1_bss_5AE2C + 4) = 0xFFFF;
    *(u32*)(lbl_1_bss_5AE2C + 8) = 0xFFFF;
    Rt* sp8 = (Rt*)fn_80100948((void*)lbl_1_bss_730->f60, lbl_1_bss_5AE2C, 0x10000);
    if (lbl_1_bss_5A928 == 0 || (((*(u32*)((char*)lbl_1_bss_5A928 + 0x24)) & 4) == 0))
        fn_1_1FBF08();
    fn_801361BC(sp8, lbl_1_bss_5A928, (void*)fn_1_1FD644, &lbl_1_bss_5A928);
    releaseRef(sp8);
    lbl_1_bss_5B204 = (void*)fn_1_1FD528;
    fn_1_1FECE8(&lbl_1_bss_5B204, (void*)fn_1_1FD528, 0);
}
