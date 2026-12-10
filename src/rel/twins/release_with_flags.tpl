//@ reference: fn_1_25FDAC
// calls fn_1_236F64(object, 0x30, 0xA) when the object is non-null and the
// short count is positive, then returns the object
#include "rel/twins.h"
extern "C" void fn_1_236F64(void* object, s32 a, s32 b);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0 && (short)arg1 > 0) {
        fn_1_236F64(arg0, 0x30, 0xA);
    }
    return arg0;
}
