// REL unit .text 0x1C3DD8..0x1C3E74 (from tu_1c3dd8).
//
// fn_1_1C3DD8(self, value): zero every table[i] == value at self+0x90
//   (count self+0x94), trim trailing zero entries (count = last nonzero
//   index + 1, else 0), then fn_8001B02C(self) (r3 passes through).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct Self {
    char pad0[0x90];
    u32* f90;  // 0x90
    s32 f94;   // 0x94
};

extern "C" {
void fn_8001B02C(void* self, void* ptr);
}

extern "C" void fn_1_1C3DD8(Self* self, u32 value) {
    s32 i;

    for (i = 0; i < self->f94; i++) {
        if (self->f90[i] == value) {
            self->f90[i] = 0;
        }
    }
    for (i = self->f94 - 1; i >= 0; i--) {
        if (self->f90[i] == 0) {
            continue;
        }
        self->f94 = i + 1;
        goto done;
    }
    self->f94 = 0;
done:
    fn_8001B02C(self, (void*)value);
}
