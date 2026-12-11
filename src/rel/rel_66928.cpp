// REL unit .text 0x66928..0x66994: calls a helper on the second argument,
// then forwards a global, the result, the first argument and six zeros to a
// nine-argument function. 2 more copies with other helper symbols
// (src/rel/twins/global_helper_9args.tpl).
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
void* fn_1_66C74(void* object);
void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);

void fn_1_66928(void* arg0, void* arg1) {
    void* global = lbl_1_bss_E78;
    void* result = fn_1_66C74(arg1);
    fn_1_6DD8(global, result, arg0, 0, 0, 0, 0, 0, 0);
}
}
