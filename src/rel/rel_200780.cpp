// REL unit .text 0x200780-0x2008DC: vvFireSFX2_getMetaObject.
// Same guard as vvFireSFX2List (pool lbl_1_bss_5B210), meta slot at +0x3B8,
// parent igNode_getMetaObject. Returns a counted reference in *out.

typedef signed char s8;
typedef signed int s32;

#define WRD(p, o) (*(s32*)((char*)(p) + (o)))
#define ADD_REF(p) do { if (p) WRD(p, 4) += 1; } while (0)
#define RELEASE_REF(p) \
    do { if (p) { WRD(p, 4) -= 1; if (!(WRD(p, 4) & 0x7FFFFF)) fn_800590E4(p); } } while (0)
#define META_RETURN(v, out) \
    v[1] = v[0];            \
    ADD_REF(v[1]);          \
    RELEASE_REF(v[0]);      \
    *(out) = v[1];          \
    ADD_REF(*(out));        \
    RELEASE_REF(v[1]);
#define SFX_GUARD(pool)                                       \
    do {                                                      \
        if (*(s8*)((pool) + 0x39E) == 0) {                    \
            *(s8*)((pool) + 0x39D) = 0;                       \
            *(s8*)((pool) + 0x39E) = 1;                       \
        }                                                     \
        if (*(s8*)((pool) + 0x39D) == 0) *(s8*)((pool) + 0x39D) = 1; \
    } while (0)

extern "C" {
extern char lbl_1_bss_5B210[];
extern char lbl_1_data_2D098[];
extern char lbl_1_data_2D0A4[];
void fn_800590E4(void* p);
void fn_80057240(void** result, s32 abstract, void* slot, void* parent, void* hook,
                 void* getMeta, const char* name, s32 size, void* create, void* unused1,
                 void* init, void* unused2, void* fields);
void fn_1_20058C(void);
void fn_1_200930(void);
void fn_1_200AEC(void);
void fn_1_2008DC(void);
void fn_1_17B5B0(void);
void igNode_getMetaObject(void**);
}

extern "C" void vvFireSFX2_getMetaObject(void** out) {
    char* pool = lbl_1_bss_5B210;
    void* v[2];

    SFX_GUARD(pool);
    fn_80057240(&v[0], 0, pool + 0x3B8, (void*)igNode_getMetaObject, (void*)fn_1_17B5B0,
                (void*)fn_1_2008DC, lbl_1_data_2D0A4, 0x38, (void*)fn_1_20058C, 0,
                (void*)fn_1_200930, (void*)fn_1_200AEC, lbl_1_data_2D098);
    META_RETURN(v, out)
}
