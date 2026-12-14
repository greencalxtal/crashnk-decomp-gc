// REL unit .text 0x250C70..0x250FA0: fn_1_250C70 serializes
// the SphericalPrimitive (BEGIN_PRIMITIVE/SphericalPrimitive
// pair, depth++ then fn_1_24C418(arg0,arg1,oldDepth), RADIUS
// float from *(arg0+0x150)+0x1E0 chained through
// fn_1_256BC8, fn_1_24C39C, END_PRIMITIVE flag 1);
// fn_1_250DBC parses it (fn_1_24C69C, RADIUS float,
// fn_1_2919C0(body,&def) with def type 1 stored to +0x150,
// *(+0x150)+0x54 = *(arg0+0x140), fn_1_24C62C).

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_193B0[];
extern char lbl_1_rodata_193C4[];
extern char lbl_1_rodata_193D4[];
extern char lbl_1_rodata_193DC[];
extern float lbl_1_rodata_193EC;
extern float lbl_1_bss_68C00[];

extern "C" {
void fn_1_250C70(void* arg0, void* arg1);
void fn_1_250DBC(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_24C418(void* a, void* b, s32 depth);
void fn_1_24C39C(void* a, void* b);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void fn_1_24C69C(void* a, void* b);
void* fn_1_2919C0(void* body, void* def);
void fn_1_24C62C(void* a, void* b, void* c);
}

struct SphericalDef {
    s32 type;
    f32 a;
    f32 pad8;
    f32 padC;
    f32 v[12];
    f32 pad40[4];
    f32 f50;
};

extern "C" void fn_1_250C70(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf2C[3];
    u32 buf20[3];
    fn_1_252930(buf2C, lbl_1_rodata_193C4, 0);
    fn_1_252930(buf20, lbl_1_rodata_193B0, 0);
    void* p = fn_1_2561E8(arg1, buf2C);
    p = fn_1_2561E8(p, buf20);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf20, -1);
    fn_1_2528AC(buf2C, -1);
    fn_1_256A7C(arg1, 0);
    s32 oldDepth = *(s32*)((char*)arg1 + 0x78);
    *(s32*)((char*)arg1 + 0x78) = oldDepth + 1;
    fn_1_24C418(arg0_, arg1, oldDepth);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_193D4, 0);
    p = fn_1_2561E8(arg1, buf14);
    p = fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0x150) + 0x1E0));
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_24C39C(arg0_, arg1);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_193DC, 1);
    p = fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_250DBC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    fn_1_24C69C(arg0_, arg1);
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_193D4, 0);
    fn_1_25585C(arg1, buf20);
    fn_1_2528AC(buf20, -1);
    f32 planeA;
    fn_1_255EA8(arg1, &planeA);
    SphericalDef def __attribute__((aligned(16)));
    def.type = 1;
    def.a = lbl_1_rodata_193EC;
    def.v[0] = lbl_1_bss_68C00[0];
    def.v[1] = lbl_1_bss_68C00[1];
    def.v[2] = lbl_1_bss_68C00[2];
    def.v[3] = lbl_1_bss_68C00[3];
    def.v[4] = lbl_1_bss_68C00[4];
    def.v[5] = lbl_1_bss_68C00[5];
    def.v[6] = lbl_1_bss_68C00[6];
    def.v[7] = lbl_1_bss_68C00[7];
    def.v[8] = lbl_1_bss_68C00[8];
    def.v[9] = lbl_1_bss_68C00[9];
    def.v[10] = lbl_1_bss_68C00[10];
    def.v[11] = lbl_1_bss_68C00[11];
    def.f50 = lbl_1_rodata_193EC;
    def.f50 = *(f32*)(arg0 + 0xF8);
    def.a = planeA;
    def.v[0] = *(f32*)(arg0 + 0x100);
    def.v[1] = *(f32*)(arg0 + 0x104);
    def.v[2] = *(f32*)(arg0 + 0x108);
    def.v[3] = *(f32*)(arg0 + 0x10C);
    def.v[4] = *(f32*)(arg0 + 0x110);
    def.v[5] = *(f32*)(arg0 + 0x114);
    def.v[6] = *(f32*)(arg0 + 0x118);
    def.v[7] = *(f32*)(arg0 + 0x11C);
    def.v[8] = *(f32*)(arg0 + 0x120);
    def.v[9] = *(f32*)(arg0 + 0x124);
    def.v[10] = *(f32*)(arg0 + 0x128);
    def.v[11] = *(f32*)(arg0 + 0x12C);
    *(void**)(arg0 + 0x150) =
        fn_1_2919C0(*(void**)(*(char**)(arg0 + 0xF4) + 0x100), &def);
    void* made = *(void**)(arg0 + 0x150);
    *(void**)((char*)made + 0x54) = *(void**)(arg0 + 0x140);
    fn_1_24C62C(arg0_, arg1, made);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_193DC, 0);
    fn_1_25585C(arg1, buf14);
    fn_1_2528AC(buf14, -1);
}
