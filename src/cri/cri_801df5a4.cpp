// cri unit .text 0x801DF5A4-0x801DF5F8: optional forward to fn_801A1650 and
// a state test on fn_801A2054. fn_801DF5A4 passes its thr/ctx words through
// unchanged: retail reads r4/r5 as the caller left them, so they are args here.

extern "C" {
int fn_801A2054(void* stm);
void fn_801A1650(void* s, int thr, int ctx);
}

extern "C" void fn_801DF5A4(void* s, int thr, int ctx) {
    if (s != 0) {
        fn_801A1650(s, thr, ctx);
    }
}

extern "C" int fn_801DF5CC(void* stm) {
    return fn_801A2054(stm) == 4;
}
