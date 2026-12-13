// REL unit .text 0x17DE9C..0x17E2C8:
//   vvInstancedActor_getMetaObject builds the class meta object through
//     fn_80057240 into a refcounted handle (getMeta shape as in
//     rel_1db734.cpp; stack: instantiate fn_1_17DB44, unused,
//     fields fn_1_17DFF8, fn_1_17E2C8, extra table lbl_1_data_1E9B4).
//   fn_1_17DFF8 meta field setup: registers 0x25 fields from the string
//     table at lbl_1_data_1E678 (+0x364); per-field actions in order:
//     n+0 pooled lbl_1_bss_49868 at +0x38; n+8 fn_80045A94(field, 0x64);
//     n+0xA stores &fn_1_17DAA8 at +0x34; n+0xC fn_8001F2FC(field, 1);
//     n+0xF float default 1.0 (fn_8003A1D4); n+0x12 fn_80045A94(field,
//     -1); n+0x13 pooled lbl_1_bss_49738 at +0x38; n+0x14 pooled
//     lbl_1_bss_49760 (the meta global itself) at +0x38; n+0x1B
//     fn_8001F2FC(field, 1); n+0x1E pooled lbl_80239AB0 at +0x38 and 1
//     at +0x34; n+0x1F pooled lbl_80239928 at +0x38 and 1 at +0x34;
//     n+0x20 float default 2.0; n+0x23 byte 0 at +0x26; n+0x24
//     fn_80045A94(field, -1) and byte 0 at +0x26; names from
//     +0x628/+0x6BC/+0x750.
//
// EQUIVALENT (fields-init class for fn_1_17DFF8): GC/2.7 rematerialises
// the string-table base and rotates registers vs retail; the getMeta
// function matches the rel_1db734 shape.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct Rt {
    void** vt;
    u32 rc;
    void release() {
        rc = rc - 1;
        if ((rc & 0x7FFFFF) == 0) fn_800590E4(this);
    }
};

extern "C" {
void igNode_getMetaObject();
void fn_1_17B5B0();
void fn_1_10430();
void fn_1_17DB44();
void fn_1_17DFF8();
void fn_1_17E2C8();
u32 fn_1_17DAA8();
}

// Refcounted handle returned through a hidden first argument; the
// copy/addref/release sequence is written out by hand (IG_META_RETURN in
// ig/ig_twins.h) so no destructor is emitted for this TU.
struct Ref {
    Rt* p;
};

extern "C" void fn_80057240(Ref* out, int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

struct Pool {
    u8 pad0[0x435];
    u8 flag;
    s8 guard;
    u8 pad1[0x4B8 - 0x437];
    Rt* slot;
};
extern u8 lbl_1_bss_492A8[];
extern char lbl_1_data_1E9C8[];
extern char lbl_1_data_1E9B4[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void vvInstancedActor_getMetaObject(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_492A8;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igNode_getMetaObject,
                        (void*)fn_1_17B5B0, (void*)fn_1_10430, (void*)lbl_1_data_1E9C8, 0x180,
                        (void*)fn_1_17DB44, 0, (void*)fn_1_17DFF8, (void*)fn_1_17E2C8, (void*)lbl_1_data_1E9B4);
    v[1] = v[0];
    if (v[1]) v[1]->rc = v[1]->rc + 1;
    if (v[0]) {
        v[0]->rc = v[0]->rc - 1;
        if ((v[0]->rc & 0x7FFFFF) == 0) fn_800590E4(v[0]);
    }
    out->p = v[1];
    if (out->p) out->p->rc = out->p->rc + 1;
    if (v[1]) v[1]->release();
}

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_80045A94(void* field, s32 value);
void fn_8001F2FC(void* field, s32 n);
void fn_8003A1D4(void* field, float value);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_49760;
extern u32 lbl_1_bss_49738;
extern u32 lbl_1_bss_49868;
extern Glob* lbl_802329D0;
extern u32 lbl_80239928;
extern u32 lbl_80239AB0;
extern float lbl_1_rodata_16FE8;
extern float lbl_1_rodata_16FEC;
extern char lbl_1_data_1E678[];

void fn_1_17DFF8() {
    void* meta = lbl_1_bss_49760;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x364, 0x25);
    u8* f0 = fn_80056674(meta, idx);
    if (lbl_1_bss_49868 == 0)
        lbl_1_bss_49868 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) = lbl_1_bss_49868;
    fn_80045A94(fn_80056674(meta, idx + 8), 0x64);
    *(void**)(fn_80056674(meta, idx + 0xA) + 0x34) = (void*)fn_1_17DAA8;
    fn_8001F2FC(fn_80056674(meta, idx + 0xC), 1);
    fn_8003A1D4(fn_80056674(meta, idx + 0xF), lbl_1_rodata_16FE8);
    fn_80045A94(fn_80056674(meta, idx + 0x12), -1);
    u8* f13 = fn_80056674(meta, idx + 0x13);
    if (lbl_1_bss_49738 == 0)
        lbl_1_bss_49738 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f13 + 0x38) = lbl_1_bss_49738;
    u8* f14 = fn_80056674(meta, idx + 0x14);
    if (lbl_1_bss_49760 == 0)
        lbl_1_bss_49760 = (void*)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f14 + 0x38) = (u32)lbl_1_bss_49760;
    fn_8001F2FC(fn_80056674(meta, idx + 0x1B), 1);
    u8* f1E = fn_80056674(meta, idx + 0x1E);
    if (lbl_80239AB0 == 0)
        lbl_80239AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1E + 0x38) = lbl_80239AB0;
    *(u8*)(f1E + 0x34) = 1;
    u8* f1F = fn_80056674(meta, idx + 0x1F);
    if (lbl_80239928 == 0)
        lbl_80239928 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1F + 0x38) = lbl_80239928;
    *(u8*)(f1F + 0x34) = 1;
    fn_8003A1D4(fn_80056674(meta, idx + 0x20), lbl_1_rodata_16FEC);
    *(u8*)(fn_80056674(meta, idx + 0x23) + 0x26) = 0;
    u8* f24 = fn_80056674(meta, idx + 0x24);
    fn_80045A94(f24, -1);
    *(u8*)(f24 + 0x26) = 0;
    fn_80056738(meta, base + 0x628, base + 0x6BC, base + 0x750, idx);
}
}
