//@ reference: fn_1_17E2C8
// lazy singleton registration whose init call takes a function pointer:
// takes a reference-counted object from fn_80100948(0), initialises the
// singleton ${s2} through fn_80057158(${s3}) when its state bit 2 is clear,
// registers ${s5} with it through fn_801361BC, then releases the object
// through fn_800590E4 when the count in the low 23 bits is exhausted.
#include "rel/twins.h"

extern "C" void* fn_80100948(int);
extern "C" void fn_801361BC(void*, void*, void (*)());
extern "C" void fn_800590E4(void*);
extern "C" void fn_80057158(void (*)());
extern "C" void ${s3}();
extern "C" void ${s5}();
extern "C" TwinSingleton* ${s2};

extern "C" void ${name}() {
    TwinRefCounted* object = (TwinRefCounted*)fn_80100948(0);
    TwinRefCounted* keep = object;
    TwinRefCounted*& slot = object;
    if (${s2} == 0 || (${s2}->state & 4) == 0) {
        fn_80057158(${s3});
    }
    fn_801361BC(keep, ${s2}, ${s5});
    if (slot != 0) {
        slot->refs--;
        if ((slot->refs & 0x7FFFFF) == 0) {
            fn_800590E4(slot);
        }
    }
}
