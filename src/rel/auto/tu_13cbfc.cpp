// REL unit .text 0x13CBFC..0x13D7E8 (carved from auto/tu_13cbfc).
//
// Boot and archive plumbing of the VV core. fn_1_13CBFC builds the stack
// table of callbacks and drives the open step; fn_1_13CE48..fn_1_13D308 are
// the slot helpers over lbl_1_data_1B070 and the state handle in the bss
// block lbl_1_bss_48BE8 (fields at +0x00..+0x1C); fn_1_13D37C is a zlib
// inflate wrapper; fn_1_13D624 walks a string list through the object.
//
// Virtual calls: objects reached through a +4 pointer use VT4; objects whose
// vtable sits at +0 (the bss allocator and its neighbours) use VT0. Offsets
// and call targets are traced from the retail disassembly. Names are local
// placeholders.

#define VT4(o, off) ((*(void***)((char*)(o) + 4))[(off) / 4])
#define VT0(o, off) ((*(void***)(o))[(off) / 4])

struct CbBss {
    void* b00;     // 0x00 (lbl_1_bss_48BE8)
    void* b04;     // 0x04 object, vtable at +4
    void* b08;     // 0x08 current state handle (lbl_1_bss_48BF0)
    void* b0c;     // 0x0C object, vtable at +4
    void* b10;     // 0x10 object returned by the setup call
    int b14;       // 0x14 mode flag
    void* b18;     // 0x18 parent pointer (lbl_1_bss_48C00)
    void* b1c;     // 0x1C allocator object, vtable at +0 (lbl_1_bss_48C04)
};

// zlib z_stream layout, 0x38 bytes
struct CbZStream {
    void* next_in;
    unsigned int avail_in;
    unsigned int total_in;
    void* next_out;
    unsigned int avail_out;
    unsigned int total_out;
    const char* msg;
    void* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    int data_type;
    unsigned int adler;
    unsigned int reserved;
};

extern "C" {
extern CbBss lbl_1_bss_48BE8;
extern void* lbl_1_bss_48BEC;
extern void* lbl_1_bss_48BF0;
extern void* lbl_1_bss_48C00;
extern void* lbl_1_bss_48C04;
extern char lbl_1_data_1B074[];
extern char lbl_1_data_1B114[];
extern char lbl_1_data_1B128[];
extern char lbl_1_data_1B130[];
extern char lbl_1_data_1B140[];
extern void* lbl_1_data_1B070[];
extern void* lbl_1_rodata_16340[];
extern unsigned int lbl_1_rodata_16364;

void* fn_1_138148(void* parent, unsigned int n);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_13A3B0(char* dst, const char* src, int max, int n);
void fn_1_13BC68(void* self, int code);
int fn_1_13E1B0(void* self, void* h);
void fn_1_13FF3C(void);
void* fn_1_13FDB8(void* a, void* b, void* c, void* d);
void* fn_1_1400F8(void* a, int b, int c, unsigned char d);
int fn_1_141174(void* buf, unsigned char* flag);
int fn_1_1412D4(unsigned int n);
int fn_1_141454(unsigned int n);
void fn_1_14151C(void* p);
int fn_1_13C8AC(void** self, int a, int b);
int fn_1_143804(void* strm, const char* version, int size);
int fn_1_1439E0(void* strm, int flush);
int fn_1_143784(void* strm);
void fn_1_13D090(void* x);
void fn_1_13D0CC(void* x);
void fn_80006E00(void* p);
char* strcpy(char*, const char*);
char* strstr(const char*, const char*);
void* memcpy(void*, const void*, unsigned long);
}

extern "C" {
int fn_1_13CE48(void* a, int b);
int fn_1_13CEFC(int* idx);
int fn_1_13CF98(int idx, int a, int b);
int fn_1_13CFD8(int idx, void* a, int m);
int fn_1_13D108(void* arg);
int fn_1_13D1F8(void);
int fn_1_13D25C(int a, int b);
int fn_1_13D2A4(int a, int b);
int fn_1_13D308(int a);
int fn_1_13D37C(void* a, unsigned int b, void* c, unsigned int* outlen);
int fn_1_13D46C(void* a, unsigned int b, void* c, unsigned int* outlen);
void fn_1_13D4B8(void* p, int n);
void* fn_1_13D5B0(void* opaque, unsigned int items, unsigned int size);
void fn_1_13D5EC(void* opaque, void* p);
int fn_1_13D624(void* self, char* dst, int size);
int fn_1_13CBFC(void* self, void* a, void* b, const char* c, void* d, int e, void* f);
}

// Open step: builds the 21-word callback table on the stack, then runs the
// file open through fn_1_13FDB8 and the fallback fn_1400F8.
extern "C" int fn_1_13CBFC(void* self, void* a, void* b, const char* c, void* d, int e, void* f) {
    lbl_1_bss_48BE8.b00 = b;
    lbl_1_bss_48BEC = d;
    lbl_1_bss_48BE8.b0c = f;
    lbl_1_bss_48C00 = *(void**)self;
    lbl_1_bss_48C04 = fn_1_138148(*(void**)self, 0x10000);
    if (d != 0) {
        fn_1_13A368(lbl_1_data_1B074, c, 0xa0);
    }
    ((void (*)(void*, int))VT4(self, 0xbc))(self, e);

    void* tbl[21];
    tbl[0] = (void*)fn_1_13D090;
    tbl[1] = (void*)fn_1_13D0CC;
    tbl[2] = (void*)fn_1_13D108;
    tbl[3] = (void*)fn_1_13D1F8;
    tbl[4] = (void*)fn_1_13D25C;
    tbl[5] = (void*)fn_1_13D2A4;
    tbl[6] = (void*)fn_1_13D308;
    tbl[7] = (void*)fn_1_13CE48;
    tbl[8] = (void*)fn_1_13CEFC;
    tbl[9] = (void*)fn_1_13CF98;
    tbl[10] = 0;
    tbl[11] = (void*)fn_1_13CFD8;
    for (int i = 0; i < 9; i++) {
        tbl[12 + i] = lbl_1_rodata_16340[i];
    }
    void* h = fn_1_13FDB8(tbl, &tbl[7], &tbl[12], d != 0 ? &tbl[2] : 0);
    if (h != 0) {
        void* g4 = lbl_1_bss_48C04;
        ((void (*)(void*))VT0(g4, 0xc))(g4);
        int code = fn_1_13E1B0(self, h);
        fn_1_13BC68(self, code);
        return 0;
    }
    h = fn_1_1400F8(a, 0, 0, d != 0);
    if (h != 0) {
        void* g4 = lbl_1_bss_48C04;
        ((void (*)(void*))VT0(g4, 0xc))(g4);
        fn_1_13FF3C();
        int code = fn_1_13E1B0(self, h);
        fn_1_13BC68(self, code);
        return 0;
    }
    fn_1_1412D4(1);
    fn_1_141454(0x8000);
    unsigned int tmp = lbl_1_rodata_16364;
    fn_1_14151C(&tmp);
    *((unsigned char*)self + 0x594) = 1;
    return 1;
}

// Resolves a slot through the state table at lbl_1_data_1B070[0].
extern "C" int fn_1_13CE48(void* a, int b) {
    if (a == 0) {
        return -1;
    }
    if (b != 0) {
        return -1;
    }
    if (lbl_1_data_1B070[0] != 0) {
        return -1;
    }
    void* obj = lbl_1_bss_48BE8.b00;
    void* h = ((void* (*)(void*, void*, int))VT4(obj, 0x14))(obj, a, 0x11);
    lbl_1_data_1B070[0] = h;
    return h == 0 ? -1 : 0;
}

extern "C" int fn_1_13CEFC(int* idx) {
    void* h = lbl_1_data_1B070[*idx];
    if (h == 0) {
        return 0;
    }
    void* inner = *(void**)h;
    unsigned char ok = 0;
    if (inner != 0) {
        ok = ((unsigned char (*)(void*, void*))VT4(inner, 0x38))(inner, h);
    }
    if (ok) {
        lbl_1_data_1B070[*idx] = 0;
        return 1;
    }
    return 0;
}

extern "C" int fn_1_13CF98(int idx, int a, int b) {
    void* h = lbl_1_data_1B070[idx];
    if (h == 0) {
        return 0;
    }
    return fn_1_13C8AC((void**)h, a, b);
}

// Maps the mode 0..2 to 1..3 (anything else to 0) and forwards to the slot.
extern "C" int fn_1_13CFD8(int idx, void* a, int m) {
    void* h = lbl_1_data_1B070[idx];
    if (h == 0) {
        return -1;
    }
    int mode = (m >= 0 && m <= 2) ? m + 1 : 0;
    void* inner = *(void**)h;
    unsigned char ok = 0;
    if (inner != 0) {
        ok = ((unsigned char (*)(void*, void*, int, void*))VT4(inner, 0x28))(inner, h, mode, a);
    }
    return ok ? 0 : -1;
}

extern "C" void fn_1_13D090(void* x) {
    void* g2 = lbl_1_bss_48C00;
    ((void (*)(void*, void*))VT0(g2, 0x1c))(g2, x);
}

extern "C" void fn_1_13D0CC(void* x) {
    void* g2 = lbl_1_bss_48C00;
    ((void (*)(void*, void*))VT0(g2, 0x2c))(g2, x);
}

extern "C" int fn_1_13D108(void* arg) {
    if (lbl_1_bss_48BF0 != 0) {
        return 0;
    }
    void* obj = lbl_1_bss_48BEC;
    void* h = ((void* (*)(void*, void*, int))VT4(obj, 0x14))(obj, lbl_1_data_1B074, 0x57);
    lbl_1_bss_48BF0 = h;
    if (h == 0) {
        return 0;
    }
    void* inner = *(void**)h;
    unsigned char ok = 0;
    if (inner != 0) {
        ok = ((unsigned char (*)(void*, void*, void*))VT4(inner, 0x40))(inner, h, arg);
    }
    if (ok) {
        return 1;
    }
    inner = *(void**)lbl_1_bss_48BF0;
    if (inner != 0) {
        ((void (*)(void*, void*))VT4(inner, 0x38))(inner, lbl_1_bss_48BF0);
    }
    lbl_1_bss_48BF0 = 0;
    return 0;
}

extern "C" int fn_1_13D1F8(void) {
    void* h = lbl_1_bss_48BF0;
    if (h == 0) {
        return 0;
    }
    void* inner = *(void**)h;
    if (inner != 0) {
        ((void (*)(void*, void*))VT4(inner, 0x38))(inner, h);
    }
    lbl_1_bss_48BF0 = 0;
    return 1;
}

extern "C" int fn_1_13D25C(int a, int b) {
    void* h = lbl_1_bss_48BF0;
    if (h == 0) {
        return 0;
    }
    return fn_1_13C8AC((void**)h, a, b);
}

extern "C" int fn_1_13D2A4(int a, int b) {
    void* h = lbl_1_bss_48BF0;
    if (h == 0) {
        return 0;
    }
    void* inner = *(void**)h;
    if (inner == 0) {
        return 0;
    }
    return ((int (*)(void*, void*, int, int))VT4(inner, 0x1c))(inner, h, a, b);
}

extern "C" int fn_1_13D308(int a) {
    void* h = lbl_1_bss_48BF0;
    if (h == 0) {
        return -1;
    }
    void* inner = *(void**)h;
    unsigned char ok = 0;
    if (inner != 0) {
        ok = ((unsigned char (*)(void*, void*, int, int))VT4(inner, 0x28))(inner, h, 1, a);
    }
    return ok ? 0 : -1;
}

// zlib inflate of one buffer: a is the input, b its length, c the output and
// outlen the output capacity in, produced length out.
extern "C" int fn_1_13D37C(void* a, unsigned int b, void* c, unsigned int* outlen) {
    CbZStream s;
    s.next_in = a;
    s.avail_in = b;
    s.next_out = c;
    s.avail_out = *outlen;
    s.zalloc = (void*)fn_1_13D5B0;
    s.zfree = (void*)fn_1_13D5EC;
    ((void (*)(void*, int))VT0(lbl_1_bss_48C04, 0x18))(lbl_1_bss_48C04, 0);
    int r = fn_1_143804(&s, lbl_1_data_1B128, 0x38);
    if (r != 0) {
        return r;
    }
    r = fn_1_1439E0(&s, 4);
    if (r == 1) {
        *outlen = s.total_out;
        return fn_1_143784(&s);
    }
    fn_1_143784(&s);
    if (r == 0) {
        return -5;
    }
    return r;
}

// Copies b bytes from a to c when b fits the capacity in *outlen.
extern "C" int fn_1_13D46C(void* a, unsigned int b, void* c, unsigned int* outlen) {
    if (b > *outlen) {
        return -1;
    }
    *outlen = b;
    memcpy(c, a, b);
    return 0;
}

extern "C" void fn_1_13D4B8(void* p, int n) {
    if (lbl_1_bss_48BE8.b10 == 0) {
        void* obj = lbl_1_bss_48BE8.b0c;
        lbl_1_bss_48BE8.b10 = ((void* (*)(void*, void*, int))VT4(obj, 0x14))(obj, lbl_1_data_1B130, 0x16);
    }
    void* h = lbl_1_bss_48BE8.b10;
    if (h == 0) {
        return;
    }
    void* inner = *(void**)h;
    if (lbl_1_bss_48BE8.b14 == 1) {
        unsigned int tmp = *(unsigned int*)p;
        if (inner != 0) {
            ((void (*)(void*, void*, void*, int))VT4(inner, 0x1c))(inner, h, &tmp, 4);
        }
    } else {
        if (inner != 0) {
            ((void (*)(void*, void*, void*, int))VT4(inner, 0x1c))(inner, h, p, n);
        }
    }
    h = lbl_1_bss_48BE8.b10;
    inner = *(void**)h;
    if (inner != 0) {
        ((void (*)(void*, void*))VT4(inner, 0x34))(inner, h);
    }
}

extern "C" void* fn_1_13D5B0(void* opaque, unsigned int items, unsigned int size) {
    (void)opaque;
    return ((void* (*)(void*, unsigned int))VT0(lbl_1_bss_48C04, 0x1c))(lbl_1_bss_48C04, items * size);
}

extern "C" void fn_1_13D5EC(void* opaque, void* p) {
    (void)opaque;
    ((void (*)(void*, void*))VT0(lbl_1_bss_48C04, 0x2c))(lbl_1_bss_48C04, p);
}

// Directory walk: pulls entries out of the object until the list is empty.
extern "C" int fn_1_13D624(void* self, char* dst, int size) {
    if (*((unsigned char*)self + 0x594) == 0) {
        fn_1_13BC68(self, 1);
        return 0;
    }
    if (dst == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    char b_c[0x80];
    char b_8c[0x80];
    char b_10c[0xa0];
    unsigned char flag = 0;

    strcpy(b_8c, (char*)((char* (*)(void*))VT4(self, 0xa8))(self));
    char* cur = (char*)((char* (*)(void*))VT4(self, 0xb8))(self);
    for (;;) {
        unsigned char ok = ((unsigned char (*)(void*, void*, void*, int, int, int))VT4(self, 0xcc))(self, dst, b_10c, 0xa0, 0, 1);
        if (!ok) {
            return 0;
        }
        int r = fn_1_141174(b_10c, &flag);
        if (r == 0 && flag != 0) {
            fn_1_13A368(dst, b_10c, size);
            break;
        }
        if (cur == 0 || *cur == 0) {
            break;
        }
        char* found = strstr(cur, lbl_1_data_1B140);
        if (found != 0) {
            fn_1_13A3B0(b_c, cur, 0x80, (int)(found - cur));
            cur = found + 1;
        } else {
            fn_1_13A368(b_c, cur, 0x80);
            cur = 0;
        }
        ((void (*)(void*, void*))VT4(self, 0xac))(self, b_8c);
        ((void (*)(void*, void*))VT4(self, 0xac))(self, b_c);
    }
    ((void (*)(void*, void*))VT4(self, 0xac))(self, b_8c);
    return flag;
}
