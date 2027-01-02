// REL unit .text 0xD53D8..0xD546C (inside auto/tu_0d5344): destructor: vtable
// pair, release of the owned object at +0x10 (with its virtual slot 0x2C),
// detach of the embedded handle at +4, optional free.

#include "ig/ig_vtable_header.h"

extern "C" {
extern char lbl_1_data_121A4[];
void fn_1_13AE44(void*, int);
void fn_1_AE80C(void*, int);
void fn_80006E00(void*);

struct RelVObj {
    IG_MWCC_VT_HEADER();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual void release(char* x);
};

char* fn_1_D53D8(char* self, short mode) {
    if (self != 0) {
        *(void**)(self + 0xC) = lbl_1_data_121A4;
        *(void**)(self + 4) = lbl_1_data_121A4 + 8;
        char* obj = *(char**)(self + 0x10);
        fn_1_13AE44(obj, -1);
        ((RelVObj*)*(void**)obj)->release(obj);
        fn_1_AE80C(self + 4, 0);
        if ((short)mode > 0)
            fn_80006E00(self);
    }
    return self;
}
}
