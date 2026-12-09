// Engine unit .text 0x8005E138..0x8005E1AC: assigns a reference-counted global.
#include "ig/ig_object.h"

extern "C" igObject* lbl_80233860;

extern "C" void fn_8005E138(igObject* value) {
    igObject* old = lbl_80233860;
    if (old)
        old->release();
    if (value)
        value->addRef();
    lbl_80233860 = value;
}
