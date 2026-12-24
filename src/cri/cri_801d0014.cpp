// cri unit .text 0x801D0014-0x801D0130: picks the current entry at self+0x2908 + 0x8a0 and copies its fields.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801CF738(void* self);
int fn_801B16C0(int a, void* b, int c, int* o1, int* o2);
int fn_801CFBFC(void* self, unsigned code);
}

extern "C" int fn_801D0014(void* self) {
    char* e;
    unsigned base = FI(self, 0x2908);
    if (base == 0) {
        e = 0;
    } else if (FI(FP(self, 0x1aec), 0x14) > 0) {
        e = 0;
    } else {
        e = (char*)base + 0x8a0;
    }
    if (e == 0) return 0;
    if (FI(e, 0) == 0) return 0;

    char* st = (char*)FP(self, 0x1aec);
    fn_801CF738(self);
    char* r29 = e + 0x24;
    int r28 = FI(st, 0);
    int o1, o2;
    int r31 = fn_801B16C0(r28, r29, FI(e, 0x184), &o1, &o2);
    int r3 = fn_801B16C0(r28, r29 + 0xB0, FI(r29, 0x164), &o1, &o2);
    int ret = 0;
    if (r31 != 0 || r3 != 0) {
        ret = fn_801CFBFC(self, 0xFF000D0D);
    }
    if (ret != 0) return ret;

    FI(st, 0x20) = FI(e, 0x1c);
    FI(st, 0x24) = FI(e, 0x20);
    FI(self, 0xdd4) = FI(e, 0x14);
    FI(st, 0xc) = FI(e, 0x18);
    return 0;
}
