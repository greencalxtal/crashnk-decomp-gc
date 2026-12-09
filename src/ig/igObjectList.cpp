// Engine unit .text 0x8005C314..0x8005C66C: igObjectList.
#include "ig/ig_meta_class.h"
#include "ig/ig_list.h"

// Field object as seen by the field initialiser (see igNonRefCountedObjectList.cpp).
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
extern igMetaObject* lbl_80233838; // igObjectList class meta
extern void* lbl_8023383C;         // its overridden field's meta slot
extern igMetaObject* lbl_80233854; // igMemoryRefMetaField class meta (when ready)
extern char lbl_801FAA08[];        // "igObjectList"
extern char lbl_801FAA18[];        // "_data"
igMetaObjectRef igDataList_getMetaObject();
igMetaObject* fn_8001EC98();
void fn_8005DE90();
}

extern "C" igMetaObjectRef igObjectList_getMetaObject();
extern "C" igMetaObject* fn_8005C4D8();
extern "C" void fn_8005C524();
extern "C" igU32 fn_8005C314();

extern "C" igU32 fn_8005C314() {
    igObjectList* o = new (0) igObjectList;
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    delete o;
    return v;
}

extern "C" void fn_8005C394();
#pragma dont_inline on
extern "C" void fn_8005C394() {
    fn_80057158(igObjectList_getMetaObject);
}
#pragma dont_inline reset

extern "C" igMetaObjectRef igObjectList_getMetaObject() {
    fn_80028178();
    igMetaObjectRef m = fn_80057240(0, &lbl_80233838, igDataList_getMetaObject,
                                    fn_8001EC98, fn_8005C4D8, lbl_801FAA08, 20,
                                    fn_8005C314, 0, fn_8005C524, 0, 0);
    return m;
}

extern "C" igMetaObject* fn_8005C4D8() {
    if (!lbl_80233838 || !(lbl_80233838->_flags & 4))
        fn_8005C394();
    return lbl_80233838;
}

extern "C" void fn_8005C524() {
    igMetaObject* meta = lbl_80233838;
    igMetaField* f = fn_80056688(meta, lbl_801FAA18);
    igS32 index = meta->_fields->indexOf(f);
    igFieldOverride* c = (igFieldOverride*)fn_8005A4DC((igObject*)f, 1);
    if (!lbl_80233854)
        fn_8005DE90();
    c->_3C = lbl_80233854;
    c->_38 = 0;
    c->_1C = &lbl_8023383C;
    fn_800565F4(meta, index, (igMetaField*)c);
}

// Virtual call on the igMemoryRefMetaField class meta (vtable +0xC4) with the
// byte count `count * elementSize`; `this` is a meta field with the element
// size at +0x40. The vtable model only fixes the slot: EABI reserves two
// header words, so 47 empty virtuals put resize() at byte 0xC4.
struct igSizedField {
    igU8  _00[0x40];
    igS32 elementSize;
};
class igMemoryRefMeta {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void resize(void* data, igS32 size); // vtable +0xC4
};
extern "C" void fn_8005C5FC(igSizedField* self, void* arg, igS32 count) {
    igS32 size = self->elementSize;
    if (!lbl_80233854)
        fn_8005DE90();
    ((igMemoryRefMeta*)lbl_80233854)->resize(arg, count * size);
}
