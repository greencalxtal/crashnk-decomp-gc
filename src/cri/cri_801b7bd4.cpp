// CRI slot-state helpers (.text 0x801B7BD4..0x801B7D38): the pool readers and
// writers on the CRI context `self` (fields at fixed byte offsets, same
// convention as cri_801b5c74.cpp) and the per-kind callback install through
// the lbl_8027E264 slot table. Flags: cflags_engine in configure.py.
//
// Layout recovered from the asm: self+0x188 state word (2 = ready),
// self+0x190 + kind*4 callback table, self+0x1308 + index*12 three-word
// entries, self+0x1338/0x133C/0x1340 three words. lbl_8027E264 is the slot
// table: +0x54 count, +0x58 pool pointer (0x2000-byte slots), and words
// 0..0x50 hold the global per-kind callbacks.

extern "C" {
int fn_801B57D4(int kind, int code);
void fn_801B7D38(void);
extern void* lbl_8027E258;
extern char lbl_8027E264[];
}

// Retail fn_801B7BD4: copy self+0x1338 to *outA and self+0x1340 to *outB,
// each only when its out pointer is non-null.
extern "C" void fn_801B7BD4(void* self, int* outA, int* outB) {
    char* s = (char*)self;
    if (outA != 0) {
        *outA = *(int*)(s + 0x1338);
    }
    if (outB == 0) {
        return;
    }
    *outB = *(int*)(s + 0x1340);
}

// Retail fn_801B7BF8: set self+0x1338 = a, self+0x133C = b, self+0x1340 = 0.
extern "C" void fn_801B7BF8(void* self, int a, int b) {
    char* s = (char*)self;
    *(int*)(s + 0x1338) = a;
    *(int*)(s + 0x133C) = b;
    *(int*)(s + 0x1340) = 0;
}

// Retail fn_801B7C0C: store three words at self + 0x1308 + index*12.
extern "C" void fn_801B7C0C(void* self, int index, int v0, int v1, int v2) {
    int* e = (int*)((char*)self + index * 12 + 0x1308);
    e[0] = v0;
    e[1] = v1;
    e[2] = v2;
}

// Retail fn_801B7C28: publish `self` at lbl_8027E258. NULL gives -1; otherwise
// the result is -1 unless the state word at self+0x188 is 2, then 0 (the asm
// computes it as srawi((x|-x), 31) with x = state-2, which is the same).
extern "C" int fn_801B7C28(void* self) {
    lbl_8027E258 = self;
    if (self == 0) {
        return -1;
    }
    int st = *(int*)((char*)self + 0x188);
    return ((st - 2) | (2 - st)) >> 31;
}

// Retail fn_801B7C58(self, kind, fn): kind 8 with a NULL fn installs
// fn_801B7D38. With a NULL self, fn goes into every ready slot of the pool
// and into the global table at lbl_8027E264 + kind*4. Otherwise it is stored
// into self's table when the slot is ready; if not, fn_801B57D4 reports the
// error and its result is returned.
extern "C" int fn_801B7C58(void* self, int kind, int fn) {
    if (kind == 8 && fn == 0) {
        fn = (int)fn_801B7D38;
    }
    int off = kind * 4;
    if (self == 0) {
        int count = *(int*)(lbl_8027E264 + 0x54);
        char* e = *(char**)(lbl_8027E264 + 0x58);
        for (int i = 0; i < count; i++) {
            if (*(int*)(e + 0x188) == 2) {
                *(int*)(e + 0x190 + off) = fn;
            }
            e += 0x2000;
        }
        *(int*)(lbl_8027E264 + off) = fn;
        return 0;
    }
    lbl_8027E258 = self;
    int ok = *(int*)((char*)self + 0x188) == 2 ? 0 : -1;
    if (ok == 0) {
        *(int*)((char*)self + 0x190 + off) = fn;
        return 0;
    }
    return fn_801B57D4(0, (int)0xFF030202);
}
