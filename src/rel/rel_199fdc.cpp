// REL unit .text 0x199FDC..0x19A1A4 (fn_1_199FDC): igObject instantiate.
// Allocates 0x40 bytes through __nw__8igObjectFUlP12igMemoryPool, constructs the
// vtable chain (lbl_8021FB28, lbl_1_data_24584, lbl_1_data_24534), reads the word at the meta-driven
// offset (*(void**)lbl_802329D0 + 0x390), then destroys the object through
// the release chain and __dl__8igObjectFPv; returns the word read.
//
// Matching (byte-for-byte).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
extern char lbl_8021FB28;
extern char lbl_1_data_24584;
extern char lbl_1_data_24534;
extern void* lbl_802329D0;
}

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[0x8];
    void* fC;  // 0xC
    void* f10;  // 0x10
    void* f14;  // 0x14
    u8 pad18[0x4];
    void* f1C;  // 0x1C
    u8 pad20[0x1C];
    void* f3C;  // 0x3C
};

extern "C" void* fn_1_199FDC() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = &lbl_8021FB28;
        o->fC = 0;
        o->f10 = 0;
        o->f14 = 0;
        o->f1C = 0;
        o->vt = &lbl_1_data_24584;
        o->vt = &lbl_1_data_24534;
        o->f3C = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = &lbl_1_data_24534;
        if (&o->f3C != 0) {
                RefObj* r = (RefObj*)o->f3C;
                if (r != 0) {
                    r->refs = r->refs - 1;
                    if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                }
        }
        if (o != 0) {
            o->vt = &lbl_1_data_24584;
            if (o != 0) {
                o->vt = &lbl_8021FB28;
                if (&o->f1C != 0) {
                        RefObj* r = (RefObj*)o->f1C;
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
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
