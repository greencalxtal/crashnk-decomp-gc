// REL unit .text 0x250C70..0x250FA0 (from tu_250c70).
//
// fn_1_250C70(arg0, arg1): SphericalPrimitive serialize.
//   BEGIN_PRIMITIVE/SphericalPrimitive chained via fn_1_2561E8
//   (returns arg1), fn_1_256DA8(arg1, *(arg0+0x14)) (2-arg; m2c
//   dropped the chain self), pops with fn_1_2528AC(&sp,-1),
//   fn_1_256A7C(arg1,0). Depth inc/dec at arg1+0x78 around
//   fn_1_24C418(arg0,arg1,old). RADIUS float:
//   fn_1_256BC8(arg1, *(f32*)(*(arg0+0x150)+0x1E0)) (r3 is the
//   2561E8 chain return, r4 is the object whose +0x1E0 loads f1 -
//   m2c swapped them). fn_1_24C39C(arg0,arg1). END_PRIMITIVE
//   with flag 1.
// fn_1_250DBC(arg0, arg1): parse. fn_1_255FD4(arg1, arg0+0x18);
//   fn_1_2417E0(arg0, arg0+0x18); fn_1_24C69C(arg0,arg1).
//   RADIUS via fn_1_25585C/252930, float fn_1_255EA8(arg1,&sp10).
//   Def struct at sp+0x30: {1, radius (ro193EC stored first at
//   +0x34 then overwritten by the read radius - final value is
//   the radius), pad, 12 floats +0x40.. from lbl_1_bss_68C00 then
//   overwritten by arg0 +0x100..+0x12C, +0x80 = ro193EC then
//   arg0+0xF8}. *(arg0+0x150) = fn_1_2919C0(
//   *(*(arg0+0xF4)+0x100), &def) (2-arg; f2..f13 are struct-init
//   leftovers). *(*(arg0+0x150)+0x54) = *(arg0+0x140);
//   fn_1_24C62C(arg0,arg1,*(arg0+0x150)). END_PRIMITIVE flag 0.
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/offsets/stores;
// scheduling differs. The dead first stores into the def struct
// at +0x34/+0x40 are written once with their final values.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_rodata_193B0[];
extern char lbl_1_rodata_193C4[];
extern char lbl_1_rodata_193D4[];
extern char lbl_1_rodata_193DC[];
extern f32 lbl_1_rodata_193EC;
extern f32 lbl_1_bss_68C00[];

void fn_1_252930(void* out, char* str, s32 n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, s32 n);
void fn_1_256A7C(void* self, s32 n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 v);
void fn_1_24C418(void* arg0, void* arg1, s32 depth);
void fn_1_24C39C(void* arg0, void* arg1);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_24C69C(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2919C0(void* self, void* cs);
void fn_1_24C62C(void* a, void* b, void* c);
}

struct DefStruct {
    s32 f0;      // 0x00 type = 1
    f32 radius;  // 0x04
    f32 pad8;    // 0x08
    char padC[0x34];
    f32 vec10[12];  // 0x40
    char pad70[0x10];
    f32 f80;     // 0x80
};

extern "C" void fn_1_250C70(void* arg0, void* arg1) {
    char sp2C[0xC];
    char sp20[0xC];
    char sp14[0xC];
    char sp8[0xC];
    void* p;

    fn_1_252930(sp2C, lbl_1_rodata_193C4, 0);
    fn_1_252930(sp20, lbl_1_rodata_193B0, 0);
    p = fn_1_2561E8(arg1, sp2C);
    p = fn_1_2561E8(p, sp20);
    fn_1_256DA8(p, *(void**)((char*)arg0 + 0x14));
    fn_1_2528AC(sp20, -1);
    fn_1_2528AC(sp2C, -1);
    fn_1_256A7C(arg1, 0);
    {
        s32 old = *(s32*)((char*)arg1 + 0x78);

        *(s32*)((char*)arg1 + 0x78) = old + 1;
        fn_1_24C418(arg0, arg1, old);
    }
    fn_1_252930(sp14, lbl_1_rodata_193D4, 0);
    p = fn_1_2561E8(arg1, sp14);
    fn_1_256BC8(p, *(f32*)((char*)*(void**)((char*)arg0 + 0x150) + 0x1E0));
    fn_1_2528AC(sp14, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_24C39C(arg0, arg1);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    fn_1_252930(sp8, lbl_1_rodata_193DC, 1);
    p = fn_1_2561E8(arg1, sp8);
    fn_1_2528AC(sp8, -1);
    fn_1_256A7C(arg1, 0);
    (void)p;
}

extern "C" void fn_1_250DBC(void* arg0, void* arg1) {
    char sp20[0xC];
    char sp14[0xC];
    DefStruct def;
    f32 radius;
    s32 i;

    fn_1_255FD4(arg1, (char*)arg0 + 0x18);
    fn_1_2417E0(arg0, (char*)arg0 + 0x18);
    fn_1_24C69C(arg0, arg1);
    fn_1_252930(sp20, lbl_1_rodata_193D4, 0);
    fn_1_25585C(arg1, sp20);
    fn_1_2528AC(sp20, -1);
    fn_1_255EA8(arg1, &radius);
    def.f0 = 1;
    def.radius = radius;
    for (i = 0; i < 12; i++) {
        def.vec10[i] = *(f32*)((char*)arg0 + 0x100 + i * 4);
    }
    def.f80 = *(f32*)((char*)arg0 + 0xF8);
    *(void**)((char*)arg0 + 0x150) = fn_1_2919C0(
        *(void**)((char*)*(void**)((char*)arg0 + 0xF4) + 0x100), &def);
    {
        void* made = *(void**)((char*)arg0 + 0x150);

        *(s32*)((char*)made + 0x54) = *(s32*)((char*)arg0 + 0x140);
        fn_1_24C62C(arg0, arg1, made);
    }
    fn_1_252930(sp14, lbl_1_rodata_193DC, 0);
    fn_1_25585C(arg1, sp14);
    fn_1_2528AC(sp14, -1);
}
