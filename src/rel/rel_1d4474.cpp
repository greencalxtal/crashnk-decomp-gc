// REL unit .text 0x1D4474..0x1D4538 (from tu_1d4474).
//
// fn_1_1D4474(void): base = &lbl_1_data_27A60 (data object, kept in
//   r31); fn_1_13A2DC(&lbl_1_bss_52858, 0x12C, base+0xCC,
//   fn_1_4B4AC(base+0xC4, 0)); if strstr(&lbl_1_bss_52858, base+0xD0)
//   == 0: fn_1_13A40C(&lbl_1_bss_52858, base+0xD0, 0x12C);
//   obj = *lbl_1_bss_28B0 (pointer global); *(u8*)(obj+0x16D) =
//   *(u8*)(base+0xBC); fn_1_9550(*(obj+0x170), obj+0x168);
//   *(s32*)(obj+0x64) = *(s32*)(base+0xC0);
//   fn_1_9550(*(obj+0x6C), obj+0x5C); return 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_27A60[];
extern char lbl_1_bss_52858[];
extern void* lbl_1_bss_28B0;
s32 fn_1_4B4AC(void* a, s32 b);
void fn_1_13A2DC(void* a, s32 b, void* c, s32 d);
void fn_1_13A40C(void* a, void* b, s32 c);
char* strstr(const char* a, const char* b);
void fn_1_9550(void* a, void* b);
}

extern "C" s32 fn_1_1D4474(void) {
    char* base = lbl_1_data_27A60;
    void* obj;

    fn_1_13A2DC(lbl_1_bss_52858, 0x12C, base + 0xCC,
                fn_1_4B4AC(base + 0xC4, 0));
    if (strstr(lbl_1_bss_52858, base + 0xD0) == 0) {
        fn_1_13A40C(lbl_1_bss_52858, base + 0xD0, 0x12C);
    }
    obj = lbl_1_bss_28B0;
    *(u8*)((char*)obj + 0x16D) = *(u8*)(base + 0xBC);
    fn_1_9550(*(void**)((char*)obj + 0x170), (char*)obj + 0x168);
    *(s32*)((char*)obj + 0x64) = *(s32*)(base + 0xC0);
    fn_1_9550(*(void**)((char*)obj + 0x6C), (char*)obj + 0x5C);
    return 1;
}
