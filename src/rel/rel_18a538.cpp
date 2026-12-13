// REL unit .text 0x18A538..0x18A790 (fn_1_18A538, fn_1_18A604):
//   fn_1_18A538 meta field setup: registers one field from the string
//     table at lbl_1_data_20160 (+0x4A4), stores the lazily built
//     lbl_1_bss_4A050 value at +0x38 and 1 at +0x34, names it from
//     +0x4A8/+0x4AC/+0x4B0.
//   fn_1_18A604 instantiate: creates a 0x1C-byte object, installs the
//     vtable lbl_1_data_22F58 while clearing +8/+0xC/+0x10/+0x14/+0x18,
//     reads the word at the meta-driven offset, then destroys it
//     releasing +0x18..+8 and freeing through __dl__8igObjectFPv.
//
// EQUIVALENT: the fields-init function is the usual fields-init class
// (GC/2.7 rematerialises the string-table base vs retail); the
// instantiate function follows the rel_18aebc shape.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[4];
    void* f8;
    void* fC;
    void* f10;
    void* f14;
    void* f18;
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern void* lbl_1_bss_4A07C;
extern u32 lbl_1_bss_4A050;
extern Glob* lbl_802329D0;
extern char lbl_1_data_20160[];
extern char lbl_1_data_22F58;
}

extern "C" void fn_1_18A538() {
    void* meta = lbl_1_bss_4A07C;
    char* base = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x4A4, 1);
    u8* f0 = fn_80056674(meta, idx);
    if (lbl_1_bss_4A050 == 0)
        lbl_1_bss_4A050 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) = lbl_1_bss_4A050;
    *(u8*)(f0 + 0x34) = 1;
    fn_80056738(meta, base + 0x4A8, base + 0x4AC, base + 0x4B0, idx);
}

extern "C" void* fn_1_18A604() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = &lbl_1_data_22F58;
        o->f8 = 0;
        o->fC = 0;
        o->f10 = 0;
        o->f14 = 0;
        o->f18 = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = &lbl_1_data_22F58;
        if (&o->f18 != 0) {
            RefObj* r = (RefObj*)o->f18;
            if (r != 0) {
                r->refs = r->refs - 1;
                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
            }
        }
        if (&o->f14 != 0) {
            RefObj* r = (RefObj*)o->f14;
            if (r != 0) {
                r->refs = r->refs - 1;
                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
            }
        }
        if (&o->f10 != 0) {
            RefObj* r = (RefObj*)o->f10;
            if (r != 0) {
                r->refs = r->refs - 1;
                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
            }
        }
        if (&o->fC != 0) {
            RefObj* r = (RefObj*)o->fC;
            if (r != 0) {
                r->refs = r->refs - 1;
                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
            }
        }
        if (&o->f8 != 0) {
            RefObj* r = (RefObj*)o->f8;
            if (r != 0) {
                r->refs = r->refs - 1;
                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
