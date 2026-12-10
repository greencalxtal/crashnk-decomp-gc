//@ reference: fn_1_C5BC8
#include "rel/twins.h"
// Calls virtual slot 7 of the object with 0x60; when the result is non-null,
// passes it to ${s1} with the object and the argument, and returns that result.
// The 0x60 variant of virtual7_then_call.tpl.
struct VirtObj60 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void* slot7(s32 arg);
};
extern "C" void* ${s1}(void* result, void* object, s32 arg);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    void* result = ((VirtObj60*)arg0)->slot7(0x60);
    if (result != 0) {
        result = ${s1}(result, arg0, arg1);
    }
    return result;
}
