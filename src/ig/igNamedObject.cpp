// Engine unit igNamedObject / igNamedObjectList:
//   .text 0x80058140..0x80058660, .data 0x801FA608..0x801FA69C,
//   .bss  0x802336C0..0x802336D0.
#include "ig/ig_meta_class.h"
#include "ig/ig_list.h"

class igNamedObject : public igObject {
public:
    igNamedObject() {}
    ~igNamedObject() {}
    virtual igMetaObject* getMeta();
    static igMetaObject* _Meta;
    igStringRef _name;
};

extern "C" igMetaField* fn_80069FBC(igMetaObject*); // igStringMetaField factory
typedef igMetaField* (*igMetaFieldCreator)(igMetaObject*);

// ---- .bss
igMetaObject* igNamedObject::_Meta;
extern "C" igMetaField* lbl_802336C4; // meta field slot of _name (read by other units)
igMetaField* lbl_802336C4;
igMetaObject* igNamedObjectList::_Meta;
static igU32 s_pad_802336CC;

// ---- .data (registration tables: field creators, names, meta slots, offsets)
static char s_className[] = "igNamedObject";
static igMetaFieldCreator s_creators[1] = { fn_80069FBC };
static char s_field0[] = "_name";
static const char* s_fieldNames[1] = { s_field0 };
static igMetaField** s_fieldSlots[1] = { &lbl_802336C4 };
static igS32 s_fieldOffsets[21] = { 8 };
extern "C" void fn_800581FC();
extern "C" void fn_800584B0();
static void (*s_listRegister[2])() = { fn_800581FC, 0 };
static char s_listName[20] = "igNamedObjectList";

extern "C" igMetaObjectRef igNamedObject_getMetaObject();
extern "C" igMetaObject* fn_80058340();
extern "C" void fn_8005838C();
extern "C" igU32 fn_80058140();
extern "C" igMetaObject* fn_800585F4();
extern "C" igMetaObjectRef fn_800584D8();
extern "C" igMetaObjectRef igObjectList_getMetaObject();
extern "C" igMetaObject* fn_80023988();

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
    igMetaObjectRef m = fn_80057240(0, &igNamedObject::_Meta, fn_80058D54,
                                    fn_80010750, fn_80058340, s_className, 12,
                                    fn_80058140, 0, fn_8005838C, 0, 0);
    return m;
}

extern "C" igMetaObject* fn_80058340() {
    if (!igNamedObject::_Meta || !(igNamedObject::_Meta->_flags & 4))
        fn_800581FC();
    return igNamedObject::_Meta;
}

extern "C" void fn_8005838C() {
    igMetaObject* meta = igNamedObject::_Meta;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, s_creators, 1);
    fn_80069550(fn_80056674(meta, n), 0);
    fn_80056738(meta, s_fieldNames, s_fieldSlots, s_fieldOffsets, n);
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
    igMetaObjectRef m = fn_80057240(0, &igNamedObjectList::_Meta,
                                    igObjectList_getMetaObject, fn_80023988,
                                    fn_800585F4, s_listName, 20, fn_80058418,
                                    0, 0, 0, (void**)s_listRegister);
    return m;
}

extern "C" igMetaObject* fn_800585F4() {
    if (!igNamedObjectList::_Meta || !(igNamedObjectList::_Meta->_flags & 4))
        fn_800584B0();
    return igNamedObjectList::_Meta;
}

extern "C" igMetaObject* fn_80058640() {
    return igNamedObjectList::_Meta;
}

extern "C" igMetaObject* fn_80058650() {
    return igNamedObject::_Meta;
}
