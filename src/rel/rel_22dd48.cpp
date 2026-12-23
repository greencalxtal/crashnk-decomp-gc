// REL unit .text 0x22DD48..0x22DE94: getMetaObject of the vvOcclusionAttr class
// (retail vvOcclusionAttr_getMetaObject, 1 function). fn_80057240 builds the meta
// object into the slot lbl_1_bss_60998+0x144 (abstract 1, size 0x2C, init
// fn_1_22DEE8, fields lbl_1_data_337F0); the result is returned as a counted reference.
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

extern "C" void fn_1_22DE94();
extern "C" void fn_1_22DEE8();
extern "C" u8 lbl_1_data_337F8[];   // "vvOcclusionAttr"

extern "C" void vvOcclusionAttr_getMetaObject(void** out) {
    void* v[2];
    metaOnce();
    fn_80057240(&v[0], 1, lbl_1_bss_60998 + 0x144, (void*)igVisualAttribute_getMetaObject,
                (void*)fn_1_1E6BB4, (void*)fn_1_22DE94, (const char*)lbl_1_data_337F8, 0x2C,
                0, 0, (void*)fn_1_22DEE8, 0, (void*)lbl_1_data_337F0);
    metaReturn(v, out);
}
