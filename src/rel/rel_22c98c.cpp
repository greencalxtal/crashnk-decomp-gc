// REL unit .text 0x22C98C..0x22CC40 (fn_1_X0022C98C): meta field setup.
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

struct ObjAAC {
    void* vt;
    u32 pad4;
    void* f8;
    u8 padC[0x14 - 0xC];
    Holder m14;
    Holder m18;
    Holder m1C;
};


extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_60964;
extern u32 lbl_80233B00;
extern u32 lbl_80239528;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern char lbl_1_data_1E2F8[];
extern char lbl_801F7788[];
extern char lbl_1_data_3322C[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_33008[];

void fn_1_X0022C98C() {
    void* meta = lbl_1_bss_60964;
    char* base = lbl_1_data_33008;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x124, 4);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_80239528 == 0)
        lbl_80239528 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_80239528;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = fn_80056674(meta, idx + 1);
    if (lbl_80233B00 == 0)
        lbl_80233B00 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80233B00;
    *(u8*)(f2 + 0x34) = 1;
    fn_80056738(meta, base + 0x17C, base + 0x18C, base + 0x19C, idx);
}

void* fn_1_22CAAC() {
    ObjAAC* o = (ObjAAC*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_801F7788;
        o->vt = lbl_1_data_3322C;
        o->m14.ptr = 0;
        o->m18.ptr = 0;
        o->m1C.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_3322C;
        if (&o->m1C != 0) {
            o->m1C.release();
        }
        if (&o->m18 != 0) {
            o->m18.release();
        }
        if (&o->m14 != 0) {
            o->m14.release();
        }
        if (o != 0) {
            o->vt = lbl_801F7788;
            if (o != 0) {
                o->vt = lbl_1_data_1E2F8;
                if (&o->f8 != 0) {
                    char* p = (char*)o->f8;
                    if (p != 0) {
                        u32* h = (u32*)(p - 8);
                        u32 n = h[1] - 1;
                        h[1] = n;
                        if (n == 0) fn_8006BD54((void*)h[0], (void*)h);
                    }
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}

}
