// REL unit .text 0x18A7B8-0x18A90C (fn_1_18A7B8): same registrar shape as
// fn_1_18A390 (flag preamble, fn_80057240 temporary, refcounted store into self->f0).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and refcount
// sequence; register allocation differs.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define ADDREF(o) do { if (o) S32(o, 4) += 1; } while (0)
#define REL(o) do { if (o) { S32(o, 4) -= 1; if (!(S32(o, 4) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20614[];
extern char lbl_1_data_20628[];
extern void fn_80057240(void* out, s32 a1, void* a2, void* a3, void* a4, void* a5, void* a6, s32 a7,
                        void* s0, s32 s1, void* s2, s32 s3, void* s4);
extern void fn_800590E4(void* obj);
extern void fn_80058D54(void);
extern void fn_1_17D784(void);
extern void fn_1_18A604(void);
extern void fn_1_18A90C(void);
extern void fn_1_18A960(void);
}

static void flags_init(void) {
    u8* f = lbl_1_bss_49DC8;
    if (*(s8*)(f + 0x1EA) == 0) {
        f[0x1E9] = 0;
        f[0x1EA] = 1;
    }
    if (f[0x1E9] == 0) {
        f[0x1E9] = 1;
    }
}

extern "C" void fn_1_18A7B8(void* self) {
    void* out = 0;
    void* tmp;
    flags_init();
    fn_80057240(&out, 0, lbl_1_bss_49DC8 + 0x2BC, (void*)fn_80058D54, (void*)fn_1_17D784,
                (void*)fn_1_18A90C, lbl_1_data_20628, 0x1C, (void*)fn_1_18A604, 0,
                (void*)fn_1_18A960, 0, lbl_1_data_20614);
    tmp = out;
    ADDREF(out);
    REL(out);
    PTR(self, 0) = tmp;
    ADDREF(PTR(self, 0));
    REL(tmp);
}
