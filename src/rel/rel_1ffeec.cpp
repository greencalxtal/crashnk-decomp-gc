// REL unit .text 0x1FFEEC-0x200038: vvFireSFX2List_getMetaObject.
// Pool guard flags at +0x39D/+0x39E, meta slot at +0x3A8. Builds the class once
// through fn_80057240 and returns a counted reference in *out.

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
        if (!*(s8*)((pool) + 0x39E)) {                        \
            *(s8*)((pool) + 0x39D) = 0;                       \
            *(s8*)((pool) + 0x39E) = 1;                       \
        }                                                     \
        if (*(s8*)((pool) + 0x39D) == 0) *(s8*)((pool) + 0x39D) = 1; \
    } while (0)

extern "C" {
extern char lbl_1_bss_5B210[];
extern char lbl_1_data_2D030[];
extern char lbl_1_data_2D038[];
void fn_800590E4(void* p);
void fn_80057240(void** result, s32 abstract, void* slot, void* parent, void* hook,
                 void* getMeta, const char* name, s32 size, void* create, void* unused1,
                 void* init, void* unused2, void* fields);
void fn_1_1FFE2C(void);
void fn_1_1FA95C(void);
void fn_1_200038(void);
void igNonRefCountedObjectList_getMetaObject(void**);
}

extern "C" void vvFireSFX2List_getMetaObject(void** out) {
    char* pool = lbl_1_bss_5B210;
    void* v[2];

    SFX_GUARD(pool);
    fn_80057240(&v[0], 0, pool + 0x3A8, (void*)igNonRefCountedObjectList_getMetaObject,
                (void*)fn_1_1FA95C, (void*)fn_1_200038, lbl_1_data_2D038, 0x14,
                (void*)fn_1_1FFE2C, 0, 0, 0, lbl_1_data_2D030);
    META_RETURN(v, out)
}
