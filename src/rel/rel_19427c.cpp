// REL unit .text 0x19427C-0x1943C8 (fn_1_19427C): registrar with the
// igDataList getter (fn_80057240 call shape of fn_1_18A390; s4 is NULL here).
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
extern char lbl_1_data_20E20[];
extern void fn_80057240(void* out, s32 a1, void* a2, void* a3, void* a4, void* a5, void* a6, s32 a7,
                        void* s0, s32 s1, void* s2, s32 s3, void* s4);
extern void fn_800590E4(void* obj);
extern void igDataList_getMetaObject(void);
extern void fn_1_1887C8(void);
extern void fn_1_1941D4(void);
extern void fn_1_19441C(void);
extern void fn_1_1943C8(void);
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

extern "C" void fn_1_19427C(void* self) {
    void* out = 0;
    void* tmp;
    flags_init();
    fn_80057240(&out, 0, lbl_1_bss_49DC8 + 0x44C, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8,
                (void*)fn_1_1943C8, lbl_1_data_20E20, 0x14, (void*)fn_1_1941D4, 0,
                (void*)fn_1_19441C, 0, 0);
    tmp = out;
    ADDREF(out);
    REL(out);
    PTR(self, 0) = tmp;
    ADDREF(PTR(self, 0));
    REL(tmp);
}
