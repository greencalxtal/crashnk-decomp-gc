// cri unit .text 0x801D933C-0x801D98D4: the state-type gate (record +0x48 in
// {4, -4, 6, -6}) and the probe functions that report a value pair (*o1, *o2)
// from the record's slot 0xF probe (fn_801D959C when none is installed).

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

typedef int (*ProbeFn)(void* self, int* a, int* b);

extern char lbl_80280C3C[];

extern "C" {
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
int fn_801DE390(int a, int b, int c);
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801D862C(void* self, int k);
int fn_801D959C(void* self, int* a, int* b);
}

// Probe for the record's slot 0xF; the default probe is fn_801D959C.
static ProbeFn probe_for(void* self) {
    void* f = FP(self, fn_801D862C(self, 0xF) * 4 + 0xCC0);
    return f ? (ProbeFn)f : fn_801D959C;
}

static int in_set(void* self) {
    int t = FI(self, 0x48);
    return t == 4 || t == -4 || t == 6 || t == -6;
}

extern "C" {
int fn_801D933C(void* self, int* o1, int* o2) {
    if (in_set(self)) return 1;
    *o1 = -1;
    *o2 = 1;
    return 0;
}

int fn_801D9380(void* self, int* o1, int* o2) {
    if (!in_set(self)) {
        *o1 = -1;
        *o2 = 1;
        return 0;
    }
    void* f = FP(self, 0xF50);
    if (f == 0) {
        *o1 = -2;
        *o2 = 1;
        return 0;
    }
    int v1, v2;
    int ret = ((ProbeFn)f)(self, &v1, &v2);
    if (FI(self, 0x48) == 4 && FI(self, 0x50) == 0 && FI(self, 0x964) == 0) {
        if (FI(self, 0xF54) != -5) {
            FI(self, 0xF58) += v1 - FI(self, 0xF54);
        }
    }
    FI(self, 0xF54) = v1;
    FI(self, 0xF5C) = v2;
    *o1 = FI(self, 0xF58);
    *o2 = FI(self, 0xF5C);
    return ret;
}

int fn_801D94D4(void* self, int* o1, int* o2) {
    if (!in_set(self)) {
        *o1 = -1;
        *o2 = 1;
    }
    return 0;
}

int fn_801D952C(void* self, int* o1, int* o2) {
    if (!in_set(self)) {
        *o1 = -1;
        *o2 = 1;
        return 0;
    }
    *o1 = FI(self, 0xF24);
    *o2 = FI(lbl_80280C3C, 0x1B8);
    return 0;
}

int fn_801D959C(void* self, int* o1, int* o2) {
    if (!in_set(self)) {
        *o1 = -1;
        *o2 = 1;
        return 0;
    }
    *o1 = -2;
    *o2 = 1;
    return 0;
}

int fn_801D9604(void* self, int* o1, int* o2) {
    if (FI(self, 0xF08) == -5) {
        int lk;
        fn_801CFAE4(&lk);
        int r = probe_for(self)(self, o1, o2);
        fn_801CFAC4(&lk);
        return r;
    }
    *o1 = FI(self, 0xF08);
    *o2 = FI(self, 0xF0C);
    return 0;
}

int fn_801D96B8(void* self, int* o1, int* o2) {
    int lk;
    int r30 = 0;
    if (FI(self, 0xF08) == -5) {
        fn_801CFAE4(&lk);
        r30 = probe_for(self)(self, o1, o2);
        fn_801CFAC4(&lk);
    } else {
        *o1 = FI(self, 0xF08);
        *o2 = FI(self, 0xF0C);
    }
    if (*o2 == 1) return r30;
    if (*o2 == FI(self, 0xDD0)) {
        *o1 += FI(self, 0xDCC);
    } else if (FI(self, 0xDA4) != 0) {
        *o1 += fn_801DE390(FI(self, 0xDC4), *o2, FI(self, 0xDC8));
    }
    return r30;
}

int fn_801D97B8(void* self, int* o1, int* o2) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xFF000121);
    int lk;
    int r29 = 0;
    if (FI(self, 0xF08) == -5) {
        fn_801CFAE4(&lk);
        r29 = probe_for(self)(self, o1, o2);
        fn_801CFAC4(&lk);
    } else {
        *o1 = FI(self, 0xF08);
        *o2 = FI(self, 0xF0C);
    }
    if (*o2 == 1) return r29;
    if (*o2 == FI(self, 0xDD0)) {
        *o1 += FI(self, 0xDCC);
    } else if (FI(self, 0xDA4) != 0) {
        *o1 += fn_801DE390(FI(self, 0xDC4), *o2, FI(self, 0xDC8));
    }
    return r29;
}
}
