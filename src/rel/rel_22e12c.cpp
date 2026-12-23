// REL unit .text 0x22E12C..0x22E278: getMetaObject of the vvOcclusionGamecubeEndAttr class
// (retail fn_1_22E12C, 1 function). Same shape as vvOcclusionAttr_getMetaObject:
// abstract 0, slot lbl_1_bss_60998+0x16C, size 0x10, create fn_1_22E084, init fn_1_22E2CC.
// Flags: cflags_rel (GC/2.7), see configure.py.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct Ref {                       // refcounted object: count at +4
    u8 _00[4];
    s32 rc;
};

extern "C" {
extern u8 lbl_1_bss_60998[];       // meta state block: once-flags at +0x129/+0x12A, slots at +0x144..
extern u8 lbl_1_data_337F0[];
void fn_80057240(void** out, u8 abs, void* slot, void* parentGet, void* parentClass, void* ownClass,
                 const char* name, u32 size, void* a9, void* a10, void* a11, void* a12, void* a13);
void fn_800590E4(void* obj);
void igVisualAttribute_getMetaObject(void** out);
void fn_1_1E6BB4();
}

static void addref(void* p) {
    ((Ref*)p)->rc += 1;
}

static void release(void* p) {
    Ref* r = (Ref*)p;
    r->rc -= 1;
    if (((u32)r->rc & 0x007FFFFFu) == 0) {
        fn_800590E4(p);
    }
}

// Tail of the getMetaObject (IG_META_RETURN): v[1] = v[0] (+1), release v[0], *out = v[1] (+1), release v[1].
static void metaReturn(void** v, void** out) {
    v[1] = v[0];
    if (v[1]) addref(v[1]);
    if (v[0]) release(v[0]);
    *out = v[1];
    if (*out) addref(*out);
    if (v[1]) release(v[1]);
}

// Once-guard of the meta state block (lbz/extsb/stb at +0x12A and +0x129).
static void metaOnce() {
    u8* g = lbl_1_bss_60998;
    if (g[0x12A] == 0) {
        g[0x129] = 0;
        g[0x12A] = 1;
    }
    if (g[0x129] == 0) {
        g[0x129] = 1;
    }
}

extern "C" void fn_1_22E084();
extern "C" void fn_1_22E278();
extern "C" void fn_1_22E2CC();
extern "C" u8 lbl_1_data_338D0[];   // "vvOcclusionGamecubeEndAttr"

extern "C" void fn_1_22E12C(void** out) {
    void* v[2];
    metaOnce();
    fn_80057240(&v[0], 0, lbl_1_bss_60998 + 0x16C, (void*)igVisualAttribute_getMetaObject,
                (void*)fn_1_1E6BB4, (void*)fn_1_22E278, (const char*)lbl_1_data_338D0, 0x10,
                (void*)fn_1_22E084, 0, (void*)fn_1_22E2CC, 0, 0);
    metaReturn(v, out);
}
