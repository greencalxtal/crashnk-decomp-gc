// REL unit .text 0xF8D0..0xF960 (fn_1_F8D0, 0x90 bytes).
//
// Picks one of two name strings from lbl_1_data_1F00 (flag byte obj[0x15]
// selects +0xF0 or +0x104), resolves it through fn_1_4C084, looks up a kind
// name from obj[0x10] (fn_1_FB48 -> fn_1_4BF1C) and passes both to the
// variadic fn_1_13A2DC with the "%s\n%s" format at +0x114.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char lbl_1_data_1F00;
extern "C" int fn_1_FB48(void* obj);
extern "C" const char* fn_1_4BF1C(int id);
extern "C" const char* fn_1_4C084(const char* s);
extern "C" void fn_1_13A2DC(void* a, void* b, const char* fmt, ...);

extern "C" void fn_1_F8D0(void* obj, void* a1, void* a2) {
    char* base = (char*)&lbl_1_data_1F00;
    const char* name;
    if (((unsigned char*)obj)[0x15] != 0) {
        name = fn_1_4C084(base + 0xF0);
    } else {
        name = fn_1_4C084(base + 0x104);
    }
    fn_1_13A2DC(a1, a2, base + 0x114, name, fn_1_4BF1C(fn_1_FB48(obj)));
}
