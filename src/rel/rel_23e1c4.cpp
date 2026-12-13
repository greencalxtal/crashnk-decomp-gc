// REL unit .text 0x23E1C4..0x23E490: fn_1_23E1C4 opens an
// ADXF stream, reads the header through fn_1_23E3A4's pool
// (slot 0xB4 of *(*lbl_1_bss_730+0x58)), pumps ADXF_GetStat
// to 3, parses with mwPlyGetHdrInf into arg0+0x88 and closes
// through fn_1_23E3E0 (slot 0xE4); fn_1_23E2B8 probes three
// video/<dir>/<name> paths adding ".sfd" when missing;
// fn_1_23E41C tests the singleton state. Call arguments
// checked against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_48BE0;
extern void* lbl_1_bss_65944;
extern void* lbl_1_bss_730;
extern s32 lbl_1_bss_E78;
extern char lbl_1_data_346B4[];
extern char lbl_1_data_346C0[];
extern char lbl_1_rodata_17B30[];

extern "C" {
s32 fn_1_23E1C4(void* arg0, s32 arg1);
s32 fn_1_23E2B8(s32 arg0);
s32 fn_1_23E3A4(int a, int b);
void fn_1_23E3E0(int a, s32 b);
u8 fn_1_23E41C();
s32 ADXF_Open(s32 arg1, int zero);
void ADXF_ReadNw(s32 handle, int a, s32 b);
s32 ADXF_GetStat(s32 handle);
void ADXF_Stop(s32 handle);
void* memset(void* dst, int val, u32 n);
void mwPlyGetHdrInf(s32 a, u32 b, void* c);
void fn_801A5CCC();
void fn_801A5CEC();
void fn_1_6D24(s32 arg);
void fn_1_13A2DC(void* buf, int size, void* fmt, void* a, void* b);
char* strstr(const char* s, const char* sub);
void fn_1_13A40C(void* buf, void* sub, int size);
u8 fn_1_13B8E0(void* arg, void* buf, int size);
s32 fn_801E39C0(void* arg);
}

extern "C" s32 fn_1_23E1C4(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 handle = ADXF_Open(arg1, 0);
    if (handle == 0) {
        return 0;
    }
    void* bufp = (void*)(s32)fn_1_23E3A4(0, 0xA03F);
    if (bufp == 0) {
        return 0;
    }
    memset(bufp, 0, 0xA000);
    s32 rounded = (s32)(((u32)bufp + 0x3F) & ~0x3Fu);
    ADXF_ReadNw(handle, 0x14, rounded);
    while (ADXF_GetStat(handle) != 3) {
        fn_801A5CCC();
        fn_801A5CEC();
        fn_1_6D24(lbl_1_bss_E78);
    }
    ADXF_Stop(handle);
    mwPlyGetHdrInf(rounded, 0xA000, arg0 + 0x88);
    fn_1_23E3E0(0, (s32)bufp);
    return *(s32*)(arg0 + 0x88) != 0;
}

extern "C" s32 fn_1_23E2B8(s32 arg0) {
    void* dirs[3];
    dirs[0] = *(void**)(lbl_1_rodata_17B30 + 0);
    dirs[1] = *(void**)(lbl_1_rodata_17B30 + 4);
    dirs[2] = *(void**)(lbl_1_rodata_17B30 + 8);
    char buf[0xA0];
    u32 i = 0;
    while (i < 3) {
        fn_1_13A2DC(buf, 0xA0, lbl_1_data_346B4, dirs[i], (void*)arg0);
        if (strstr(buf, lbl_1_data_346C0) == 0) {
            fn_1_13A40C(buf, lbl_1_data_346C0, 0xA0);
        }
        if (fn_1_13B8E0(lbl_1_bss_48BE0, buf, 0xA0) != 0) {
            return 1;
        }
        i++;
    }
    return 0;
}

extern "C" s32 fn_1_23E3A4(int a, int b) {
    (void)a;
    (void)b;
    void* obj = *(void**)((char*)lbl_1_bss_730 + 0x58);
    return ((s32 (**)(void*))*(void**)obj)[0xB4 / 4](obj);
}

extern "C" void fn_1_23E3E0(int a, s32 b) {
    (void)a;
    (void)b;
    void* obj = *(void**)((char*)lbl_1_bss_730 + 0x58);
    ((void (**)(void*))*(void**)obj)[0xE4 / 4](obj);
}

extern "C" u8 fn_1_23E41C() {
    void* single = lbl_1_bss_65944;
    if (single == 0) {
        return 1;
    }
    void* obj = *(void**)single;
    if (((s32 (**)(void*, void*))obj)[0x20 / 4](single, obj) == 0) {
        return 1;
    }
    return (u8)(fn_801E39C0(lbl_1_bss_65944) != 0);
}
