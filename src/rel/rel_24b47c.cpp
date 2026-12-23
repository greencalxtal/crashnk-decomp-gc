// REL unit .text 0x24B47C..0x24B6AC region (through
// fn_1_24B6AC): fn_1_24B47C serializes the Motor action
// (BEGIN_ACTION/Motor pair, RIGID_BODY, AXIS vec4 from
// F4+0x20, ANGULAR_SPEED/GAIN floats at F4+0x30/+0x34,
// END_ACTION with flag 1); fn_1_24B6AC parses it back
// (RIGID_BODY via fn_1_2531E4 with no null check, AXIS
// via fn_1_255C2C, alloc-first fn_1_257A9C with the
// lbl_1_bss_666EC global float, fn_1_2886FC tail call).
// Arguments checked against the retail registers
// (return-chained fn_1_2561E8 self).

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern f32 lbl_1_bss_666EC;
extern char lbl_1_rodata_18C68[];
extern char lbl_1_rodata_18C70[];
extern char lbl_1_rodata_18C80[];
extern char lbl_1_rodata_18C8C[];
extern char lbl_1_rodata_18C94[];
extern char lbl_1_rodata_18CA4[];
extern char lbl_1_rodata_18CAC[];

extern "C" {
void fn_1_24B47C(void* arg0, void* arg1);
void fn_1_24B6AC(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2531E4(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_257A9C(void* self, void* body, void* vec, f32 angular, f32 gain, f32 global);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2886FC(void* a, void* b, int zero);
}

extern "C" void fn_1_24B47C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* objF4 = *(char**)(arg0 + 0xF4);
    f32 vec[4];
    vec[0] = *(f32*)(objF4 + 0x20);
    vec[1] = *(f32*)(objF4 + 0x24);
    vec[2] = *(f32*)(objF4 + 0x28);
    vec[3] = *(f32*)(objF4 + 0x2C);
    u32 buf58[3];
    u32 buf4C[3];
    fn_1_252930(buf58, lbl_1_rodata_18C70, 0);
    fn_1_252930(buf4C, lbl_1_rodata_18C68, 0);
    void* p = fn_1_2561E8(arg1, buf58);
    p = fn_1_2561E8(p, buf4C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf4C, -1);
    fn_1_2528AC(buf58, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_18C80, 0);
    p = fn_1_2561E8(arg1, buf40);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
    fn_1_2528AC(buf40, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_18C8C, 0);
    p = fn_1_2561E8(arg1, buf34);
    fn_1_256920(p, vec);
    fn_1_2528AC(buf34, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_18C94, 0);
    p = fn_1_2561E8(arg1, buf28);
    fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0xF4) + 0x30));
    fn_1_2528AC(buf28, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_18CA4, 0);
    p = fn_1_2561E8(arg1, buf1C);
    fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0xF4) + 0x34));
    fn_1_2528AC(buf1C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_18CAC, 1);
    p = fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24B6AC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf64[3];
    fn_1_252930(buf64, lbl_1_rodata_18C80, 0);
    fn_1_25585C(arg1, buf64);
    fn_1_2528AC(buf64, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF8) =
        fn_1_2531E4(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    char* tailObj = *(char**)(*(char**)(arg0 + 0xF8) + 0xF0);
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_18C8C, 0);
    fn_1_25585C(arg1, buf58);
    fn_1_2528AC(buf58, -1);
    f32 vec[4];
    fn_1_255C2C(arg1, vec);
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_18C94, 0);
    fn_1_25585C(arg1, buf4C);
    fn_1_2528AC(buf4C, -1);
    f32 angularSpeed;
    fn_1_255EA8(arg1, &angularSpeed);
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_18CA4, 0);
    fn_1_25585C(arg1, buf40);
    fn_1_2528AC(buf40, -1);
    f32 gain;
    fn_1_255EA8(arg1, &gain);
    char* made = (char*)fn_1_236D64(0x40, 0x11);
    *(s32*)(made + 4) = 0x40;
    void* res = made;
    if (made != 0) {
        f32 vecCopy[4];
        vecCopy[0] = vec[0];
        vecCopy[1] = vec[1];
        vecCopy[2] = vec[2];
        vecCopy[3] = vec[3];
        res = fn_1_257A9C(made,
                           *(void**)(*(char**)(arg0 + 0xF8) + 0x100),
                           vecCopy, angularSpeed, gain, lbl_1_bss_666EC);
    }
    *(void**)(arg0 + 0xF4) = res;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    u32 buf18[3];
    fn_1_252930(buf18, lbl_1_rodata_18CAC, 0);
    fn_1_25585C(arg1, buf18);
    fn_1_2528AC(buf18, -1);
    fn_1_2886FC(*(void**)(tailObj + 0x104), *(void**)(arg0 + 0xF4), 0);
}
