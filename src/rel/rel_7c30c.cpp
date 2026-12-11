// REL unit .text 0x7C30C..0x7C344 (inside auto/tu_07b330): calls
// fn_1_76258(self->0x28) when bit 1 of arg->0x38 is set, else returns 0.

extern "C" {
int fn_1_76258(void*);

int fn_1_7C30C(char* self, char* arg) {
    if (*(unsigned*)(arg + 0x38) & 2)
        return fn_1_76258(*(void**)(self + 0x28));
    return 0;
}
}
