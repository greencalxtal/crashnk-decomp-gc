// REL unit .text 0x244C10..0x244F14: display-light parse.
// Reads TYPE, dispatches POINT/SPOT/AMBIENT/DIRECTIONAL to
// fn_1_257038(alloc, type) allocating 0x70 objects, then
// ON/COLOR/POSITION/DIRECTION/HOTSPOT_ANGLE/FALLOFF_ANGLE/
// CASTS_SHADOWS, SHADOW_PLANE (version >=0xA0 and shadows
// on), ATTACHED rigid-body registration and
// END_DISPLAY_LIGHT. Arguments checked against the retail
// registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_34BFC[];
extern char lbl_1_data_34C0C[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_rodata_18328[];
extern char lbl_1_rodata_18330[];
extern char lbl_1_rodata_18338[];
extern char lbl_1_rodata_18340[];
extern char lbl_1_rodata_1834C[];
extern char lbl_1_rodata_18354[];
extern char lbl_1_rodata_18358[];
extern char lbl_1_rodata_18360[];
extern char lbl_1_rodata_1836C[];
extern char lbl_1_rodata_18378[];
extern char lbl_1_rodata_18388[];
extern char lbl_1_rodata_18398[];
extern char lbl_1_rodata_183A8[];
extern char lbl_1_rodata_183B8[];
extern char lbl_1_rodata_183C4[];
extern char lbl_1_rodata_183D0[];
extern char lbl_1_rodata_183E4[];

extern "C" {
void fn_1_244C10(void* arg0, void* arg1);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n);
void fn_1_25585C(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void fn_1_2559BC(void* a, void* b);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_257038(void* obj, s32 type);
void fn_1_2417DC(void* msg);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_23960C(void* s);
void fn_1_23A1C8(void* list, void* entry, int one, void** out);
}

extern "C" void fn_1_244C10(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    *(void**)(arg0 + 0xF8) = 0;
    u32 buf94[3];
    fn_1_252930(buf94, lbl_1_rodata_18328, 0);
    fn_1_25585C(arg1, buf94);
    fn_1_2528AC(buf94, -1);
    fn_1_2559BC(arg1, arg0 + 0xE0);
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18330) != 0) {
        char* made = (char*)fn_1_236D64(0x70, 0x18);
        void* res = made;
        if (made != 0) {
            res = fn_1_257038(made, 0);
        }
        *(void**)(arg0 + 0xF8) = res;
    }
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18338) != 0) {
        char* made = (char*)fn_1_236D64(0x70, 0x18);
        void* res = made;
        if (made != 0) {
            res = fn_1_257038(made, 1);
        }
        *(void**)(arg0 + 0xF8) = res;
    }
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_1834C) != 0) {
        char* made = (char*)fn_1_236D64(0x70, 0x18);
        void* res = made;
        if (made != 0) {
            res = fn_1_257038(made, 3);
        }
        *(void**)(arg0 + 0xF8) = res;
    }
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18340) != 0) {
        char* made = (char*)fn_1_236D64(0x70, 0x18);
        void* res = made;
        if (made != 0) {
            res = fn_1_257038(made, 2);
        }
        *(void**)(arg0 + 0xF8) = res;
    }
    if (*(void**)(arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_183E4);
    }
    char* light = *(char**)(arg0 + 0xF8);
    u32 buf88[3];
    fn_1_252930(buf88, lbl_1_rodata_18354, 0);
    fn_1_25585C(arg1, buf88);
    fn_1_2528AC(buf88, -1);
    fn_1_2557A8(arg1, (u8*)light);
    u32 buf7C[3];
    fn_1_252930(buf7C, lbl_1_rodata_18358, 0);
    fn_1_25585C(arg1, buf7C);
    fn_1_2528AC(buf7C, -1);
    fn_1_255C2C(arg1, light + 0x10);
    u32 buf70[3];
    fn_1_252930(buf70, lbl_1_rodata_18360, 0);
    fn_1_25585C(arg1, buf70);
    fn_1_2528AC(buf70, -1);
    fn_1_255C2C(arg1, light + 0x20);
    u32 buf64[3];
    fn_1_252930(buf64, lbl_1_rodata_1836C, 0);
    fn_1_25585C(arg1, buf64);
    fn_1_2528AC(buf64, -1);
    fn_1_255C2C(arg1, light + 0x40);
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_18378, 0);
    fn_1_25585C(arg1, buf58);
    fn_1_2528AC(buf58, -1);
    fn_1_255EA8(arg1, (f32*)(light + 0x50));
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_18388, 0);
    fn_1_25585C(arg1, buf4C);
    fn_1_2528AC(buf4C, -1);
    fn_1_255EA8(arg1, (f32*)(light + 0x54));
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_18398, 0);
    fn_1_25585C(arg1, buf40);
    fn_1_2528AC(buf40, -1);
    fn_1_2557A8(arg1, (u8*)(light + 0x58));
    if (*(s32*)((char*)arg1 + 8) >= 0xA0 &&
        *(u8*)(light + 0x58) != 0) {
        u32 buf34[3];
        fn_1_252930(buf34, lbl_1_rodata_183A8, 0);
        fn_1_25585C(arg1, buf34);
        fn_1_2528AC(buf34, -1);
        fn_1_255EA8(arg1, (f32*)(light + 0x5C));
        fn_1_255EA8(arg1, (f32*)(light + 0x60));
        fn_1_255EA8(arg1, (f32*)(light + 0x64));
        fn_1_255EA8(arg1, (f32*)(light + 0x68));
    }
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_183B8, 0);
    fn_1_25585C(arg1, buf28);
    fn_1_2528AC(buf28, -1);
    u8 attached;
    fn_1_2557A8(arg1, &attached);
    if (attached != 0) {
        u32 buf1C[3];
        fn_1_252930(buf1C, lbl_1_rodata_183C4, 0);
        fn_1_25585C(arg1, buf1C);
        fn_1_2528AC(buf1C, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        char* temp = (char*)fn_1_236D64(0x10, 0x1A);
        *(s32*)(temp + 4) = 0x10;
        if (temp != 0) {
            *(void**)(temp + 0) = lbl_1_data_3CF0;
            *(void**)(temp + 0) = lbl_1_data_34BFC;
            *(void**)(temp + 0) = lbl_1_data_34C0C;
            *(void**)(temp + 8) = arg0_;
            *(void**)(temp + 0xC) = fn_1_23960C(arg0 + 0x18);
        }
        void* spC = temp;
        char* nested = *(char**)(*(char**)(arg0 + 0xF0) + 0xF0);
        fn_1_23A1C8(nested + 0x108,
                    (void*)((char*)*(void**)(nested + 0x110) +
                            *(s32*)(nested + 0x10C) * 4),
                    1, &spC);
    } else {
        *(void**)(arg0 + 0xF4) = 0;
        *(void**)(light + 0x6C) = 0;
    }
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_183D0, 0);
    fn_1_25585C(arg1, buf10);
    fn_1_2528AC(buf10, -1);
}
