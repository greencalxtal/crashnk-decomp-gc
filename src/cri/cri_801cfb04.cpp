// cri unit .text 0x801CFB04-0x801CFCD8
// Global state block lbl_80280C3C holds the error callback (+0x19C/+0x1A0) and the
// last error code (+0x1A4). fn_801CFB30 installs the callback or stores it on the object,
// fn_801CFBFC reports an error code to it and marks the object (negates +0x48).

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
extern void* lbl_80280C34;
extern char lbl_80280C3C[];
}

extern "C" int fn_801CFB04(void* self) {
    lbl_80280C34 = self;
    if (self == 0) return -1;
    return FI(self, 0x48) == 0 ? -1 : 0;
}

extern "C" int fn_801CFB30(void* self, void* cb, void* ctx) {
    char* g = lbl_80280C3C;
    if (self == 0) {
        FP(g, 0x19C) = cb;
        FP(g, 0x1A0) = ctx;
        return 0;
    }
    lbl_80280C34 = self;
    if (FI(self, 0x48) != 0) {
        FP(self, 0x98C) = cb;
        FP(self, 0x990) = ctx;
        return 0;
    }
    if (FI(g, 0x1A4) == 0) FI(g, 0x1A4) = 0xFF000101;
    if (FP(g, 0x19C) != 0) {
        ((void (*)(void*, int))FP(g, 0x19C))(FP(g, 0x1A0), 0xFF000101);
    }
    return 0xFF000101;
}

extern "C" int fn_801CFBFC(void* self, unsigned code) {
    char* g = lbl_80280C3C;
    if (code == 0) return 0;
    if (self == 0) {
        if (FI(g, 0x1A4) == 0) FI(g, 0x1A4) = (int)code;
        if (FP(g, 0x19C) != 0) {
            ((void (*)(void*, int))FP(g, 0x19C))(FP(g, 0x1A0), (int)code);
        }
        return (int)code;
    }
    if (FI(self, 0x994) == 0) FI(self, 0x994) = (int)code;
    if (FP(self, 0x98C) != 0) {
        ((void (*)(void*, int))FP(self, 0x98C))(FP(self, 0x990), (int)code);
    }
    if (FI(self, 0x48) > 0) FI(self, 0x48) = -FI(self, 0x48);
    return (int)code;
}
