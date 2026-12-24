// Engine unit .text 0x8011D408..0x8011D55C (1 function): the field-list
// initialiser of one engine class. It registers four creators on the class
// meta (lbl_80240A60), then adds two fields whose slot word comes from the
// lazily created globals lbl_80239D50 / lbl_80240A88, and a third field with
// its flags set and the type value -1. The name, slot and offset tables sit
// in lbl_80219D98.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" char lbl_80219D98[];
extern "C" igMetaObject* lbl_80240A60;
extern "C" void* lbl_80239D50;
extern "C" void* lbl_80240A88;
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_80045A94(void* field, igS32 value);

extern "C" void fn_8011D408() {
    igMetaObject* meta = lbl_80240A60;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_80219D98 + 0x14, 4);

    igU8* f = (igU8*)fn_80056674(meta, n);
    if (lbl_80239D50 == 0)
        lbl_80239D50 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80239D50;

    f = (igU8*)fn_80056674(meta, n + 1);
    if (lbl_80240A88 == 0)
        lbl_80240A88 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80240A88;
    f[0x24] = 3;
    f[0x34] = 1;
    f[0x26] = 0;
    f[0x28] = 4;
    f[0x27] = 4;
    f[0x29] = 4;

    f = (igU8*)fn_80056674(meta, n + 3);
    fn_80045A94(f, -1);
    f[0x26] = 0;

    fn_80056738(meta, lbl_80219D98 + 0x48, lbl_80219D98 + 0x58, lbl_80219D98 + 0x68, n);
}
