// REL unit .text 0x7C30C..0x7C344 (inside auto/tu_07b330): calls
// fn_1_76258(self->0x28) when bit 1 of arg->0x38 is set, else returns 0.

extern "C" {
typedef signed long s32;

int fn_1_76258(void*, void*, s32);

int fn_1_7C30C(char* self, char* arg, s32 flag) {
    if (*(unsigned*)(arg + 0x38) & 2)
        return fn_1_76258(*(void**)(self + 0x28), arg, flag);
    return 0;
}
}
