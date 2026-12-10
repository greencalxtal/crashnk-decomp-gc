//@ reference: fn_1_201E5C
// VV subsystem setup: sets ${s1}+4 and +8 to 0xFFFF, calls ${s2}(0), registers
// ${s4} through ${s5}(object, ${s3}, callback), then releases the reference
// when its count (mask 0x7FFFFF) reaches zero (3 more copies).
#include "rel/twins.h"
struct TwinVvRefCtx {
    s32 pad0;
    s32 unk4;       // 0x04
    s32 unk8;       // 0x08
};
struct TwinVvRefObj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
};
extern "C" TwinVvRefCtx ${s1};
extern "C" TwinVvRefObj* ${s3};
extern "C" void* ${s2}(void* p);
extern "C" void ${s4}();
extern "C" void ${s5}(void* a, void* b, void* cb);
extern "C" void ${s6}(TwinVvRefObj* o);
extern "C" void ${name}(void) {
    ${s1}.unk4 = 0xFFFF;
    ${s1}.unk8 = 0xFFFF;
    TwinVvRefObj* p = (TwinVvRefObj*)${s2}(0);
    TwinVvRefObj** slot = &p;
    ${s5}(*slot, ${s3}, ${s4});
    if (*slot != 0) {
        (*slot)->rc--;
        if (((*slot)->rc & 0x7FFFFF) == 0) ${s6}(*slot);
    }
}
