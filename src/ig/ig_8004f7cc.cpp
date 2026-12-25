// ig unit .text 0x8004F7CC-0x8004F844: when p is set, calls the 0xE4 slot of the engine pool (lbl_802329D0->_30)
// with the word stored at p, and releases p through fn_8004F95C when flags is positive. Returns p.
#include "ig/ig_object.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_8004F95C(void* p);

extern "C" void* fn_8004F7CC(void* p, igS16 flags) {
    if (p) {
        void* word = *(void**)p;
        if (word) {
            void* pool = lbl_802329D0->_30;
            ((void (*)(void*, void*))VFN(pool, 0xE4))(pool, word);
        }
        if (flags > 0) {
            fn_8004F95C(p);
        }
    }
    return p;
}
