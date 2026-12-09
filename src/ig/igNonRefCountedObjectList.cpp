// Engine unit .text 0x80058660..0x80058870+: igNonRefCountedObjectList.
#include "ig/ig_meta_class.h"
#include "ig/ig_list.h"

// A field object as seen by the field initialiser: only the members it sets.
struct igFieldOverride {
    igU8          _00[0x1C];
    void*         _1C;
    igU8          _20[0x38 - 0x20];
    igU32         _38;
    igMetaObject* _3C;
    igU8          _40[2];
    igU8          _42;
};

extern "C" {
extern igMetaObject* lbl_802336D0; // igNonRefCountedObjectList class meta
extern void* lbl_802336D4;         // its overridden field's meta slot
extern igMetaObject* lbl_80233854; // igMemoryRefMetaField class meta (when ready)
extern char lbl_801FA750[];        // "igNonRefCountedObjectList"
extern char lbl_801FA76C[];        // "_data"
igMetaObjectRef igDataList_getMetaObject();
igMetaObject* fn_8001EC98();
void fn_8005DE90();
}

extern "C" igMetaObjectRef igNonRefCountedObjectList_getMetaObject();
extern "C" igMetaObject* fn_80058824();
extern "C" void fn_80058870();
extern "C" igU32 fn_80058660();

extern "C" igU32 fn_80058660() {
    igNonRefCountedObjectList* o = new (0) igNonRefCountedObjectList;
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    delete o;
    return v;
}

#pragma dont_inline on
extern "C" void fn_800586E0();
extern "C" void fn_800586E0() {
    fn_80057158(igNonRefCountedObjectList_getMetaObject);
}
#pragma dont_inline reset

extern "C" igMetaObjectRef igNonRefCountedObjectList_getMetaObject() {
    fn_80028178();
    igMetaObjectRef m = fn_80057240(0, &lbl_802336D0, igDataList_getMetaObject,
                                    fn_8001EC98, fn_80058824, lbl_801FA750, 20,
                                    fn_80058660, 0, fn_80058870, 0, 0);
    return m;
}

extern "C" igMetaObject* fn_80058824() {
    if (!lbl_802336D0 || !(lbl_802336D0->_flags & 4))
        fn_800586E0();
    return lbl_802336D0;
}

extern "C" void fn_80058870() {
    igMetaObject* meta = lbl_802336D0;
    igMetaField* f = fn_80056688(meta, lbl_801FA76C);
    igS32 index = meta->_fields->indexOf(f);
    igFieldOverride* c = (igFieldOverride*)fn_8005A4DC((igObject*)f, 1);
    if (!lbl_80233854)
        fn_8005DE90();
    c->_3C = lbl_80233854;
    c->_38 = 0;
    c->_42 = 0;
    c->_1C = &lbl_802336D4;
    fn_800565F4(meta, index, (igMetaField*)c);
}
