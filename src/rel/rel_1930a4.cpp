// REL unit .text 0x1930A4-0x193170 (fn_1_1930A4): field initialiser of the class
// registered by fn_1_192EFC. Reads the meta object from lbl_1_bss_4A1E8, adds the
// name table through fn_800566BC, fetches the field at index count (fn_80056674),
// lazily fills lbl_1_bss_4A1F0 from the engine context (+0x34), then sets the
// field's flag and value and registers the four name strings (fn_80056738).
// EQUIVALENT, not matching: same calls and stores; register allocation differs.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern u8 lbl_1_bss_4A1E8[];
extern void* lbl_1_bss_4A1F0;
extern char lbl_1_data_20160[];
extern void* lbl_802329D0;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* meta, void* a, void* b, void* c, s32 value);
}

extern "C" void fn_1_1930A4(void) {
    void* meta = *(void**)lbl_1_bss_4A1E8;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, lbl_1_data_20160 + 0xBB4, 1);
    u8* field = (u8*)fn_80056674(meta, count);
    if (lbl_1_bss_4A1F0 == 0) {
        lbl_1_bss_4A1F0 = fn_800575B0(*(void**)((u8*)lbl_802329D0 + 0x34));
    }
    *(void**)(field + 0x38) = lbl_1_bss_4A1F0;
    field[0x34] = 1;
    fn_80056738(meta, lbl_1_data_20160 + 0xBB8, lbl_1_data_20160 + 0xBBC, lbl_1_data_20160 + 0xBC0, count);
}
