// REL unit .text 0x20EB0..0x20EEC: forward the request's object to the
// singleton's 0x34 virtual slot.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

extern "C" extern char lbl_1_bss_7178[];

struct V {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual int get(void* object);
};

extern "C" int fn_1_20EB0(char* self) {
    void* object = *(void**)self;
    char* singleton = *(char**)lbl_1_bss_7178;
    return ((V*)(singleton + 4))->get(object);
}
