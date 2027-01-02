// REL unit .text 0x4C3F8..0x4C430: destroy the global object through its
// vtable's 0x5C slot.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

extern "C" extern void* lbl_80233CF8;

struct V {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); virtual void d06();
    virtual void d07(); virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13();
    virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual long long get();
};

extern "C" long long fn_1_4C3F8(void) {
    V* object = (V*)lbl_80233CF8;
    return object->get();
}
