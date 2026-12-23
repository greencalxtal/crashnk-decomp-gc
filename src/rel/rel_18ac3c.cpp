// REL unit .text 0x18AC3C-0x18AD90 (fn_1_18AC3C): same registrar shape as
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
extern char lbl_1_data_206D8[];
extern char lbl_1_data_206E0[];
extern void fn_80057240(void* out, s32 a1, void* a2, void* a3, void* a4, void* a5, void* a6, s32 a7,
                        void* s0, s32 s1, void* s2, s32 s3, void* s4);
extern void fn_800590E4(void* obj);
extern void igObjectList_getMetaObject(void);
extern void fn_1_17B238(void);
extern void fn_1_18AB7C(void);
extern void fn_1_18AD90(void);
extern void fn_1_18ADE4(void);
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

extern "C" void fn_1_18AC3C(void* self) {
    void* out = 0;
    void* tmp;
    flags_init();
    fn_80057240(&out, 0, lbl_1_bss_49DC8 + 0x2D4, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                (void*)fn_1_18AD90, lbl_1_data_206E0, 0x14, (void*)fn_1_18AB7C, 0,
                (void*)fn_1_18ADE4, 0, lbl_1_data_206D8);
    tmp = out;
    ADDREF(out);
    REL(out);
    PTR(self, 0) = tmp;
    ADDREF(PTR(self, 0));
    REL(tmp);
}
