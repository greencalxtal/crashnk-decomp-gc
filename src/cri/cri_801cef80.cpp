// cri unit .text 0x801CEF80-0x801CF0D0
// fn_801CEF80 parses a record under the CRI lock (fn_801CED70) and flags bad results.
// fn_801CF074 / fn_801CF0A8 read the slot's table entries.

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
void fn_801CED70(void* self, int n, void* o);
extern char lbl_801EBE18[];
}

extern "C" void fn_801CEF80(void* self, int n, void* o) {
    unsigned char* ob = (unsigned char*)o;
    int lk;
    fn_801CFAE4(&lk);
    fn_801CED70(self, n, o);
    if (FI(o, 0x8) != 0 || FI(o, 0xC) != 0 || FI(o, 0x10) == -1) ob[0] = 1;
    if (FP(o, 0x8) == (void*)lbl_801EBE18) {
        int w = (FI(o, 0x14) + 15) / 16;
        int h = (FI(o, 0x18) + 15) / 16;
        if (w * h > 0x654) FI(o, 0x8) = 0;
    }
    if (FI(o, 0x8) != 0 || FI(o, 0xC) != 0) ob[1] = 1;
    fn_801CFAC4(&lk);
}

extern "C" int fn_801CF074(void* self) {
    if (FI(self, 0x78) == 0) return -1;
    if (FI(self, 0xE8) == 0) return -1;
    return FI(self, 0xEC);
}

extern "C" void* fn_801CF0A8(void* self) {
    if (FI(self, 0x78) == 0) return 0;
    return (char*)FP(self, 0x80) + FI(self, 0x7C) * 100;
}
