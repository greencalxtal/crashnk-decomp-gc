// REL unit .text 0x199830..0x199A50 (fn_1_199830): igObject instantiate.
// Allocates 0x28 bytes through __nw__8igObjectFUlP12igMemoryPool, constructs the
// vtable chain (lbl_1_data_24730, lbl_802201B8, lbl_1_data_25900), reads the word at the meta-driven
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
extern char lbl_1_data_24730;
extern char lbl_802201B8;
extern char lbl_1_data_25900;
extern void* lbl_802329D0;
}

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[0x4];
    void* f8;  // 0x8
    void* fC;  // 0xC
    void* f10;  // 0x10
    void* f14;  // 0x14
    void* f18;  // 0x18
    void* f1C;  // 0x1C
    u8 pad20[0x4];
    void* f24;  // 0x24
};

extern "C" void* fn_1_199830() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x28, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = &lbl_1_data_24730;
        o->vt = &lbl_802201B8;
        o->f8 = 0;
        o->fC = 0;
        o->f10 = 0;
        o->f14 = 0;
        o->f18 = 0;
        o->f1C = 0;
        o->vt = &lbl_1_data_25900;
        o->f24 = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = &lbl_1_data_25900;
        if (&o->f24 != 0) {
                RefObj* r = (RefObj*)o->f24;
                if (r != 0) {
                    r->refs = r->refs - 1;
                    if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                }
        }
        if (o != 0) {
            o->vt = &lbl_802201B8;
            if (&o->f1C != 0) {
                    RefObj* r = (RefObj*)o->f1C;
                    if (r != 0) {
                        r->refs = r->refs - 1;
                        if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                    }
            }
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
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
