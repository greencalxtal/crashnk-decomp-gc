// REL unit .text 0x190A3C-0x190B0C (fn_1_190A3C): registers a lazily created
// field on the engine meta object (lbl_1_bss_4A1A0) and fills its default fields.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores in the
// same order; register allocation differs.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_4A1A0;
extern void* lbl_1_bss_4A1A8;
extern u8 lbl_1_data_20160[];
extern u8* lbl_802329D0;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_1_190A3C(void) {
    void* meta = lbl_1_bss_4A1A0;
    s32 index = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(lbl_1_data_20160 + 0xA54), 1);
    u8* field = (u8*)fn_80056674(meta, index);

    if (lbl_1_bss_4A1A8 == 0) {
        lbl_1_bss_4A1A8 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    }
    *(void**)(field + 0x38) = lbl_1_bss_4A1A8;
    *(s32*)(field + 0x40) = 6;
    field[0x34] = 1;
    fn_80056738(meta, (const char*)(lbl_1_data_20160 + 0xA6C), (const char*)(lbl_1_data_20160 + 0xA70),
                (const char*)(lbl_1_data_20160 + 0xA74), index);
}
