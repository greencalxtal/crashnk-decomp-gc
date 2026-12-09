// Engine unit .text 0x80055FB0..0x8005606C: creates an object and hands out a
// counted reference to it.
#include "ig/ig_twins.h"

extern "C" void fn_80055FB0(igObject** out, void* a, void* b) {
    igObject* v[2];
    v[0] = (igObject*)fn_800561D8((igMetaObject*)a, b);
    IG_META_RETURN(v, out)
}
