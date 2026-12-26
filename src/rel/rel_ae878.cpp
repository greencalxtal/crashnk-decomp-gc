// REL unit .text 0xAE878..0xAE888: stores the allocator at +0 and clears the
// count at +4 (the list initializer without the items store).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinList {
    void* allocator;    // 0x00
    int count;          // 0x04
};

extern "C" void* fn_1_AE878(TwinList* self, void* allocator) {
    self->allocator = allocator;
    self->count = 0;
    return self;
}
