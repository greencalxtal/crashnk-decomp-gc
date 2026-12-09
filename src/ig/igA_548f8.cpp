// Engine unit .text 0x800548F8..0x80054A04: registers the file-handler tables
// of an engine object, lazily creating the shared class descriptors and the
// command table (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802335E0;
extern void* lbl_80233B20;
extern void* lbl_80232AF8;
extern char lbl_801F9D50[];
igS32 fn_80056B18(void* self);
igS32 fn_800566BC(void* self, const char* name, igS32 n);
void* fn_80056674(void* self, igS32 index);
void fn_80056738(void* self, const char* a, const char* b, const char* c, igS32 index);
void* fn_800575B0(void* a);
}

extern "C" void fn_800548F8() {
    void* self = lbl_802335E0;
    igS32 base = fn_80056B18(self);
    fn_800566BC(self, lbl_801F9D50 + 0x18, 3);
    void* e1 = fn_80056674(self, base + 1);
    if (!lbl_80233B20)
        lbl_80233B20 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)e1 + 0x38) = lbl_80233B20;
    void* e2 = fn_80056674(self, base + 2);
    if (!lbl_80232AF8)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)e2 + 0x38) = lbl_80232AF8;
    fn_80056738(self, lbl_801F9D50 + 0x3C, lbl_801F9D50 + 0x48, lbl_801F9D50 + 0x54, base);
}
