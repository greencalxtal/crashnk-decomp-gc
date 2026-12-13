// REL unit .text 0x228EC4..0x229220 (fn_1_228EC4): meta field setup.
// Generated from the retail instruction stream (call arguments and stores
// in retail order; lazy pooled values via fn_800575B0).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): GC/2.7 rematerialises
// the string-table base vs retail (fields-init class); same calls,
// arguments and stores.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;


struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* f0;
    u32 refs;
};

struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct ObjFE4 {
    void* vt;
    u32 pad4;
    Holder m8;
    u8 padC[0x28 - 0xC];
    Holder m28;
    Holder m2C;
    Holder m30;
    u8 pad34[0x44 - 0x34];
    Holder m44;
    u8 pad48[0x50 - 0x48];
    Holder m50;
    Holder m54;
};


extern "C" {
void fn_8001F2FC(void* field, s32 n);
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5FC78;
extern u32 lbl_8023ADA8;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
extern char lbl_80210424[];
extern char lbl_1_data_32EE0[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_32A30[];

void fn_1_228EC4() {
    void* meta = lbl_1_bss_5FC78;
    char* base = lbl_1_data_32A30;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x20, 6);
    u8* f1 = fn_80056674(meta, idx);
    fn_8001F2FC(f1, 1);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_80045A94(f2, 1);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_80045A94(f3, 1);
    u8* f4 = fn_80056674(meta, idx + 4);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_8023ADA8;
    *(u32*)(f4 + 0x40) = 2;
    *(u8*)(f4 + 0x26) = 0;
    u8* f5 = fn_80056674(meta, idx + 5);
    *(u8*)(f5 + 0x26) = 0;
    fn_80056738(meta, base + 0xA4, base + 0xBC, base + 0xD4, idx);
}

void* fn_1_228FE4() {
    ObjFE4* o = (ObjFE4*)__nw__8igObjectFUlP12igMemoryPool(0x58, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_80210424;
        o->m8.ptr = 0;
        o->m28.ptr = 0;
        o->m2C.ptr = 0;
        o->m30.ptr = 0;
        o->m44.ptr = 0;
        o->vt = lbl_1_data_32EE0;
        o->m50.ptr = 0;
        o->m54.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_32EE0;
        if (&o->m54 != 0) {
            o->m54.release();
        }
        if (&o->m50 != 0) {
            o->m50.release();
        }
        if (o != 0) {
            o->vt = lbl_80210424;
            if (&o->m44 != 0) {
                o->m44.release();
            }
            if (&o->m30 != 0) {
                o->m30.release();
            }
            if (&o->m2C != 0) {
                o->m2C.release();
            }
            if (&o->m28 != 0) {
                o->m28.release();
            }
            if (&o->m8 != 0) {
                o->m8.release();
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}

}
