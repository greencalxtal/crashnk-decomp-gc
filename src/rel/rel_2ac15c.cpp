// REL unit .text 0x2AC15C..0x2AC258 (tu_2ac020).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): accumulator update.
// Adds a delta to the fractional accumulator, normalises it into the integer
// accumulator by floor/ceil depending on its sign range, then forwards the
// pair to every element of the array.

typedef unsigned int u32;
typedef signed int s32;

struct Obj_2ac15c {
    char pad0[0x18];
    u32 count;
    u32* array;
    s32 accum;
    float frac;
};

extern float lbl_1_rodata_1C1F8;
extern float lbl_1_rodata_1C188;
extern "C" double floor(double);
extern "C" double ceil(double);
static inline float fabs(float x) { return __fabsf(x); }
extern "C" void fn_1_2AAA98(u32, void*, void*);

extern "C" void fn_1_2AC15C(Obj_2ac15c* self, void* arg, float delta) {
    self->frac += delta;
    if (fabs(self->frac) >= lbl_1_rodata_1C1F8) {
        double r = self->frac <= lbl_1_rodata_1C188 ? ceil(self->frac) : floor(self->frac);
        s32 n = (s32)r;
        self->frac -= (float)r;
        self->accum += n;
    }
    for (u32 i = 0; i < self->count; i++) {
        u32 local[2];
        local[0] = (u32)self->accum;
        local[1] = *(u32*)&self->frac;
        fn_1_2AAA98(self->array[i], local, arg);
    }
}
