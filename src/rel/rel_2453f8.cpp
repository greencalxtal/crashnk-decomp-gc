// REL unit .text 0x2453F8..0x24564C: display-material
// parse. Allocates the 0x20 material via fn_1_2570FC,
// zeroes +0x18, defaults +0x10 from rodata, reads DIFFUSE,
// then FILENAME (refcounted string intern at +0x14 with
// header at -0xC), TEXTURE_AMOUNT (version >=0x82, else
// default float), TEXCOORD_GENERATOR/SPHERICAL (version
// >=0x96) and END_DISPLAY_MATERIAL. Arguments checked
// against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_184A8;
extern float lbl_1_rodata_184AC;
extern char lbl_1_rodata_1844C[];
extern char lbl_1_rodata_18454[];
extern char lbl_1_rodata_18460[];
extern char lbl_1_rodata_18470[];
extern char lbl_1_rodata_18484[];
extern char lbl_1_rodata_18490[];
extern char lbl_1_rodata_184B0[];

extern "C" {
void fn_1_2453F8(void* arg0, void* arg1);
void* fn_1_2570FC(void* arg0);
void* fn_1_236D64(int size, int align);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n, ...);
void fn_1_25585C(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void fn_1_255C2C(void* a, void* vec);
void fn_1_2559BC(void* a, void* b);
unsigned char fn_1_2526B8(void* a, void* b);
unsigned char fn_1_252604(void* a, void* b);
void fn_1_2417DC(void* msg);
s32 fn_1_2395CC(u8* s);
void* fn_1_23970C(s32 size);
void fn_1_2396E0(void* p);
void fn_1_2396A0(void* dst, void* src, s32 size);
void fn_1_255EA8(void* a, f32* out);
}


extern "C" void fn_1_2453F8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    char* made = (char*)fn_1_236D64(0x20, 0x18);
    void* res = made;
    if (made != 0) {
        res = fn_1_2570FC(made);
    }
    *(void**)(arg0 + 0xF4) = res;
    char* objF4 = *(char**)(arg0 + 0xF4);
    *(s32*)(objF4 + 0x18) = 0;
    *(f32*)(objF4 + 0x10) = lbl_1_rodata_184A8;
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_1844C, 0, *(void**)(arg0 + 0xF4));
    fn_1_25585C(arg1, buf20);
    fn_1_2528AC(buf20, -1);
    fn_1_255C2C(arg1, objF4);
    fn_1_2559BC(arg1, arg0 + 0xE0);
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18454) != 0) {
        fn_1_255FD4(arg1, arg0 + 0x18);
        char* temp_r29 = *(char**)(arg0 + 0xF4);
        s32 len = fn_1_2395CC((u8*)(arg0 + 0x18));
        char* oldStr = *(char**)(temp_r29 + 0x14);
        char* hdr = oldStr - 0xC;
        if (*(s32*)(oldStr - 8) < len || *(s32*)(hdr + 8) > 0) {
            s32 rc = *(s32*)(hdr + 8) - 1;
            *(s32*)(hdr + 8) = rc;
            if (rc < 0) {
                fn_1_2396E0(hdr);
            }
            *(char**)(temp_r29 + 0x14) =
                (char*)fn_1_23970C(len) + 0xC;
        }
        char* cur = *(char**)(temp_r29 + 0x14);
        fn_1_2396A0(cur, arg0 + 0x18, len + 1);
        *(s32*)(cur - 0xC) = len;
        if (*(s32*)((char*)arg1 + 8) >= 0x82) {
            u32 buf14[3];
            fn_1_252930(buf14, lbl_1_rodata_18460, 0);
            fn_1_25585C(arg1, buf14);
            fn_1_2528AC(buf14, -1);
            fn_1_255EA8(arg1, (f32*)((char*)*(void**)(arg0 + 0xF4) + 0x10));
        } else {
            *(f32*)((char*)*(void**)(arg0 + 0xF4) + 0x10) =
                lbl_1_rodata_184AC;
        }
        if (*(s32*)((char*)arg1 + 8) >= 0x96) {
            u32 buf8[3];
            fn_1_252930(buf8, lbl_1_rodata_18470, 0);
            fn_1_25585C(arg1, buf8);
            fn_1_2528AC(buf8, -1);
            fn_1_2559BC(arg1, arg0 + 0xE0);
            if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18484) != 0) {
                *(s32*)((char*)*(void**)(arg0 + 0xF4) + 0x1C) = 1;
            } else {
                *(s32*)((char*)*(void**)(arg0 + 0xF4) + 0x1C) = 0;
            }
        }
        fn_1_2559BC(arg1, arg0 + 0xE0);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_18490) != 0) {
        fn_1_2417DC(lbl_1_rodata_184B0);
    }
}
