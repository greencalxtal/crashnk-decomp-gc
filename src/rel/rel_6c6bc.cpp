// REL unit .text 0x6C6BC..0x6C754 (inside auto/tu_6bd4): switch the state of
// the +0x1C..+0x1E fields of an object through the owner's virtual slot 0x14.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

struct Owner {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual unsigned char sw(char* obj, int one, unsigned char flag, int value);  // 0x14
};

extern "C" {
void fn_1_6C6BC(char* self, char* obj, int value, unsigned char flag);
}

void fn_1_6C6BC(char* self, char* obj, int value, unsigned char flag) {
    if ((signed char)value == (signed char)*(unsigned char*)(obj + 0x1E) && flag == 0)
        return;
    unsigned char old = *(unsigned char*)(obj + 0x1C);
    *(unsigned char*)(obj + 0x1C) = 0;
    unsigned char r = reinterpret_cast<Owner*>(self)->sw(obj, 1, *(unsigned char*)(obj + 0x1E), value);
    if (r == 0) {
        *(unsigned char*)(obj + 0x1C) = old;
    } else {
        *(unsigned char*)(obj + 0x1D) = *(unsigned char*)(obj + 0x1E);
        *(unsigned char*)(obj + 0x1E) = value;
    }
}
