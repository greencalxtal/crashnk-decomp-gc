// REL unit .text 0x105C..0x1254: one boot step of the engine manager
// (fn_1_105C, 0x1F8 bytes). It runs the early boot services, refreshes the
// 64-bit frame counter from the timing object when the manager is in mode 3,
// then walks the remaining boot singletons in order and tears down what the
// mode needs.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_00105c.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef unsigned long long u64;

extern "C" {
extern void* lbl_1_bss_28B0; /* boot manager object */
extern void* lbl_1_bss_84C0; /* timing source object */
extern u64 lbl_1_bss_49D60;  /* 64-bit tick counter */
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_B834;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_11FC8;
extern void* lbl_1_bss_12464;
extern void* lbl_1_bss_27C0;

void fn_1_25868(void* timing, void** timingSlot, void** bootSlot);
void fn_1_6D24(void* obj, void* counter);
void fn_1_209B8(void* p);
void fn_1_3618(void* mgr);
void fn_1_10267C(void* obj);
void fn_1_67F8(void* obj);
void fn_1_AE514(void* obj);
void fn_1_26EC8(void* obj);
void fn_1_38B10(void* obj);
void fn_1_1213C(void* obj);
void fn_1_10274C(void* obj);
void fn_1_121E4(void* obj, int v);
void fn_1_4C518(void* obj);
void fn_1_4CC6C(void* obj);
void fn_1_12A0(void* mgr);
void fn_1_94B0(void* obj);
void fn_1_4C10(void* mgr);

void fn_1_105C(void* mgr) {
    void* boot = lbl_1_bss_28B0;
    s32 mode = *(s32*)((char*)boot + 0x60);
    fn_1_25868(lbl_1_bss_84C0, &lbl_1_bss_84C0, &lbl_1_bss_28B0);
    if (mode == 3) {
        char* timing = *(char**)lbl_1_bss_84C0;
        u32 ticks = *(u32*)(*(char**)(timing + 4) + 0xC);
        lbl_1_bss_49D60 = (u64)ticks * 1000000;
    } else {
        lbl_1_bss_49D60 = 0;
    }
    fn_1_6D24(lbl_1_bss_E78, &lbl_1_bss_49D60);
    if (lbl_1_bss_7178)
        fn_1_209B8(lbl_1_bss_7178);
    fn_1_3618(mgr);
    if (mode != 0)
        fn_1_10267C(lbl_1_bss_43CDC);
    fn_1_67F8(lbl_1_bss_950);
    if (mode == 7)
        fn_1_AE514(lbl_1_bss_2C318);
    if (*(u8*)((char*)boot + 0x80) && (mode == 7 || mode == 3))
        fn_1_26EC8(lbl_1_bss_8904);
    fn_1_38B10(lbl_1_bss_B834);
    fn_1_1213C(lbl_1_bss_4604);
    if (mode != 0)
        fn_1_10274C(lbl_1_bss_43CDC);
    if (mode != 0)
        fn_1_121E4(lbl_1_bss_4604, 1);
    fn_1_3618(mgr);
    fn_1_4C518(lbl_1_bss_11FC8);
    fn_1_4CC6C(lbl_1_bss_12464);
    fn_1_12A0(mgr);
    fn_1_3618(mgr);
    fn_1_94B0(boot);
    if (*(u8*)((char*)boot + 0x80))
        fn_1_94B0(lbl_1_bss_27C0);
    fn_1_4C10(mgr);
}
}
