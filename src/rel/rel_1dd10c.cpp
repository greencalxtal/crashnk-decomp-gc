// REL unit .text 0x1DD10C..0x1DD144 (VV rendering: ripple storage list reset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
void fn_8011CE18(void* self, s32 arg);    // r4 is passed through

struct RippleLists {
    char pad00[0x44];
    void* a[2];    // 0x44
    void* b[2];    // 0x4C
};

void fn_1_1DD10C(RippleLists* self, s32 arg) {
    self->a[0] = self->a;
    self->a[1] = self->a;
    self->b[0] = self->b;
    self->b[1] = self->b;
    fn_8011CE18(self, arg);
}
}
