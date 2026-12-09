// REL unit .text 0x1A2A14..0x1A2AF4 (GUI global accessors, from tu_1a1d54).
//
// Four small accessors on the global singleton at lbl_1_bss_4C070: two
// direct member reads, one through a sub-object, and one bounds-checked
// array element.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Element;

struct ElementList {
    u8 pad00[4];
    Element** array;                // 0x04
    u8 pad08[8];
    s32 count;                      // 0x10
};

struct Global {
    u8 pad00[4];
    void* field04;                  // 0x04
    u8 pad08[0x40];
    ElementList* field48;           // 0x48
    u8 pad4C[0xC];
    void* field58;                  // 0x58
    void* field5C;                  // 0x5C
};

extern Global* lbl_1_bss_4C070;

extern "C" {
void* fn_1_1A2A14() {
    Global* g = lbl_1_bss_4C070;
    if (g != 0) {
        return g->field58;
    }
    return 0;
}

void* fn_1_1A2A38() {
    Global* g = lbl_1_bss_4C070;
    if (g == 0 || g->field04 == 0) {
        return 0;
    }
    return *(void**)((char*)g->field04 + 0x24);
}

void* fn_1_1A2A68() {
    Global* g = lbl_1_bss_4C070;
    if (g != 0) {
        return g->field5C;
    }
    return 0;
}

}
