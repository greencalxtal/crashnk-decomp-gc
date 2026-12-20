// REL unit .text 0x293394..0x2933EC (runtime 0x293490..0x2934E8), inside
// auto/tu_293394: walks a pointer array held by the object and passes each
// element to fn_1_28F20C, in array order.
//
// Retail argument trace: r3=self on entry. The element count is loaded from
// +0x28C and scaled by 4 (slwi 2) before the array base from +0x290 is
// loaded; the end pointer is base + count*4. The loop tests at the bottom
// (b to the compare, then cmplw/bne back), each element is loaded into r3
// and handed to fn_1_28F20C alone (self is not forwarded), then the cursor
// advances by 4. Frame: 0x10 bytes, LR and r30/r31 saved.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    unsigned char pad0[0x28C];  // 0x00..0x28B
    int count;                  // 0x28C
    void** items;               // 0x290
};

extern "C" void fn_1_28F20C(void* item);

extern "C" void fn_1_293394(Obj* self) {
    int count = self->count;
    void** items = self->items;
    void** end = items + count;
    for (void** cursor = items; cursor != end; cursor++) {
        fn_1_28F20C(*cursor);
    }
}
