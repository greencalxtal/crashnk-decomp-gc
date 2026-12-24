// CRI SFX log hook, stream slot allocation and the 0x14/0x90-byte tables
// (.text 0x801AF44C..0x801AF8F8).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
// lbl_80278FE8 is the hook block: live count +0, entry count +4, callback +8,
// callback context +0xC, sequence +0x10, 0x90-byte stream entries from +0x18.
extern "C" {
void* memset(void* p, int v, unsigned long n);
void fn_801E52E8(void);
void fn_801AFAAC(void);
void fn_801AFB8C(void);
void fn_801AFB6C(void);
void fn_801AFAA8(void);
void fn_801AF8F8(void);
void fn_801AF8FC(void);
void* fn_801AFA38(void);
void fn_801AFA14(char* p);
void* fn_801AF87C(void);
void fn_801AF858(char* p);

extern const char lbl_801EB688[];
extern char lbl_80278FE8[];
extern char lbl_80278FE0[];
extern char lbl_80279498[];
}

struct ErrHook {
    int live;                                 // +0
    int count;                                // +4
    void (*cb)(void* ctx, const char* msg);   // +8
    void* ctx;                                // +0xC
    int seq;                                  // +0x10
};

extern "C" {

// Log hook: bump the sequence and forward msg to the callback when set.
void fn_801AF44C(void* a, void* b, const char* msg) {
    ErrHook* h = (ErrHook*)lbl_80278FE8;
    void (*cb)(void*, const char*) = h->cb;
    void* ctx = h->ctx;
    h->seq = h->seq + 1;
    if (cb != 0) {
        cb(ctx, msg);
    }
}

// Release a stream entry: clear it and drop the table counts.
void fn_801AF498(char* p) {
    if (p == 0) {
        return;
    }
    void* a = *(void**)(p + 0x20);
    void* b = *(void**)(p + 0x2C);
    *(int*)p = 0;
    fn_801AFA14((char*)a);
    fn_801AF858((char*)b);
    ErrHook* h = (ErrHook*)lbl_80278FE8;
    h->live = h->live - 1;
}

// Find a free stream entry, set up its buffers and fill the two table slots.
char* fn_801AF4F8(unsigned int size, int extra) {
    ErrHook* h = (ErrHook*)lbl_80278FE8;
    char* e = lbl_80278FE8 + 0x18;
    int i;
    for (i = 0; i < h->count; i++, e += 0x90) {
        if (*(int*)e == 0) {
            break;
        }
    }
    if (i == h->count) {
        return 0;
    }
    if (extra < 0x301F) {
        fn_801AF44C(0, 0, lbl_801EB688 + 0x34);
        return 0;
    }
    memset(e, 0, 0x90);
    *(int*)(e + 0x4) = 0;
    *(int*)(e + 0x8) = 0;
    *(int*)(e + 0xC) = 0;
    *(int*)(e + 0x28) = 0;
    *(int*)(e + 0x34) = 0;
    *(int*)(e + 0x24) = 1;
    unsigned int buf = (size + 0x1F) & ~0x1FU;
    *(unsigned int*)(e + 0x38) = buf;
    *(unsigned int*)(e + 0x3C) = buf + 0x400;
    *(unsigned int*)(e + 0x40) = buf + 0x800;
    *(unsigned int*)(e + 0x44) = buf + 0xC00;
    *(unsigned int*)(e + 0x50) = size;
    *(int*)(e + 0x54) = extra;
    *(int*)(e + 0x60) = -1;
    *(int*)e = 1;

    void* a = fn_801AFA38();
    if (a == 0) {
        fn_801AF44C(0, 0, lbl_801EB688 + 0x60);
        fn_801AF498(e);
        return 0;
    }
    *(void**)(e + 0x20) = a;
    void* b = fn_801AF87C();
    if (b == 0) {
        fn_801AF44C(0, 0, lbl_801EB688 + 0x80);
        fn_801AF498(e);
        return 0;
    }
    *(void**)(e + 0x2C) = b;
    h->live = h->live + 1;
    return e;
}

void fn_801AF76C(void (*cb)(void* ctx, const char* msg), void* ctx) {
    ErrHook* h = (ErrHook*)lbl_80278FE8;
    h->cb = cb;
    h->ctx = ctx;
}

// Tear down the timer block once (count stays >= 0).
void fn_801AF780(void) {
    int* cnt = (int*)lbl_80278FE0;
    if (*cnt > 0) {
        fn_801AFAA8();
        fn_801AF8F8();
        fn_801AFB6C();
        *cnt = *cnt - 1;
    }
}

// First init: clear the 0x4A8-byte block and set its defaults, then count it.
void fn_801AF7CC(void) {
    int* cnt = (int*)lbl_80278FE0;
    if (*cnt >= 1) {
        return;
    }
    memset(lbl_80278FE0 + 8, 0, 0x4A8);
    *(const char**)(lbl_80278FE0 + 0x4B0) = lbl_801EB688;
    *(int*)(lbl_80278FE0 + 0xC) = 8;
    *(int*)(lbl_80278FE0 + 0x1C) = 1;
    fn_801E52E8();
    fn_801AFB8C();
    fn_801AFAAC();
    fn_801AF8FC();
    *(int*)(lbl_80278FE0 + 4) = 0;
    *cnt = *cnt + 1;
}

// Release a table-80279498 entry (clear flag, drop live count).
void fn_801AF858(char* p) {
    if (p == 0) {
        return;
    }
    *(int*)p = 0;
    int* live = (int*)lbl_80279498;
    *live = *live - 1;
}

// Claim the first free 0x14-byte entry of lbl_80279498 (8 entries from +8).
void* fn_801AF87C(void) {
    int* base = (int*)lbl_80279498;
    int count = base[1];
    char* e = lbl_80279498 + 8;
    int i;
    for (i = 0; i < count; i++, e += 0x14) {
        if (*(int*)e == 0) {
            break;
        }
    }
    if (i == count) {
        return 0;
    }
    *(int*)(e + 8) = 0;
    *(int*)(e + 0xC) = 0x1F;
    *(int*)(e + 0x10) = 0x64;
    *(int*)(e + 4) = 1;
    base[0] = base[0] + 1;
    *(int*)e = 1;
    return e;
}

}
