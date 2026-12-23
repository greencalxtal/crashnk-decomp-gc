// REL unit .text 0x194108-0x1941D4 (fn_1_194108): twin of fn_1_193DB0 on the
// meta object at lbl_1_bss_4A20C and the cache at lbl_1_bss_4A214 (name data+0xCA0,
// slots data+0xCB4/0xCB8/0xCBC).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores; the
// retail stack frame and register allocation differ.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_20160[];
extern void* lbl_1_bss_4A20C;
extern void* lbl_802329D0;
extern void* lbl_1_bss_4A214;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, s32 value);
}

extern "C" void fn_1_194108(void) {
    void* meta = lbl_1_bss_4A20C;
    s32 idx = fn_80056B18(meta);
    u8* obj;
    fn_800566BC(meta, lbl_1_data_20160 + 0xCA0, 1);
    obj = (u8*)fn_80056674(meta, idx);
    if (lbl_1_bss_4A214 == 0) {
        lbl_1_bss_4A214 = fn_800575B0(*(void**)((u8*)lbl_802329D0 + 0x34));
    }
    obj[0x34] = 1;
    *(void**)(obj + 0x38) = lbl_1_bss_4A214;
    fn_80056738(meta, lbl_1_data_20160 + 0xCB4, lbl_1_data_20160 + 0xCB8, lbl_1_data_20160 + 0xCBC, idx);
}
