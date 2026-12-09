// Engine unit .text 0x80058140..0x80058660 (igNamedObject, igNamedObjectList).
#include "ig/ig_meta_class.h"
#include "ig/ig_list.h"

class igNamedObject : public igObject {
public:
    igNamedObject() {}
    ~igNamedObject() {}
    virtual igMetaObject* getMeta();
    igStringRef _name;
};

extern "C" {
extern igMetaObject* lbl_802336C0; // igNamedObject class meta
extern igMetaObject* lbl_802336C8; // igNamedObjectList class meta
struct igNamedObjectData {         // .data blob at lbl_801FA608
    char        name[16];          // "igNamedObject"
    void*       creators[1];
    char        field0[8];         // "_name"
    const char* names[1];
    void*       slots[1];
    igS32       offsets[1];
};
extern igNamedObjectData lbl_801FA608;
extern void* lbl_801FA680[];        // igNamedObjectList registration + name
}

extern "C" igMetaObjectRef igNamedObject_getMetaObject();
extern "C" igMetaObject* fn_80058340();
extern "C" void fn_8005838C();
extern "C" igU32 fn_80058140();
extern "C" igMetaObject* fn_800585F4();
extern "C" igMetaObjectRef fn_800584D8();
extern "C" igMetaObjectRef igObjectList_getMetaObject();
extern "C" igMetaObject* fn_80023988();
extern "C" char lbl_801FA688[];

extern "C" igU32 fn_80058140() {
    igNamedObject* o = new (0) igNamedObject;
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    delete o;
    return v;
}

#pragma dont_inline on
extern "C" void fn_800581FC() {
    fn_80057158(igNamedObject_getMetaObject);
}
#pragma dont_inline reset

extern "C" igMetaObjectRef igNamedObject_getMetaObject() {
    fn_80028178();
    igMetaObjectRef m = fn_80057240(0, &lbl_802336C0, fn_80058D54, fn_80010750,
                                    fn_80058340, lbl_801FA608.name, 12,
                                    fn_80058140, 0, fn_8005838C, 0, 0);
    return m;
}

extern "C" igMetaObject* fn_80058340() {
    if (!lbl_802336C0 || !(lbl_802336C0->_flags & 4))
        fn_800581FC();
    return lbl_802336C0;
}

extern "C" void fn_8005838C() {
    igNamedObjectData* d = &lbl_801FA608;
    igMetaObject* meta = lbl_802336C0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, d->creators, 1);
    fn_80069550(fn_80056674(meta, n), 0);
    fn_80056738(meta, d->names, d->slots, d->offsets, n);
}

extern "C" igU32 fn_80058418() {
    igNamedObjectList* o = new (0) igNamedObjectList;
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    delete o;
    return v;
}

#pragma dont_inline on
extern "C" void fn_800584B0() {
    fn_80057158(fn_800584D8);
}
#pragma dont_inline reset

extern "C" igMetaObjectRef fn_800584D8() {
    fn_80028178();
    igMetaObjectRef m = fn_80057240(0, &lbl_802336C8, igObjectList_getMetaObject,
                                    fn_80023988, fn_800585F4, lbl_801FA688, 20,
                                    fn_80058418, 0, 0, 0, lbl_801FA680);
    return m;
}

extern "C" igMetaObject* fn_800585F4() {
    if (!lbl_802336C8 || !(lbl_802336C8->_flags & 4))
        fn_800584B0();
    return lbl_802336C8;
}

extern "C" igMetaObject* fn_80058640() {
    return lbl_802336C8;
}

extern "C" igMetaObject* fn_80058650() {
    return lbl_802336C0;
}
