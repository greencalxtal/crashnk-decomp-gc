// REL unit .text 0x24BE0C..0x24BFB0 region (through
// fn_1_24BFB0): fn_1_24BE0C serializes the PlanarPrimitive
// (BEGIN_PRIMITIVE/PlanarPrimitive pair, depth++ then
// fn_1_24C418(arg0,arg1,oldDepth), PLANE four floats from
// *(arg0+0x150)+0x1E0/+0x1E4/+0x1E8/+0x1F0 chained through
// fn_1_256BC8, fn_1_24C39C, END_PRIMITIVE flag 1);
// fn_1_24BFB0 parses it (fn_1_24C69C, PLANE four floats,
// fn_1_2919C0(body,&def) with def type 3 stored to
// +0x150, *(+0x150)+0x54 = *(arg0+0x140), fn_1_24C62C).
// Note: retail stores the ambient f31 register into the
// def struct at +0x5C (never loaded in the function);
// modeled here as an uninitialized local. Arguments
// checked against the retail registers.

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_18CB8[];
extern char lbl_1_rodata_18CC8[];
extern char lbl_1_rodata_18CD8[];
extern char lbl_1_rodata_18CE0[];

extern "C" {
void fn_1_24BE0C(void* arg0, void* arg1);
void fn_1_24BFB0(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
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

struct PlaneDef {
    s32 type;
    f32 pad44[3];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
};

extern "C" void fn_1_24BE0C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf2C[3];
    u32 buf20[3];
    fn_1_252930(buf2C, lbl_1_rodata_18CC8, 0);
    fn_1_252930(buf20, lbl_1_rodata_18CB8, 0);
    void* p = fn_1_2561E8(arg1, buf2C);
    p = fn_1_2561E8(p, buf20);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf20, -1);
    fn_1_2528AC(buf2C, -1);
    fn_1_256A7C(arg1, 0);
    s32 oldDepth = *(s32*)((char*)arg1 + 0x78);
    *(s32*)((char*)arg1 + 0x78) = oldDepth + 1;
    fn_1_24C418(arg0_, arg1, oldDepth);
    char* obj150 = *(char**)(arg0 + 0x150);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_18CD8, 0);
    p = fn_1_2561E8(arg1, buf14);
    p = fn_1_256BC8(p, *(f32*)(obj150 + 0x1E0));
    p = fn_1_256BC8(p, *(f32*)(obj150 + 0x1E4));
    p = fn_1_256BC8(p, *(f32*)(obj150 + 0x1E8));
    fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0x150) + 0x1F0));
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_24C39C(arg0_, arg1);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_18CE0, 1);
    p = fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24BFB0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    fn_1_24C69C(arg0_, arg1);
    u32 buf2C[3];
    fn_1_252930(buf2C, lbl_1_rodata_18CD8, 0);
    fn_1_25585C(arg1, buf2C);
    fn_1_2528AC(buf2C, -1);
    f32 planeA, planeB, planeC, planeD;
    fn_1_255EA8(arg1, &planeA);
    fn_1_255EA8(arg1, &planeB);
    fn_1_255EA8(arg1, &planeC);
    fn_1_255EA8(arg1, &planeD);
    f32 ambient31;
    PlaneDef def;
    def.type = 3;
    def.a = planeA;
    def.b = planeB;
    def.c = planeC;
    def.d = ambient31;
    def.e = planeD;
    *(void**)(arg0 + 0x150) =
        fn_1_2919C0(*(void**)(*(char**)(arg0 + 0xF4) + 0x100), &def);
    *(void**)(*(char**)(arg0 + 0x150) + 0x54) = *(void**)(arg0 + 0x140);
    fn_1_24C62C(arg0_, arg1, *(void**)(arg0 + 0x150));
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_18CE0, 0);
    fn_1_25585C(arg1, buf20);
    fn_1_2528AC(buf20, -1);
}
