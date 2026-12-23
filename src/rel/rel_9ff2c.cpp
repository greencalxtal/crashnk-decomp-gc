// REL unit .text 0x9FF2C-0x9FF98: fn_1_9FF2C, allocates a 0x70-byte object
// through the owner's virtual slot 7 and initialises it with fn_1_9FFE0.
//
// EQUIVALENT (docs/EQUIVALENT.md): same virtual call, same arguments; the
// zero-allocation early return is kept.

typedef signed int s32;
typedef float f32;

typedef void* (*AllocFn)(void* self, s32 size);

extern "C" void* fn_1_9FFE0(void* obj, void* owner, f32* vec, void* b);

extern "C" void* fn_1_9FF2C(void* self, f32* vec, void* b) {
    void* r0 = ((AllocFn)(*(void***)self)[7])(self, 0x70);   // slot 0x1C
    if (r0 != 0) {
        r0 = fn_1_9FFE0(r0, self, vec, b);
    }
    return r0;
}
