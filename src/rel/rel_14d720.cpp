// REL unit .text 0x14D720..0x14D760: calls a helper on +0 and +8, stores the
// result at +8->+0x10 and returns 0x26. 3 identical copies elsewhere.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

struct Target {
    char pad0[0x10];
    void* f10;
};

struct Obj {
    void* f0;
    char pad4[4];
    Target* f8;
};

extern "C" void* fn_1_14D760(void* a, void* b);

extern "C" s32 fn_1_14D720(Obj* self) {
    void* r = fn_1_14D760(self->f0, self->f8);
    self->f8->f10 = r;
    return 0x26;
}
