// ig unit .text 0x801304F8-0x80130544: when the object at +0x68 is set, calls its virtual
// slot 0x78, then resets the matrix at +0x20 to the identity.
#include "ig/ig_twins.h"

extern "C" void fn_800A66FC(void* m);

extern "C" void fn_801304F8(igU8* self) {
    igU8* sub = *(igU8**)(self + 0x68);
    if (sub) {
        void** vt = *(void***)sub;
        ((void (*)(void*))vt[0x78 / 4])(sub);
        fn_800A66FC(self + 0x20);
    }
}
