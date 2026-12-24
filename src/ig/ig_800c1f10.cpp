// ig unit .text 0x800C1F10-0x800C209C
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023A698;
extern void* lbl_8023A728;
extern void* lbl_80232FE0;
extern void* lbl_80232A00;
extern void* lbl_80233D30;
extern igF32 lbl_801E7318;
extern char lbl_8020A880[];
void fn_800C80F4();
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_80020F90(void* field, igS32 value);
void fn_8003A1D4(void* field, igF32 value);
void fn_8001F2FC(void* field, igS32 value);
}

struct Field800C1F10 {
    igU8  _00[0x34];
    void* _34;
    void* _38;
    igU8  _3C;
};

static Field800C1F10* fieldAt(void* meta, igS32 index) {
    return (Field800C1F10*)fn_80056674(meta, index);
}

extern "C" void fn_800C1F10() {
    void* meta = lbl_8023A698;
    char* const base = lbl_8020A880;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x28, 0xE);
    Field800C1F10* f0 = fieldAt(meta, n);
    if (!lbl_8023A728)
        lbl_8023A728 = fn_800575B0(lbl_802329D0->_34);
    f0->_38 = lbl_8023A728;
    f0->_3C = 0;
    fieldAt(meta, n + 1)->_38 = lbl_80232A00;
    fieldAt(meta, n + 2)->_38 = lbl_80233D30;
    Field800C1F10* f3 = fieldAt(meta, n + 3);
    if (!lbl_80232FE0)
        lbl_80232FE0 = fn_800575B0(lbl_802329D0->_34);
    f3->_38 = lbl_80232FE0;
    fn_8003A1D4(fieldAt(meta, n + 4), lbl_801E7318);
    fn_8001F2FC(fieldAt(meta, n + 6), 1);
    fieldAt(meta, n + 0xB)->_34 = (void*)fn_800C80F4;
    fn_80056738(meta, base + 0x188, base + 0x1C0, base + 0x1F8, n);
}
