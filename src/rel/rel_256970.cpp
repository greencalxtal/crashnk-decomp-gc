// REL unit .text 0x256970..0x2569A4: passes the 16-bit argument to a helper
// and returns self.
//
// Names are local placeholders: only call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned short u16;

extern "C" void fn_1_256CC0(void* self, int v);

extern "C" void* fn_1_256970(void* self, u16 v) {
    fn_1_256CC0(self, v);
    return self;
}
