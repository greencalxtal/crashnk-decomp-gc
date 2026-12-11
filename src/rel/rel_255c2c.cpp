// REL unit .text 0x255C2C..0x255C78: registers the three words of a name
// through fn_1_255EA8 (which returns the object) and returns the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_255EA8(void* self, void* name);

extern "C" void* fn_1_255C2C(void* self, char* name) {
    fn_1_255EA8(fn_1_255EA8(fn_1_255EA8(self, name), name + 4), name + 8);
    return self;
}
