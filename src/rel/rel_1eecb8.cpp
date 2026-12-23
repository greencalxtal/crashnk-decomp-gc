// REL unit .text 0x1EECB8-0x1EF05C: fn_1_1EECB8 (lazily binds the lbl_1_bss_58FD0
// object, refreshes the four slots at self+0x18 and rebinds three interned names) and
// fn_1_1EEFF4 (unbinds the lbl_1_bss_58FD0 object). Names are local placeholders.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define FLD(p, off) (*(void**)((u8*)(p) + (off)))
#define FLDU(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_802333A8;
extern char lbl_1_data_2B260[];
extern void* lbl_1_bss_58FC0;
extern void* lbl_1_bss_58FD0;
void* fn_8005A8B4(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void* fn_1_1E55C4(void* o);
void fn_1_1EDC40(void* o, s32 v);
void fn_80166B24(void* a, void* b);
void fn_80166B74(void* mgr, void* node);
void fn_80166BCC(void* a, void* b, void* c);
u32 fn_80046988(s32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
}

static void addRef(void* p) {
    if (p) FLDU(p, 4) += 1;
}

static void release(void* p) {
    if (p && ((FLDU(p, 4) -= 1) & 0x7FFFFF) == 0) fn_800590E4(p);
}

// Interned string: count at p-4, owning block at p-8.
static void releaseStr(void* p) {
    if (p && --FLDU(p, -4) == 0) fn_8006BD54(FLD(p, -8), (u8*)p - 8);
}

static void* namePool() {
    if (lbl_802333A8 == 0) {
        u32 m = fn_80046988(0x10);
        lbl_802333A8 = m ? fn_8004679C((void*)m) : 0;
    }
    return lbl_802333A8;
}

static void* internName(const char* s) {
    return fn_800468DC(namePool(), s);
}

extern "C" void fn_1_1EECB8(void* self) {
    lbl_1_bss_58FC0 = self;
    if (lbl_1_bss_58FD0 == 0) {
        void* a = fn_8005A8B4(self);
        release(lbl_1_bss_58FD0);
        void* o = fn_1_1E55C4(a);
        lbl_1_bss_58FD0 = o;
        addRef(o);
        void* t = FLD(self, 0x10);
        release(FLD(t, 0x54));
        FLD(t, 0x54) = o;
    }

    for (s32 i = 0; i < 4; i++) {
        u32 off = (u32)i * 4;
        void* a = FLD(self, 0x14);
        addRef(a);
        void* tbl = FLD(self, 0x10);
        void* old = FLD(tbl, off + 0x18);
        release(old);
        FLD(tbl, off + 0x18) = a;
    }

    fn_1_1EDC40(FLD(self, 0x10), 1);
    for (u32 k = 0; k < 4; k++) {
        FLDU(FLD(self, 0x10), k * 4 + 0x68) = 0;
        FLDU(FLD(self, 0x10), k * 4 + 0x58) = 0;
    }

    void* s0 = internName(lbl_1_data_2B260 + 0);
    void* s1 = internName(lbl_1_data_2B260 + 12);
    void* s2 = internName(lbl_1_data_2B260 + 24);

    fn_80166B74(FLD(self, 0xc), FLD(FLD(self, 0xc), 0x2c));
    fn_80166BCC(FLD(self, 0xc), s0, FLD(self, 0x10));
    fn_80166BCC(FLD(self, 0xc), FLD(self, 0x10), s1);
    fn_80166B24(FLD(self, 0xc), FLD(self, 0x10));

    releaseStr(s2);
    releaseStr(s1);
    releaseStr(s0);
}

extern "C" void fn_1_1EEFF4(void* self) {
    fn_80166B74(FLD(self, 0xc), FLD(self, 0x10));
    release(lbl_1_bss_58FD0);
    lbl_1_bss_58FD0 = 0;
}
