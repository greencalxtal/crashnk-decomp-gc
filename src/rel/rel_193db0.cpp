// REL unit .text 0x193DB0-0x193E7C (fn_1_193DB0): looks up the meta object at
// lbl_1_bss_4A204 (index from fn_80056B18), sets its name at data+0xC74, then
// fills the object from fn_80056674 with the cached field at lbl_80232AF8
// (filled once from *lbl_802329D0 + 0x34 via fn_800575B0) and the index.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores; the
// retail stack frame and register allocation differ.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_20160[];
extern void* lbl_1_bss_4A204;
extern void* lbl_802329D0;
extern void* lbl_80232AF8;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, s32 value);
}

extern "C" void fn_1_193DB0(void) {
    void* meta = lbl_1_bss_4A204;
    s32 idx = fn_80056B18(meta);
    u8* obj;
    fn_800566BC(meta, lbl_1_data_20160 + 0xC74, 1);
    obj = (u8*)fn_80056674(meta, idx);
    if (lbl_80232AF8 == 0) {
        lbl_80232AF8 = fn_800575B0(*(void**)((u8*)lbl_802329D0 + 0x34));
    }
    obj[0x34] = 1;
    *(void**)(obj + 0x38) = lbl_80232AF8;
    fn_80056738(meta, lbl_1_data_20160 + 0xC78, lbl_1_data_20160 + 0xC7C, lbl_1_data_20160 + 0xC80, idx);
}
