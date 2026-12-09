// Engine unit .text 0x8005F430..0x8005F554: igPluginHelper class registration.
#include "ig/ig_twins.h"

extern "C" void fn_8005F2B0();
extern "C" void fn_8005F5A0();
extern "C" char lbl_801FAF50[];

IG_GMO_FULL(igPluginHelper_getMetaObject, lbl_802338F0, fn_80058D54,
            fn_80010750, fn_8005F554, lbl_801FAF60, 0x18, 0, fn_8005F2B0, 0,
            fn_8005F5A0, 0, lbl_801FAF50)
