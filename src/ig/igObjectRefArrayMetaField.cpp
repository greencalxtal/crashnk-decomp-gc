// Engine unit .text 0x8005D144..0x8005D378: igObjectRefArrayMetaField meta.
// The class block of a meta field class: arkRegister wrapper, getMetaObject
// (builder method returning an igMetaObjectRef), class-meta guard, a meta
// getter, the field initialiser and its list registration.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233840; // igObjectRefArrayMetaField class meta
extern igMetaObject* lbl_80233844; // its list meta
extern igMetaObject* lbl_80233850; // meta returned by fn_8005D2DC
extern igU8 lbl_801FAB08[];       // registration tables (list pair first)
extern char lbl_801FAB10[];       // "igObjectRefArrayMetaField"
extern igU8 lbl_802335F0[];       // global read by fn_80046340
igMetaObjectRef fn_8005DEB8();
igMetaObject* fn_8004E1C0();
igMetaObject* fn_800561D8(igMetaObject*, igMetaObject*);
void fn_80046340(igU8*, igMetaObject*);
void fn_80054E54(igMetaObject*);
void fn_80045A94(igMetaField*, igS32);
igU32 fn_8005D060();
}

extern "C" void fn_8005D144();
extern "C" igMetaObjectRef igObjectRefArrayMetaField_getMetaObject();
extern "C" igMetaObject* fn_8005D290();
extern "C" igMetaObject* fn_8005D2DC();
extern "C" void fn_8005D2EC();
extern "C" void fn_8005D378();

extern "C" void fn_8005D144() {
    fn_80057158(igObjectRefArrayMetaField_getMetaObject);
}

extern "C" igMetaObjectRef igObjectRefArrayMetaField_getMetaObject() {
    fn_80028178();
    igMetaObjectRef m;
    fn_80057240(0, &lbl_80233840, fn_8005DEB8, fn_8005D2DC, fn_8005D290,
                lbl_801FAB10, 68, fn_8005D060, 0, fn_8005D2EC, 0,
                (void**)lbl_801FAB08);
    return m;
}

extern "C" igMetaObject* fn_8005D290() {
    if (!lbl_80233840 || !(lbl_80233840->_flags & 4))
        fn_8005D144();
    return lbl_80233840;
}

extern "C" igMetaObject* fn_8005D2DC() {
    return lbl_80233850;
}

extern "C" void fn_8005D2EC() {
    igMetaObject* meta = lbl_80233840;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_801FAB08 + 36, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, lbl_801FAB08 + 48, lbl_801FAB08 + 52, lbl_801FAB08 + 56, n);
}

extern "C" void fn_8005D378() {
    if (!lbl_80233844) {
        lbl_80233844 = fn_800561D8(lbl_80233840, fn_8004E1C0());
        if (lbl_80233844) {
            fn_80046340(*(igU8**)lbl_802335F0, lbl_80233844);
            *(igS16*)((char*)lbl_80233844 + 18) =
                *(igS32*)((char*)lbl_802335F0 + 12) - 1;
            fn_80054E54(lbl_80233844);
        }
    }
}
