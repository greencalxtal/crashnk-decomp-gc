// Engine unit .text 0x80054CEC..0x80054D68: assigns a reference-counted string
// to the field at +0x0C (add the new reference, release the old one, store).
#include "ig/ig_object.h"

extern "C" void fn_80054CEC(void* self, igStringRef* src) {
    igStringRef* dst = (igStringRef*)((char*)self + 0x0C);
    if (src->_p) {
        igStringHeader* h = (igStringHeader*)(src->_p - 8);
        h->count++;
    }
    if (dst->_p) {
        igStringHeader* h = (igStringHeader*)(dst->_p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    dst->_p = src->_p;
}
