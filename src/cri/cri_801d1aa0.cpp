// cri unit .text 0x801D1AA0-0x801D1B58: releases the frame obtained from fn_801D1B58.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801CFBFC(void* self, unsigned code);
void fn_801D5C08(int h);
}

extern "C" int fn_801D1AA0(void* self, char* frame) {
    int lk, ret;
    fn_801CFAE4(&lk);
    char* dec = (char*)FP(self, 0x1b30);
    char* e = (char*)FP((char*)self + FI(self, 0x1b3c) * 0x74, 0x1160);
    if (FI(e, 0) != 1) {
        ret = fn_801CFBFC(self, 0xFF000F0E);
    } else if (e + 4 != frame) {
        ret = fn_801CFBFC(self, 0xFF000F0F);
    } else {
        FI(e, 0) = 0;
        fn_801D5C08(FI(dec, 0x70));
        ret = 0;
    }
    fn_801CFAC4(&lk);
    return ret;
}
