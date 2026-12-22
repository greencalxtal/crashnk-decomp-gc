// REL unit .text 0xE37F4..0xE3838 (HUD): picks one of 26 label pointers out of
// a local copy of the rodata table.

struct LabelTable {
    void* p[26];
};

extern "C" const LabelTable lbl_1_rodata_15908;

extern "C" void* fn_1_E37F4(int i) {
    LabelTable t = lbl_1_rodata_15908;
    return t.p[i];
}
