// ig unit .text 0x801177CC-0x80117814
// Updates the node and then transforms its point at +0x34 in place.

#include "ig/ig_object.h"

extern "C" {
void fn_80113460(void* self, void* matrix);
void fn_800AD8E4(igF32* out, igF32* in, void* matrix);
}

extern "C" void fn_801177CC(void* self, void* matrix) {
    fn_80113460(self, matrix);
    igF32* p = (igF32*)((char*)self + 0x34);
    fn_800AD8E4(p, p, matrix);
}
