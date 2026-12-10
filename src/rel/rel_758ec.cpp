// REL unit .text 0x758EC..0x75954 (from tu_0758ec).
//
// Calls fn_1_6DD8 with a global object, the result of fn_1_75A5C on the
// argument, the argument itself and zeros in the remaining slots.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" {
extern void* lbl_1_bss_E78;
void* fn_1_75A5C(void* object);
void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);

void fn_1_758EC(void* arg0) {
    void* global = lbl_1_bss_E78;
    void* result = fn_1_75A5C(arg0);
    fn_1_6DD8(global, result, arg0, 0, 0, 0, 0, 0, 0);
}
}
