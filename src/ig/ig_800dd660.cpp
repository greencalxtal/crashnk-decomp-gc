// Engine unit .text 0x800DD660-0x800DD75C (fn_800DD660): registers the slot
// entries of the meta object lbl_8023AD40, stores the shared value
// lbl_80232B50 into one entry and the callback fn_800DD76C into another.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023AD40;
extern void* lbl_80232B50;
extern char lbl_802115D8[];
void* fn_800DD76C(void);
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_80031D30(void* field, const char* name);
void fn_80071A18(void* field, igS32 value);
}

extern "C" void fn_800DD660() {
    void* g = lbl_8023AD40;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_802115D8 + 0x18, 5);
    void* obj = fn_80056674(g, n);
    if (lbl_80232B50 == 0)
        lbl_80232B50 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)obj + 0x38) = lbl_80232B50;
    obj = fn_80056674(g, n + 1);
    fn_80031D30(obj, lbl_802115D8 + 0xA8);
    *(void**)((char*)obj + 0x34) = (void*)fn_800DD76C;
    fn_80071A18(fn_80056674(g, n + 3), 1);
    fn_80056738(g, lbl_802115D8 + 0x6C, lbl_802115D8 + 0x80, lbl_802115D8 + 0x94, (void*)n);
}
