// Engine unit .text 0x8005E1AC..0x8005E220: assigns a reference-counted global.
#include "ig/ig_object.h"

extern "C" igObject* lbl_80233864;

extern "C" void fn_8005E1AC(igObject* value) {
    igObject* old = lbl_80233864;
    if (old)
        old->release();
    if (value)
        value->addRef();
    lbl_80233864 = value;
}
