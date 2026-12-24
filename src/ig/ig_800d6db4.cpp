// ig unit .text 0x800D6DB4-0x800D6EAC: field setup of the class of lbl_8023ACC0.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" igMetaObject* lbl_8023ACC0;
extern "C" char lbl_80210E58[];
extern "C" char lbl_8023ACC4[];
extern "C" void* lbl_80233D34;
extern "C" void fn_80071C74();
extern "C" void fn_80052DC8(void* field, igU32 value);

extern "C" void fn_800D6DB4() {
    igMetaObject* meta = lbl_8023ACC0;
    void* field = fn_80056688(meta, lbl_80210E58);
    igS32 index = ((igFieldArray*)meta->_fields)->indexOf(field);
    igMetaField* f = fn_8005A4DC(field, 1);
    if (lbl_80233D34 == 0)
        fn_80071C74();
    FLD(void*, f, 0x3C) = lbl_80233D34;
    f->_38 = 0;
    fn_80052DC8(f, 0);
    FLD(igU8, f, 0x35) = 1;
    FLD(igU8, f, 0x40) = 1;
    FLD(igU8, f, 0x41) = 1;
    f->_1C = lbl_8023ACC4;
    fn_800565F4(meta, index, f);
}
