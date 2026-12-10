//@ reference: fn_1_66928
// calls ${s2} on the second argument, then forwards the global
// lbl_1_bss_E78, the result, the first argument and six zeros to
// fn_1_6DD8
#include "rel/twins.h"
extern "C" void* lbl_1_bss_E78;
extern "C" void* ${s2}(void* object);
extern "C" void fn_1_6DD8(void*, void*, void*, s32, s32, s32, s32, s32, s32);
extern "C" void ${name}(void* arg0, void* arg1) {
    void* global = lbl_1_bss_E78;
    void* result = ${s2}(arg1);
    fn_1_6DD8(global, result, arg0, 0, 0, 0, 0, 0, 0);
}
