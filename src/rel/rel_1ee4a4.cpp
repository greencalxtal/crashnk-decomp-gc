// REL unit .text 0x1EE4A4-0x1EE958: fn_1_1EE4A4 (rebinds the 0x248..0x254 names and
// the 0x14/0x224/0x234 slot arrays, then drops the owner list) and fn_1_1EE874 (clears
// the same slot arrays). Names are local placeholders: offsets and call targets are
// verified against retail. Interned names come from the 3-string table lbl_1_data_2B0C8.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FLD(p, off) (*(void**)((u8*)(p) + (off)))
#define FLDU(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_802333A8;
extern char lbl_1_data_2B0C8[];
extern void* lbl_1_bss_58FB8;
void* fn_8005A8B4(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void* fn_8015039C(void* obj);
void* fn_8009D340(void* pool);
void* fn_8008829C(void* pool);
void fn_8005B9F8(void* list, void* value);
void fn_8002943C(void* out, void* a, s32 b);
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

// Refcount at +4; freed when the low 23 bits reach zero.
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

extern "C" void fn_1_1EE4A4(void* self) {
    void* s0 = internName(lbl_1_data_2B0C8 + 0);
    void* s1 = internName(lbl_1_data_2B0C8 + 12);
    void* s2 = internName(lbl_1_data_2B0C8 + 24);

    fn_80166BCC(FLD(self, 0xc), s0, FLD(self, 0x248));
    fn_80166BCC(FLD(self, 0xc), FLD(self, 0x248), FLD(self, 0x24c));
    fn_80166BCC(FLD(self, 0xc), FLD(self, 0x24c), s1);
    fn_80166BCC(FLD(self, 0xc), s1, FLD(self, 0x250));
    fn_80166BCC(FLD(self, 0xc), FLD(self, 0x250), FLD(self, 0x254));
    fn_80166BCC(FLD(self, 0xc), FLD(self, 0x254), s2);

    void* list = fn_8015039C(fn_8005A8B4(self));
    for (;;) {
        void* b = FLD(FLD(FLD(self, 0xc), 0x1c), 0x8);
        if (FLDU(b, 0x8) == 0) break;
        fn_8005B9F8(list, ((void**)FLD(b, 0x10))[0]);
        void* mgr = FLD(self, 0xc);
        fn_80166B74(mgr, ((void**)FLD(FLD(FLD(mgr, 0x1c), 0x8), 0x10))[0]);
        u32 tmp[4];
        fn_8002943C(tmp, FLD(FLD(self, 0xc), 0x1c), 0);
    }
    for (s32 i = 0; i < (s32)FLDU(list, 0x8); i++) {
        fn_80166B24(FLD(self, 0xc), ((void**)FLD(list, 0x10))[i]);
    }

    for (s32 i = 0; i < 4; i++) {
        u32 off = (u32)i * 4;
        void* o = fn_8005A8B4(self);
        release(FLD(self, 0x14 + off));
        FLD(self, 0x14 + off) = fn_8009D340(o);
        o = fn_8005A8B4(self);
        release(FLD(self, 0x224 + off));
        FLD(self, 0x224 + off) = fn_8008829C(o);
        o = fn_8005A8B4(self);
        release(FLD(self, 0x234 + off));
        FLD(self, 0x234 + off) = fn_8008829C(o);
    }

    lbl_1_bss_58FB8 = self;
    release(list);
    releaseStr(s2);
    releaseStr(s1);
    releaseStr(s0);
}

extern "C" void fn_1_1EE874(void* self) {
    for (s32 i = 0; i < 4; i++) {
        u32 off = (u32)i * 4;
        release(FLD(self, 0x14 + off));
        FLD(self, 0x14 + off) = 0;
        release(FLD(self, 0x224 + off));
        FLD(self, 0x224 + off) = 0;
        release(FLD(self, 0x234 + off));
        FLD(self, 0x234 + off) = 0;
    }
    lbl_1_bss_58FB8 = 0;
}
