// REL unit .text 0x19DD48..0x19DEA0: field group of the global meta object
// (bss 4AB5C). Three entries are looked up by index; their slot at +0x38 is
// filled from the cached meta pointers bss 558F0 / 558F4, which are
// fetched from lbl_802329D0->_34 on first use.
// Names are placeholders: only offsets, symbols and callees are verified.

typedef long s32;

extern "C" void* lbl_1_bss_4AB5C;
extern "C" char lbl_1_data_23188[];
extern "C" void* lbl_802329D0;
extern "C" void* lbl_1_bss_558F0;
extern "C" void* lbl_1_bss_558F4;
extern "C" s32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, s32 count);
extern "C" char* fn_80056674(void* meta, s32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, s32 value);

extern "C" void fn_1_19DD48() {
    void* obj = lbl_1_bss_4AB5C;
    char* d = lbl_1_data_23188;
    s32 value = fn_80056B18(obj);
    fn_800566BC(obj, d + 0xAD8, 3);

    char* item0 = fn_80056674(obj, value);
    if (lbl_1_bss_558F0 == 0) {
        lbl_1_bss_558F0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    *(void**)(item0 + 0x38) = lbl_1_bss_558F0;

    char* item1 = fn_80056674(obj, value + 1);
    if (lbl_1_bss_558F4 == 0) {
        lbl_1_bss_558F4 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    *(void**)(item1 + 0x38) = lbl_1_bss_558F4;

    char* item2 = fn_80056674(obj, value + 2);
    if (lbl_1_bss_558F4 == 0) {
        lbl_1_bss_558F4 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    *(void**)(item2 + 0x38) = lbl_1_bss_558F4;

    fn_80056738(obj, d + 0xB18, d + 0xB24, d + 0xB30, value);
}
