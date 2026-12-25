// REL unit .text 0x2546E0..0x254904: fn_1_2546E0 serializes
// BEGIN_GEOMETRY/TKFile, dumps the TK file named
// "%s.tk" (path in arg0+0x18 via fn_1_23939C from
// *(arg0+0x14)): header counts from the joint at
// +0xF4 (+0x14/+0x20), float triples from its +0x18
// array (stride 0x10) and u16 triples from its +0x24
// array (stride 6), END_GEOMETRY flag 1, closes through
// fn_1_237E68. fn_1_254904 parses: loads the TK file
// through fn_1_23B73C into +0xF4 (float triple seed
// lbl_1_rodata_19A1C), registers it, END_GEOMETRY tag.

typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

extern char lbl_1_rodata_199E8[];
extern char lbl_1_rodata_199F8[];
extern char lbl_1_rodata_19A00[];
extern char lbl_1_rodata_19A08[];
extern char lbl_1_rodata_19A0C[];
extern float lbl_1_rodata_19A1C;
extern void* lbl_1_bss_66474;

extern "C" {
void fn_1_2546E0(void* arg0, void* arg1);
void fn_1_254904(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_23939C(void* dst, const char* fmt, ...);
s32 fn_1_2382F4(void* path, s32 mode);
void fn_1_237E44(void* file, s32 fd, s32 one);
void* fn_1_238008(void* file, s32 count);
void* fn_1_238074(void* file, f32 val);
void fn_1_237F9C(void* file, u16 val);
void* fn_1_237F48(void* file, const char* str);
void fn_1_237E68(void* file, s32 n);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void* fn_1_23B73C(void* path, f32* floats, void* seed);
void fn_1_23A71C(void* list, void* obj);
void fn_1_25585C(void* a, void* b);
}

extern "C" void fn_1_2546E0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf20[3];
    u32 buf14[3];
    fn_1_252930(buf20, lbl_1_rodata_199E8, 0);
    fn_1_252930(buf14, lbl_1_rodata_199F8, 0);
    void* p = fn_1_2561E8(arg1, buf20);
    p = fn_1_2561E8(p, buf14);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf14, -1);
    fn_1_2528AC(buf20, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    fn_1_23939C(arg0 + 0x18, lbl_1_rodata_19A00, *(void**)(arg0 + 0x14));
    u32 fileLocal[5];
    fn_1_237E44(fileLocal, fn_1_2382F4(arg0 + 0x18, 2), 1);
    char* joint = *(char**)(arg0 + 0xF4);
    s32 countF = *(s32*)(joint + 0x14);
    s32 countI = *(s32*)(joint + 0x20);
    // the stream writers return the stream; retail chains through r3
    fn_1_237F48(fn_1_238008(fileLocal, countF), lbl_1_rodata_19A08);
    for (s32 i = 0, off = 0; i < countF; i++, off += 0x10) {
        char* row = *(char**)(joint + 0x18) + off;
        void* stream = fn_1_238074(fileLocal, *(f32*)(row + 0));
        stream = fn_1_238074(stream, *(f32*)(row + 4));
        stream = fn_1_238074(stream, *(f32*)(row + 8));
        fn_1_237F48(stream, lbl_1_rodata_19A08);
    }
    fn_1_238008(fileLocal, countI);
    fn_1_256A7C(arg1, 0);
    for (s32 i = 0, off = 0; i < countI; i++, off += 6) {
        fn_1_238008(fileLocal, 3);
        u16* row = (u16*)(*(char**)(joint + 0x24) + off);
        for (s32 j = 0; j < 3; j++) {
            fn_1_237F9C(fileLocal, row[j]);
        }
        fn_1_237F48(fileLocal, lbl_1_rodata_19A08);
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_19A0C, 1);
    p = fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_237E68(fileLocal, -1);
}

extern "C" void fn_1_254904(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    fn_1_23939C(arg0 + 0x18, lbl_1_rodata_19A00, *(void**)(arg0 + 0x14));
    f32 floats[3];
    floats[0] = lbl_1_rodata_19A1C;
    floats[1] = lbl_1_rodata_19A1C;
    floats[2] = lbl_1_rodata_19A1C;
    *(void**)(arg0 + 0xF4) =
        fn_1_23B73C(arg0 + 0x18, floats, &lbl_1_rodata_19A1C);
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_19A0C, 0);
    fn_1_25585C(arg1, buf10);
    fn_1_2528AC(buf10, -1);
}
