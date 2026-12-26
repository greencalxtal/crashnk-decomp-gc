// REL unit .text 0x13CA10..0x13CA48: clears the word at +0, runs
// fn_1_13CA48 and returns self.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinObj0 {
    void* f0;               // 0x00
};

extern "C" void fn_1_13CA48(void* self);

extern "C" TwinObj0* fn_1_13CA10(TwinObj0* s) {
    s->f0 = 0;
    fn_1_13CA48(s);
    return s;
}
