// REL unit .text 0x17927C..0x1792EC (carved from auto/tu_178af4).
//
// fn_1_17927C initialises a 0x18-byte record: the owner at +0 and five zero
// words. fn_1_17929C destroys it: when non-null it calls fn_1_1792EC and, for
// a positive signed 16-bit count, fn_80006E00, and returns the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1792EC(void*);
void fn_80006E00(void*);

void* fn_1_17927C(void* self, void* owner) {
    *(void**)((char*)self + 0x00) = owner;
    *(int*)((char*)self + 0x04) = 0;
    *(int*)((char*)self + 0x08) = 0;
    *(int*)((char*)self + 0x0C) = 0;
    *(int*)((char*)self + 0x10) = 0;
    *(int*)((char*)self + 0x14) = 0;
    return self;
}

void* fn_1_17929C(void* self, int count) {
    if (self != 0) {
        fn_1_1792EC(self);
        if ((short)count > 0)
            fn_80006E00(self);
    }
    return self;
}
} // extern "C"
