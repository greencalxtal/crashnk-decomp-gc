// REL unit .text 0x213D9C..0x213E08 (tu_213c98).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one guarded state update.
// When the +0x18 flag bit 3 is clear and fn_1_21491C accepts the +0x48
// object, run the two callbacks and set the flag.

typedef unsigned int u32;
typedef signed int s32;

struct Obj_213d9c {
    char pad0[0x18];
    u32 flags;
    char pad1[0x2C];
    void* field48;
};

extern "C" unsigned char fn_1_21491C(void*, void*);
extern "C" void fn_1_213FE0(void*, s32);
extern "C" void fn_1_214004(void*);

extern "C" void fn_1_213D9C(Obj_213d9c* self) {
    if ((self->flags & 8) == 0 && fn_1_21491C(self->field48, self) != 0) {
        fn_1_213FE0(self, 1);
        fn_1_214004(self);
        self->flags = (self->flags & ~8u) | 8;
    }
}
