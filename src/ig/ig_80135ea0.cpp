// ig unit .text 0x80135EA0-0x80135F80

#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_80240A60;
extern "C" igMetaObject* lbl_802408D8;
extern "C" void fn_8011D270();
extern "C" void fn_801136D0();
extern "C" bool fn_8005695C(void* self, igMetaObject* meta);
extern "C" void fn_801361E0(void* list, void* object, void (*fn)());
extern "C" void fn_801362B0();
extern "C" void fn_801362B8();

extern "C" void fn_80135EA0(void* list, void* object) {
    if (lbl_80240A60 == 0 || !(lbl_80240A60->_flags & 4))
        fn_8011D270();
    if (fn_8005695C(object, lbl_80240A60)) {
        if (lbl_802408D8 == 0 || !(lbl_802408D8->_flags & 4))
            fn_801136D0();
        if (fn_8005695C(object, lbl_802408D8))
            fn_801361E0(list, object, fn_801362B8);
        else
            fn_801361E0(list, object, fn_801362B0);
    }
}
