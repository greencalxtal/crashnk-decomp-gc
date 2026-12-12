// REL unit .text 0x1DB8EC..0x1DB994 (fn_1_X001DB8EC): meta field setup for
// vvCarSmoke (the fields init passed to fn_80057240 by
// vvCarSmoke_getMetaObject). Registers the field at name+12, records the
// kind/flag words on the two field records, and names them from the string
// table at lbl_1_data_284F8 (+44/+52/+60).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed long s32;

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_54288;
extern char lbl_1_data_284F8[];

void fn_1_X001DB8EC() {
    void* meta = lbl_1_bss_54288;
    char* base = lbl_1_data_284F8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 12, 2);
    u8* field = fn_80056674(meta, idx);
    *(u16*)(field + 20) = 4;
    *(u8*)(field + 38) = 0;
    u8* field2 = fn_80056674(meta, idx + 1);
    *(u8*)(field2 + 38) = 0;
    fn_80056738(meta, base + 44, base + 52, base + 60, idx);
}
}
