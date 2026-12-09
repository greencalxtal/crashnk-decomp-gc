// REL unit .text 0x1B21D0..0x1B228C: destructor of one instantiation of a
// reference-counted pointer array (45 copies in tu_1b1a94, template
// src/rel/twins/refarray_dtor.tpl; the constructor next to it is
// rel/ui_1b228c.cpp). Names are placeholders: only offsets and callees are
// verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void* lbl_1_data_251DC[];
extern "C" void fn_800590E4(TwinRefObj* obj);
extern "C" void fn_1_1B8E20(void* ptr);
extern "C" void fn_80006E00(void* ptr);
extern "C" TwinRefArray* fn_1_1B21D0(TwinRefArray* self, short flags) {
    if (self != 0) {
        self->vtable = lbl_1_data_251DC;
        for (int i = 0; i < self->count; i++) {
            TwinRefObj** items = self->items;
            TwinRefObj* o = items[i];
            if (o != 0) {
                o->refs--;
                if ((o->refs & 0x7FFFFF) == 0) {
                    fn_800590E4(o);
                }
            }
            items[i] = 0;
        }
        if (self->items != 0) {
            fn_1_1B8E20(self->items);
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
