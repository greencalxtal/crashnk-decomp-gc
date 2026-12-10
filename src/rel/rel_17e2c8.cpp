// REL unit .text 0x17E2C8..0x17E36C: lazy singleton registration with a
// function-pointer argument. Takes a reference-counted object from
// fn_80100948(0), initialises the singleton at lbl_1_bss_49760 through
// fn_80057158(vvInstancedActor_getMetaObject) when its state bit 2 is clear,
// registers fn_1_17E36C with it through fn_801361BC, then releases the object
// through fn_800590E4 when the count in the low 23 bits is exhausted.
// 2 more copies with other singleton and callback symbols.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void* fn_80100948(int);
extern "C" void fn_801361BC(void* object, void* arg, void (*callback)());
extern "C" void fn_800590E4(void* object);
extern "C" void fn_80057158(void (*callback)());
extern "C" void vvInstancedActor_getMetaObject();
extern "C" void fn_1_17E36C();
extern "C" TwinSingleton* lbl_1_bss_49760;

extern "C" void fn_1_17E2C8() {
    TwinRefCounted* object = (TwinRefCounted*)fn_80100948(0);
    TwinRefCounted* keep = object;
    TwinRefCounted*& slot = object;
    if (lbl_1_bss_49760 == 0 || (lbl_1_bss_49760->state & 4) == 0) {
        fn_80057158(vvInstancedActor_getMetaObject);
    }
    fn_801361BC(keep, lbl_1_bss_49760, fn_1_17E36C);
    if (slot != 0) {
        slot->refs--;
        if ((slot->refs & 0x7FFFFF) == 0) {
            fn_800590E4(slot);
        }
    }
}
