// REL unit .text 0x18F408..0x18F64C: fn_1_18F408 (binds two meta fields of
// the class at lbl_1_bss_4A164) and fn_1_18F528 (create / destroy of a 0x14-byte
// object with three counted references, the create-path of the class at 18F674).
// Equivalent: the retail null-object path reads the globals offset from address
// 0+off before the null test; the C returns 0 instead (no read of low memory).
#include "rel/twins.h"

struct RelGlob {
    u8 pad0[0x34];
    void* p34;
    u8 pad38[0x390 - 0x38];
    u32 off390;
};

struct RelField {
    u8 pad0[0x34];
    u8 flag34;
    u8 pad35[3];
    void* p38;
};

struct RefHdr {
    u32 f0;
    u32 refs;  // 0x04
};

struct RelObj14 {
    void* vt;   // 0x00
    u32 f4;     // 0x04
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
};

extern "C" {
extern RelGlob* lbl_802329D0;
extern void* lbl_1_bss_4A164;
extern void* lbl_80239990;
extern void* lbl_802399C8;
extern char lbl_1_data_20160[];
extern char lbl_1_data_21D28[];

s32 fn_80056B18(void* meta);
void* fn_80056674(void* meta, s32 index);
void fn_800566BC(void* meta, char* creators, s32 count);
void fn_80056738(void* meta, char* names, char* slots, char* offsets, s32 value);
void* fn_800575B0(void* arg);
void fn_800590E4(void* p);
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

static void bindField(void* meta, s32 index, void** global) {
    RelField* f = (RelField*)fn_80056674(meta, index);
    if (*global == 0)
        *global = fn_800575B0(lbl_802329D0->p34);
    f->p38 = *global;
    f->flag34 = 1;
}

static void refRelease(void* p) {
    if (p) {
        RefHdr* h = (RefHdr*)p;
        h->refs = h->refs - 1;
        if ((h->refs & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void fn_1_18F408() {
    void* meta = lbl_1_bss_4A164;
    char* base = lbl_1_data_20160;
    s32 index = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x930, 2);
    bindField(meta, index, &lbl_80239990);
    bindField(meta, index + 1, &lbl_802399C8);
    fn_80056738(meta, base + 0x938, base + 0x940, base + 0x948, index);
}

extern "C" void* fn_1_18F528() {
    RelObj14* obj = (RelObj14*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_21D28;
        obj->f8 = 0;
        obj->fC = 0;
        obj->f10 = 0;
    }
    void* result = obj ? *(void**)((char*)obj + lbl_802329D0->off390) : 0;
    if (obj) {
        obj->vt = lbl_1_data_21D28;
        refRelease(obj->f10);
        refRelease(obj->fC);
        refRelease(obj->f8);
        __dl__8igObjectFPv(obj);
    }
    return result;
}
