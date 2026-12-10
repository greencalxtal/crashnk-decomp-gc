//@ reference: fn_1_302FC
// resets a handle object: stores ${s1} at +0xC and ${s1} + 8 at +4, calls
// ${s2} on +4 with flags 0, then frees through ${s3} when the count (a short)
// is positive; returns the object (4 more copies).
#include "rel/twins.h"
struct TwinResetHandle {
    char pad0[4];
    void* f4;
    char pad8[4];
    void* fC;
};
extern "C" char ${s1};
extern "C" void ${s2}(void* object, s32 flags);
extern "C" void ${s3}(void* object);
extern "C" void* ${name}(TwinResetHandle* self, s32 arg1) {
    if (self != 0) {
        self->fC = &${s1};
        self->f4 = (char*)&${s1} + 8;
        ${s2}(&self->f4, 0);
        if ((short)arg1 > 0) {
            ${s3}(self);
        }
    }
    return self;
}
