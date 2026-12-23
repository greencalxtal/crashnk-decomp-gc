// REL unit .text 0x24634C..0x2464C4 region (through
// fn_1_2464C4): Drag serialize (BEGIN_ACTION/Drag pair,
// LINEAR_DRAG/ANGULAR_DRAG floats from objF4+0x1C/+0x20,
// END_ACTION) and parse back (alloc 0x24 via
// fn_1_259F98(alloc,linear,angular), register, then
// slot 0x40 + fn_1_2886FC(arg0+0xF0 list) fan-out.
// Arguments checked against the retail registers
// (return-chained fn_1_2561E8 self).

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern char lbl_1_rodata_185F0[];
extern char lbl_1_rodata_185F8[];
extern char lbl_1_rodata_18608[];
extern char lbl_1_rodata_18614[];
extern char lbl_1_rodata_18624[];

extern "C" {
void fn_1_24634C(void* arg0, void* arg1);
void fn_1_2464C4(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_236D64(int size, int align);
void* fn_1_259F98(void* self, f32 a, f32 b);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2886FC(void* a, void* b, int zero);
}

extern "C" void fn_1_24634C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf38[3];
    u32 buf2C[3];
    fn_1_252930(buf38, lbl_1_rodata_185F8, 0);
    fn_1_252930(buf2C, lbl_1_rodata_185F0, 0);
    void* p = fn_1_2561E8(arg1, buf38);
    p = fn_1_2561E8(p, buf2C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf2C, -1);
    fn_1_2528AC(buf38, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_18608, 0);
    p = fn_1_2561E8(arg1, buf20);
    fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xF4) + 0x1C));
    fn_1_2528AC(buf20, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_18614, 0);
    p = fn_1_2561E8(arg1, buf14);
    fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xF4) + 0x20));
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_18624, 1);
    fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_2464C4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_18608, 0);
    fn_1_25585C(arg1, buf28);
    fn_1_2528AC(buf28, -1);
    f32 spC;
    fn_1_255EA8(arg1, &spC);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_18614, 0);
    fn_1_25585C(arg1, buf1C);
    fn_1_2528AC(buf1C, -1);
    f32 sp8;
    fn_1_255EA8(arg1, &sp8);
    char* made = (char*)fn_1_236D64(0x24, 0x11);
    *(s32*)(made + 4) = 0x24;
    void* res = made;
    if (made != 0) {
        res = fn_1_259F98(made, spC, sp8);
    }
    *(void**)(arg0 + 0xF4) = res;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_18624, 0);
    fn_1_25585C(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    s32 var_r29 = 0;
    s32 var_r30 = 0;
    while (var_r29 < *(s32*)(*(char**)(arg0 + 0xF0) + 0xFC)) {
        char* parent = *(char**)(arg0 + 0xF0);
        void* entry = *(void**)(*(char**)(parent + 0x100) + var_r30);
        void* slotRes =
            ((void* (**)(void*))*(void**)entry)[0x40 / 4](entry);
        fn_1_2886FC(slotRes, *(void**)(arg0 + 0xF4), 0);
        var_r29 += 1;
        var_r30 += 4;
    }
}
