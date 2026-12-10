//@ reference: fn_1_C42D4
// script-event handler: dispatch event id 0x110 through the object's vtable
// slot at +0x1C, then, when it returns non-null, apply with (ret, e, x, a, b, c).
#include "rel/twins.h"

extern "C" s32 ${s1}(s32 ret, TwinEvtObject* e, s32 x, s32 a, s32 b, s32 c);

extern "C" s32 ${name}(TwinEvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(0x110);
    if (ret != 0) {
        ret = ${s1}(ret, e, x, a, b, c);
    }
    return ret;
}
