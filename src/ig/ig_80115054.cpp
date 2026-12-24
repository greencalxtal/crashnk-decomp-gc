// Engine unit .text 0x80115054..0x801151E8: registers the traversal callback
// matching the class `meta` derives from. Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_object.h"

extern "C" {
extern igMetaObject* lbl_80240A60;
extern igMetaObject* lbl_802408A8;
extern igMetaObject* lbl_802422C8;
extern igMetaObject* lbl_802408D8;
void fn_8011D270();
void fn_80112030();
void fn_80134DAC();
void fn_801136D0();
void fn_80135EA0(void* self, igMetaObject* meta);
igU8 fn_8005695C(igMetaObject* self, igMetaObject* target);
void* fn_801361E0(void* t, void* value, void* fn);
void fn_80116178();
void fn_80116180();
void fn_80116274();
void fn_80116428();
}

#define LAZY_META(NAME, SLOT, ARK)        \
    static inline igMetaObject* NAME() {  \
        if (SLOT == 0 || !(SLOT->_flags & 4)) \
            ARK();                        \
        return SLOT;                      \
    }
LAZY_META(meta0, lbl_80240A60, fn_8011D270)
LAZY_META(meta1, lbl_802408A8, fn_80112030)
LAZY_META(meta2, lbl_802422C8, fn_80134DAC)
LAZY_META(meta3, lbl_802408D8, fn_801136D0)

extern "C" void fn_80115054(void* self, igMetaObject* meta) {
    fn_80135EA0(self, meta);
    if (fn_8005695C(meta, meta0())) {
        if (fn_8005695C(meta, meta1()))
            fn_801361E0(self, meta, (void*)fn_80116428);
        else if (fn_8005695C(meta, meta2()))
            fn_801361E0(self, meta, (void*)fn_80116274);
        else if (fn_8005695C(meta, meta3()))
            fn_801361E0(self, meta, (void*)fn_80116180);
        else
            fn_801361E0(self, meta, (void*)fn_80116178);
    }
}
