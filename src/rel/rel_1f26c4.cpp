// REL unit .text 0x1F26C4..0x1F270C: calls fn_800A66FC on the subobject at
// +0x4c, then fn_8011CE18 with (self, name). Near variant of fn_1_66108
// (two_calls_void), which runs both calls on self.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_800A66FC(void*);
extern "C" void fn_8011CE18(void*, void*);

extern "C" void fn_1_1F26C4(void* self, void* name) {
    fn_800A66FC((char*)self + 0x4c);
    fn_8011CE18(self, name);
}
