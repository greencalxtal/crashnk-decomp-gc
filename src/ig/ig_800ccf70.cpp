// ig unit .text 0x800CCF70-0x800CCF78
// Engine unit (1 function): stores the word argument at +0x34 of the second
// argument (the first argument is unused).
#include "ig/ig_types.h"

extern "C" void fn_800CCF70(void* unused, void* self, igS32 v) {
    (void)unused;
    *(igS32*)((igU8*)self + 0x34) = v;
}
