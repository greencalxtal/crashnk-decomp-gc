// REL unit .text 0x18D460-0x18D5AC (fn_1_18D460): flag preamble on lbl_1_bss_49DC8,
// then fn_80057240 builds the compound meta field object into a temporary, which
// is stored through *dst with refcounts (ADDREF/REL, retail masks 0x7FFFFF on the
// count word at +4).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and
// refcount sequence; register allocation differs.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define ADDREF(o) do { if (o) S32(o, 4) += 1; } while (0)
#define REL(o) do { if (o) { S32(o, 4) -= 1; if (!(S32(o, 4) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20940[];
extern char lbl_1_data_20948[];
extern void fn_80057240(void* out, s32 a1, void* a2, void* a3, void* a4, void* a5, void* a6, s32 a7,
                        void* s0, s32 s1, void* s2, s32 s3, void* s4);
extern void fn_800590E4(void* obj);
extern void igCompoundMetaField_getMetaObject(void);
extern void fn_1_188B94(void);
extern void fn_1_18D31C(void);
extern void fn_1_18D5AC(void);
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

extern "C" void fn_1_18D460(void** dst) {
    void* out = 0;
    void* tmp;
    flags_init();
    fn_80057240(&out, 0, lbl_1_bss_49DC8 + 0x35C, (void*)igCompoundMetaField_getMetaObject, (void*)fn_1_188B94,
                (void*)fn_1_18D5AC, lbl_1_data_20948, 0x38, (void*)fn_1_18D31C, 0,
                0, 0, lbl_1_data_20940);
    tmp = out;
    ADDREF(out);
    REL(out);
    *dst = tmp;
    ADDREF(*dst);
    REL(tmp);
}
