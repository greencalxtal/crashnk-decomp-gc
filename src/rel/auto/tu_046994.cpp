// REL unit .text 0x46994-0x46A14 (auto/tu_046994): two small front-end helpers
// from card 1242. Offsets and calls read from the retail disassembly.
// EQUIVALENT, not matching: same calls and data references; the
// register allocation differs only.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
    extern void* lbl_1_bss_1ED2C;
    extern u8 lbl_1_data_91B0[];

    void* fn_1_80070(void* a);
    void* fn_1_4C084(void* msg);
    void fn_1_13A368(char* dst, const char* src, int size);
}

extern "C" void* fn_1_46994(void)
{
    void* p = fn_1_80070(lbl_1_bss_1ED2C);
    return (u8*)p + 8;
}

extern "C" void fn_1_469C4(void* a, char* dst, s32 size)
{
    (void)a;
    fn_1_13A368(dst, (const char*)fn_1_4C084(lbl_1_data_91B0), size);
}
