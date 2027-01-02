// REL unit .text 0x13AE44..0x13AEC4 (inside auto/tu_13ae44): deleting
// destructor of a list owner: walks self->4, destroys each node's object and
// releases the node through vtable slot 0x2C, then deletes self when flag > 0.

#include "ig/ig_vtable_header.h"

extern "C" {
void fn_1_13A6D8(void*);
void fn_80006E00(void*);

char* fn_1_13AE44(char* self, short flag) {
    if (self != 0) {
        char* node = *(char**)(self + 4);
        while (node != 0) {
            fn_1_13A6D8(*(void**)node);
            char* next = *(char**)(node + 4);
            void* owner = *(void**)self;
            struct VCall {  // slot 0x2C = 8 + 4 * 9 dummies
    IG_MWCC_VT_HEADER();
                virtual void d08(); virtual void d0c(); virtual void d10(); virtual void d14();
                virtual void d18(); virtual void d1c(); virtual void d20(); virtual void d24();
                virtual void d28(); virtual void call(void* n);
            };
            ((VCall*)owner)->call(node);
            node = next;
        }
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
}
