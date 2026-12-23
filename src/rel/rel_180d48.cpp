// REL unit .text 0x180D48..0x180E94: vvActorList_getMetaObject.
// Builds the class meta object through fn_80057240 and hands back a refcounted
// handle in *out. The create/getMeta/parent hooks live in other units; this
// class has no init hook.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments and
// refcount sequence as the retail disassembly; register allocation differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern u8 lbl_1_bss_492A8[];
extern char lbl_1_data_1F1A4[];
extern char lbl_1_data_1F1AC[];
void fn_800590E4(void* p);
void fn_80057240(void* out, s32 abstract, void* slot, void* parent, void* hook, void* getMeta, void* name,
                 u32 size, void* create, s32 z1, void* init, s32 z2, void* fields);
void igObjectList_getMetaObject(void);
void fn_1_17B238(void);
void fn_1_180C88(void);
void fn_1_180E94(void);
}

static void addRef(void* p) {
    if (p) ((u32*)p)[1] += 1;
}

static void rel(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// Copies the fresh handle into *out, keeping both counts balanced.
static void metaStore(void** out, void* sret) {
    void* t = sret;
    addRef(t);
    rel(sret);
    *out = t;
    addRef(*out);
    rel(t);
}

extern "C" void vvActorList_getMetaObject(void** out) {
    u8* g = lbl_1_bss_492A8;
    void* sret;
    if ((s8)g[0x436] == 0) {
        g[0x435] = 0;
        g[0x436] = 1;
    }
    if (g[0x435] == 0) g[0x435] = 1;
    fn_80057240(&sret, 0, g + 0x5bc, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238, (void*)fn_1_180E94,
                (void*)lbl_1_data_1F1AC, 0x14, (void*)fn_1_180C88, 0, (void*)0, 0, (void*)lbl_1_data_1F1A4);
    metaStore(out, sret);
}
