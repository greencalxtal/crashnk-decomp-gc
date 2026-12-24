// ig unit .text 0x800D7074-0x800D715C: field setup of igPrimLengthArray's class.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" igMetaObject* lbl_8023ACC8;
extern "C" char lbl_80210E68[];
extern "C" void* lbl_80233D1C;
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" void fn_80071258();
extern "C" void fn_80071A18(void* field, igS32 value);
extern "C" void fn_800D6D58();

extern "C" void fn_800D7074() {
    igMetaObject* m = lbl_8023ACC8;
    igS32 n = fn_80056B18(m);
    char* d = lbl_80210E68;
    fn_800566BC(m, d + 0x14, 3);

    void* f = fn_80056674(m, n);
    if (lbl_80233D1C == 0)
        fn_80071258();
    FLD(void*, f, 0x3C) = lbl_80233D1C;
    FLD(igU8, f, 0x35) = 1;
    FLD(igU8, f, 0x40) = 1;
    FLD(igU8, f, 0x41) = 1;

    fn_80071A18(fn_80056674(m, n + 2), 0x20);
    fn_80056738(m, d + 0x44, d + 0x50, d + 0x5C, n);
    FLD(void*, lbl_8023ACC8, 0x3C) = (void*)fn_800D6D58;
}
