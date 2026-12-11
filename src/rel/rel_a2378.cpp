// REL unit .text 0xA2378..0xA23F8 (inside auto/tu_0a20f8): find the 0x58-byte
// record whose name at +0x14 matches, or null.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int strcmp(const char* left, const char* right);

extern "C" char* fn_1_A2378(char* self, const char* name) {
    unsigned count = *(unsigned*)(self + 0x4);
    char* record = *(char**)(self + 0x8);
    for (unsigned i = 0; i < count; i++, record += 0x58) {
        if (strcmp(record + 0x14, name) == 0) {
            return record;
        }
    }
    return 0;
}
