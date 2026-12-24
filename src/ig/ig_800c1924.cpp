// ig unit .text 0x800C1924-0x800C1A98
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023A670;
extern void* lbl_8023A728;
extern char lbl_8020A138[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_80020F90(void* field, igS32 value);
}

struct Field800C1924 {
    igU8  _00[0x34];
    void* _34;
    void* _38;
    igU8  _3C;
};

static void setFieldWord(void* meta, igS32 index, igS32 value) {
    Field800C1924* f = (Field800C1924*)fn_80056674(meta, index);
    f->_34 = (void*)value;
    fn_80020F90(f, 0);
}

extern "C" void fn_800C1924() {
    void* meta = lbl_8023A670;
    char* const base = lbl_8020A138;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x24, 7);
    Field800C1924* f = (Field800C1924*)fn_80056674(meta, n);
    if (!lbl_8023A728)
        lbl_8023A728 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_8023A728;
    f->_3C = 0;
    setFieldWord(meta, n + 1, 0x20);
    setFieldWord(meta, n + 2, 0x10);
    setFieldWord(meta, n + 3, 0x10);
    setFieldWord(meta, n + 4, 0x20);
    setFieldWord(meta, n + 5, 0x10);
    setFieldWord(meta, n + 6, 0x10);
    fn_80056738(meta, base + 0x9C, base + 0xB8, base + 0xD4, n);
}
