// REL unit .text 0x1935D4-0x193720 (fn_1_1935D4): flag preamble on lbl_1_bss_49DC8,
// then fn_80057240 builds the compound meta field object of the class whose static
// slot is lbl_1_bss_49DC8+0x430 into a temporary, stored through *dst with refcounts.
// EQUIVALENT, not matching: same calls, offsets and refcount sequence.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define ADDREF(o) do { if (o) S32(o, 4) += 1; } while (0)
#define REL(o) do { if (o) { S32(o, 4) -= 1; if (!(S32(o, 4) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20D34[];
extern char lbl_1_data_20D3C[];
extern void fn_80057240(void* out, s32 a1, void* a2, void* a3, void* a4, void* a5, void* a6, s32 a7,
                        void* s0, s32 s1, void* s2, s32 s3, void* s4);
extern void fn_800590E4(void* obj);
extern void igCompoundMetaField_getMetaObject(void);
extern void fn_1_188B94(void);
extern void fn_1_193490(void);
extern void fn_1_193720(void);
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

extern "C" void fn_1_1935D4(void** dst) {
    void* out = 0;
    void* tmp;
    flags_init();
    fn_80057240(&out, 0, lbl_1_bss_49DC8 + 0x430, (void*)igCompoundMetaField_getMetaObject, (void*)fn_1_188B94,
                (void*)fn_1_193720, lbl_1_data_20D3C, 0x38, (void*)fn_1_193490, 0,
                0, 0, lbl_1_data_20D34);
    tmp = out;
    ADDREF(out);
    REL(out);
    *dst = tmp;
    ADDREF(*dst);
    REL(tmp);
}
