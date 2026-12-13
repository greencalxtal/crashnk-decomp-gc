// REL unit .text 0x21A0C8..0x21A3C0 (fn_1_21A0C8): meta field setup.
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
    u32 refs;       // +0x04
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

struct Obj188 {
    void* vt;
    u32 pad4;
    void* f8;
    Holder mC;
    Holder m10;
    u8 pad14[0x1C - 0x14];
    Holder m1C;
    u8 pad20[0x3C - 0x20];
    Holder m3C;
};


extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D94C;
extern u32 lbl_80239688;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
RefObj* fn_1_19FE2C(void* slot);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_1_data_30E54[];
extern char lbl_1_data_30DCC[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_30AB8[];

void fn_1_21A0C8() {
    void* meta = lbl_1_bss_5D94C;
    char* base = lbl_1_data_30AB8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x2CC, 2);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_80239688 == 0)
        lbl_80239688 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_80239688;
    fn_80056738(meta, base + 0x2F0, base + 0x2F8, base + 0x300, idx);
}

void* fn_1_21A188() {
    Obj188* o = (Obj188*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->vt = lbl_80218990;
        o->m1C.ptr = 0;
        o->vt = lbl_1_data_30E54;
        o->m3C.ptr = 0;
        o->vt = lbl_1_data_30DCC;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_30DCC;
        if (o != 0) {
            o->vt = lbl_1_data_30E54;
            if (&o->m3C != 0) {
                o->m3C.release();
            }
            if (o != 0) {
                o->vt = lbl_80218990;
                if (&o->m1C != 0) {
                    o->m1C.release();
                }
                if (o != 0) {
                    o->vt = lbl_80219D14;
                    if (&o->m10 != 0) {
                        o->m10.release();
                    }
                    if (&o->mC != 0) {
                        o->mC.release();
                    }
                    if (o != 0) {
                        o->vt = lbl_1_data_1E2F8;
                        if (&o->f8 != 0 && o->f8 != 0) {
                            RefObj* h = (RefObj*)fn_1_19FE2C(&o->f8);
                            u32 n = h->refs - 1;
                            h->refs = n;
                            if (n == 0) fn_8006BD54(h->f0, (void*)h);
                        }
                    }
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}

}
