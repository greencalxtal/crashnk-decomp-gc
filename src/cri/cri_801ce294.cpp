// cri unit .text 0x801CE294-0x801CE450
// Stream-slot helpers on the CRI object at self+0xCC0 (ring of 32 words at +0x128)
// and the small flag queries on the slot table (fn_801D862C / fn_801D86CC).

#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" {
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801CFBFC(void* self, unsigned code);
int fn_801CFB04(void* self);
int fn_801D862C(void* self, int k);
void fn_801D86CC(void* self, int k, int v);
}

// Adds delta to the running total at +0x120 and logs it in the 32-entry ring at +0x128.
// The ring index (count & 31) equals the retail (count<<27 rotl 5) arithmetic for all counts.
extern "C" void fn_801CE294(void* self, int delta) {
    char* e = (char*)self + 0xCC0;
    int lk;
    int n;
    fn_801CFAE4(&lk);
    FI(e, 0x120) += delta;
    n = FI(e, 0x124) + 1;
    FI(e, 0x128 + (n & 31) * 4) = FI(e, 0x120);
    FI(e, 0x124) = n;
    fn_801CFAC4(&lk);
}

extern "C" int fn_801CE314(void* self) {
    int r = fn_801D862C(self, 0x31);
    if (r == 0) r = fn_801D862C(self, 0x39);
    return r != 0;
}

extern "C" int fn_801CE36C(void* self) {
    int r = fn_801D862C(self, 0x31);
    if (r == 0) r = fn_801D862C(self, 0x38);
    return r != 0;
}

extern "C" int fn_801CE3C4(void* self) {
    return fn_801D862C(self, 0x31) != 0;
}

extern "C" int fn_801CE3F4(void* self) {
    if (fn_801CFB04(self) != 0) {
        return fn_801CFBFC(0, 0xFF000161);
    }
    fn_801D86CC(self, 0x31, 1);
    return 0;
}
