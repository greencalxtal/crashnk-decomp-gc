// REL unit .text 0x17C374..0x17C428: meta field registration (class of fn_1_17C310).

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_49700;
extern char lbl_1_data_1E678[];
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
}

extern "C" void fn_1_17C374() {
    void* m = lbl_1_bss_49700;
    char* str = lbl_1_data_1E678;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xC4, 3);
    fn_80056674(m, idx)[0x26] = 0;
    fn_80056674(m, idx + 1)[0x26] = 0;
    fn_80056674(m, idx + 2)[0x26] = 0;
    fn_80056738(m, str + 0x108, str + 0x114, str + 0x120, idx);
}
