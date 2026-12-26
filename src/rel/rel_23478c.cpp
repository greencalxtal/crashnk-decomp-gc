// REL unit .text 0x23478C..0x2347AC: four tail-call thunks that
// subtract 8 from the pointer (the +8 subobject base) and forward
// to fn_1_28239C, fn_1_23471C, fn_1_234744 and fn_1_232664.

typedef signed long s32;

extern "C" {
void* fn_1_28239C(void* p, void* a1, void* a2, s32 mode);
void* fn_1_23471C(void* p, s32 arg1);
void* fn_1_234744(void* p);
void* fn_1_232664(void* p, s32 flag);
}

extern "C" void* fn_1_23478C(char* p, void* arg1, void* arg2, s32 mode) {
    return fn_1_28239C(p - 8, arg1, arg2, mode);
}

extern "C" void* fn_1_234794(char* p, s32 arg1) {
    return fn_1_23471C(p - 8, arg1);
}

extern "C" void* fn_1_23479C(char* p) {
    return fn_1_234744(p - 8);
}

extern "C" void* fn_1_2347A4(char* p, s32 flag) {
    return fn_1_232664(p - 8, flag);
}
