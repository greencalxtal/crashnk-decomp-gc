// ig unit .text 0x800C2B58-0x800C2CB0
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* names, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 first);
}
extern "C" {
extern void* lbl_8023A700;
extern void* lbl_80239B54;
extern char lbl_8020ADD8[];
void fn_80031D30(void* field, const char* name);
void fn_800ADDB8(void);
void* fn_800C2D0C(void);
void fn_800C2CB0(void);
}

struct Field800C2B58 {
    igU8  _00[0x26];
    igU8  _26;
    igU8  _27[0x34 - 0x27];
    void* _34;
};

/* The fields with a default object have byte flags at +0x35. */
struct AttrField800C2B58 {
    igU8  _00[0x35];
    igU8  _35;
    igU8  _36[0x3C - 0x36];
    void* _3C;
    igU8  _40;
    igU8  _41;
};

/* Attribute flags of a field whose default is lbl_80239B54. */
static inline void attribute(AttrField800C2B58* f) {
    if (!lbl_80239B54)
        fn_800ADDB8();
    f->_3C = lbl_80239B54;
    f->_35 = 1;
    f->_40 = 1;
    f->_41 = 1;
}

extern "C" void fn_800C2B58() {
    void* meta = lbl_8023A700;
    char* const base = lbl_8020ADD8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 6);
    Field800C2B58* f = (Field800C2B58*)fn_80056674(meta, n);
    fn_80031D30(f, base + 0xF4);
    f->_26 = 0;
    f->_34 = (void*)fn_800C2D0C;
    ((Field800C2B58*)fn_80056674(meta, n + 1))->_26 = 0;
    attribute((AttrField800C2B58*)fn_80056674(meta, n + 2));
    attribute((AttrField800C2B58*)fn_80056674(meta, n + 3));
    fn_80056738(meta, base + 0xAC, base + 0xC4, base + 0xDC, n);
    *(void**)((char*)lbl_8023A700 + 0x40) = (void*)fn_800C2CB0;
}
