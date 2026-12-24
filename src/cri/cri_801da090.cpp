// cri unit .text 0x801DA090-0x801DA69C: per-channel accessors (records of
// 0x44 bytes at self+0x1AA0 + k*0x44, fields at +0x1AA0/+0x1AA4/+0x1AAC),
// the table dispatchers and the stream setup from the input struct.
// `in` is the input record read by fn_801DA1E4/fn_801DA364: words at +4, +8,
// +0xC, +0x10, +0x14, +0x20 select which channels are enabled.

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801D86CC(void* self, int k, int v);
int fn_801CFBFC(void* self, unsigned code);
}

extern "C" {

// Channel record k (0x44 bytes each) inside self.
static char* chan(void* self, int k) {
    return (char*)self + k * 0x44;
}

void fn_801DA090(void* self, int v) {
    FI(self, 0) = 0;
    FI(self, 4) = 0;
    FI(self, 8) = v;
}

// Nonzero when the channel's +0x1AAC pointer is set.
int fn_801DA0A4(void* self, int k) {
    return FI(chan(self, k), 0x1aac) != 0;
}

int fn_801DA0C0(void* self, int k) {
    return FI(chan(self, k), 0x1aa4);
}

void fn_801DA0D0(void* self, int k, int v) {
    FI(chan(self, k), 0x1aa4) = v;
}

int fn_801DA0E0(void* self, int k) {
    return FI(chan(self, k), 0x1aa0);
}

void fn_801DA0F0(void* self, int k, int v) {
    FI(chan(self, k), 0x1aa0) = v;
}

// Calls entry idx of the channel's dispatch table with (c, d, 0); returns 0
// when the channel has no table.
int fn_801DA100(void* self, int k, int idx, int c, int d) {
    void* tbl = FP(chan(self, k), 0x1aac);
    if (!tbl) return 0;
    int (*fp)(void*, int, int, int) = *(int (**)(void*, int, int, int))((char*)tbl + idx * 4);
    return fp(self, c, d, 0);
}

// Walks the 9 slot records at +0x1AA0 and calls entry `idx` of each table
// (with four zeros); returns the first nonzero result, else 0.
int fn_801DA154(void* self, int idx) {
    int off = idx * 4;
    char* slot = (char*)self + 0x1aa0;
    int r = 0;
    for (int i = 0; i < 9; i++, slot += 0x44) {
        void* tbl = FP(slot, 0xc);
        if (!tbl) continue;
        int (*fp)(void*, int, int, int) = *(int (**)(void*, int, int, int))((char*)tbl + off);
        r = fp(self, 0, 0, 0);
        if (r) break;
    }
    return r;
}

// Sets up the channel flags and dispatch tables from the input record `in`.
void fn_801DA1E4(void* self, void* in) {
    FI(self, 0x1190) = 1;
    FI(self, 0x1af4) = 0;
    if (FI(in, 8) != 0) {
        FI(self, 0x1af8) = 1;
        FI(self, 0x1200) = 1;
        FI(self, 0x1204) = 2;
        FI(self, 0x1b38) = 1;
        FI(self, 0x1b3c) = 3;
        FI(self, 0x12e8) = 2;
        if (FI(in, 0x10) != 0) {
            FI(self, 0x12ec) = 4;
            FI(self, 0x1bc0) = 3;
            FI(self, 0x1bc4) = 5;
            FI(self, 0x13d0) = 4;
            FI(self, 0x13d4) = 6;
            FI(self, 0x1c48) = 5;
        } else {
            FI(self, 0x12ec) = 6;
            FI(self, 0x1c48) = 3;
        }
    } else {
        fn_801D86CC(self, 5, 0);
        FI(self, 0xb44) = 0;
    }
    if (FI(in, 0xc) != 0) {
        FI(self, 0x1afc) = 2;
        FI(self, 0x1274) = 1;
        FI(self, 0x1278) = 3;
        FI(self, 0x1b7c) = 2;
        FI(self, 0x1b80) = 4;
        FI(self, 0x135c) = 3;
        if (FI(in, 0x14) != 0) {
            FI(self, 0x1360) = 5;
            FI(self, 0x1c04) = 4;
            FI(self, 0x1c08) = 6;
            FI(self, 0x1444) = 5;
            FI(self, 0x1448) = 7;
            FI(self, 0x1c8c) = 6;
        } else {
            FI(self, 0x1360) = 7;
            FI(self, 0x1c8c) = 4;
        }
    } else {
        fn_801D86CC(self, 6, 0);
        FI(self, 0xb48) = 0;
    }
    if (FI(in, 0x20) != 0) {
        FI(self, 0x1b00) = 7;
        FI(self, 0x14b8) = 1;
        FI(self, 0x14bc) = 8;
        FI(self, 0x1cd0) = 7;
    }
}

// Same setup as fn_801DA1E4 but for the other channel group; returns 0 on
// success, -1 when the input has no channels at all.
int fn_801DA364(void* self, void* in) {
    if (FI(in, 4) != 0) {
        FI(self, 0x1ab4) = 0;
        FI(self, 0x118c) = 0;
        fn_801DA1E4(self, in);
        return 0;
    }
    if (FI(in, 8) != 0) {
        FI(self, 0x1ab4) = 1;
        FI(self, 0x1200) = 0;
        FI(self, 0x1204) = 2;
        FI(self, 0x1b38) = 1;
        FI(self, 0x1b3c) = 3;
        FI(self, 0x12e8) = 2;
        if (FI(in, 0x10) != 0) {
            FI(self, 0x12ec) = 4;
            FI(self, 0x1bc0) = 3;
            FI(self, 0x1bc4) = 5;
            FI(self, 0x13d0) = 4;
            FI(self, 0x13d4) = 6;
            FI(self, 0x1c48) = 5;
        } else {
            FI(self, 0x12ec) = 6;
            FI(self, 0x1c48) = 3;
        }
        fn_801D86CC(self, 6, 0);
        FI(self, 0xb48) = 0;
        return 0;
    }
    if (FI(in, 0xc) != 0) {
        FI(self, 0x1ab4) = 2;
        FI(self, 0x1274) = 0;
        FI(self, 0x1278) = 3;
        FI(self, 0x1b7c) = 2;
        FI(self, 0x1b80) = 4;
        FI(self, 0x135c) = 3;
        if (FI(in, 0x14) != 0) {
            FI(self, 0x1360) = 5;
            FI(self, 0x1c04) = 4;
            FI(self, 0x1c08) = 6;
            FI(self, 0x1444) = 5;
            FI(self, 0x1448) = 7;
            FI(self, 0x1c8c) = 6;
        } else {
            FI(self, 0x1360) = 7;
            FI(self, 0x1c8c) = 4;
        }
        fn_801D86CC(self, 5, 0);
        FI(self, 0xb44) = 0;
        return 0;
    }
    if (FI(in, 0x20) != 0) {
        FI(self, 0x1ab4) = 7;
        FI(self, 0x14b8) = 0;
        FI(self, 0x14bc) = 8;
        FI(self, 0x1cd0) = 7;
        fn_801D86CC(self, 6, 0);
        fn_801D86CC(self, 5, 0);
        FI(self, 0xb48) = 0;
        FI(self, 0xb44) = 0;
        return 0;
    }
    return -1;
}

// Three 0xCC-byte channel records from the 3-word groups at *pin; then the
// setup from *pin. Returns fn_801CFBFC's result when that setup succeeds.
int fn_801DA52C(void* self, void* rec, void* pin) {
    void* in = FP(pin, 0);
    char* r = (char*)rec;
    char* src = (char*)in;
    for (int i = 0; i < 3; i++, r += 0xcc, src += 0xc) {
        FI(r, 0) = 0;
        FI(r, 4) = 0;
        FI(r, 8) = 0;
        FI(r, 0xc) = FI(src, 0);
        FI(r, 0x10) = 8;
        FI(r, 0x14) = 8;
        FI(r, 0x18) = 8;
        FI(r, 0x1c) = 8;
        FI(r, 0x20) = -1;
        FI(r, 0x44) = 0;
        FI(r, 0x48) = 0;
        FI(r, 0x4c) = 0;
        FI(r, 0x50) = FI(src, 4);
        FI(r, 0x54) = 8;
        FI(r, 0x58) = 8;
        FI(r, 0x5c) = 8;
        FI(r, 0x60) = 8;
        FI(r, 0x64) = -1;
        FI(r, 0x88) = 0;
        FI(r, 0x8c) = 0;
        FI(r, 0x90) = 0;
        FI(r, 0x94) = FI(src, 8);
        FI(r, 0x98) = 8;
        FI(r, 0x9c) = 8;
        FI(r, 0xa0) = 8;
        FI(r, 0xa4) = 8;
        FI(r, 0xa8) = -1;
    }
    if (fn_801DA364(self, in) != 0) return fn_801CFBFC(self, 0xff000302u);
    return 0;
}

// Calls the 15 callbacks in the table at self (stride 4) with four zeros;
// returns the first nonzero result, else 0.
int fn_801DA620(void* self) {
    int r = 0;
    for (int i = 0; i < 0xf; i++) {
        void* o = FP(self, i * 4);
        if (!o) break;
        int (*fp)(void*, int, int, int) = *(int (**)(void*, int, int, int))((char*)o + 4);
        r = fp(0, 0, 0, 0);
        if (r) break;
    }
    return r;
}

}
