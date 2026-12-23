// Engine unit .text 0x80144ADC..0x80144B58 (fn_80144ADC, 1 function): takes a
// reference on the new node, swaps it into self+0x08 and notifies self+0x10.
#include "ig/ig_twins.h"

extern "C" void fn_80112E94(void* a, void* b);

static void ig_unref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4((igObject*)p);
    }
}

extern "C" void fn_80144ADC(char* self, char* p) {
    if (p) *(igU32*)(p + 4) += 1;
    ig_unref(*(void**)(self + 0x08));
    *(void**)(self + 0x08) = p;
    fn_80112E94(*(void**)(self + 0x10), *(void**)(p + 0x08));
}
