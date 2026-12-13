// REL unit .text 0x21C4E4..0x21C85C (fn_1_21C4E4): meta field setup.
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

struct Obj5F0 {
    void* vt;
    u32 pad4;
    u32 f8;
    u32 fC;
    u32 f10;
    u8 pad14[0x1C - 0x14];
    u32 f1C;
    u32 f20;
    u32 pad24;
    u32 f28;
    u8 pad2C[0x58 - 0x2C];
    Holder m58;
    Holder m5C;
    Holder m60;
    Holder m64;
    Holder m68;
    Holder m6C;
};


extern "C" {
void fn_8003A1D4(void* field, float value);
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5E4AC;
extern u32 lbl_1_bss_5E568;
extern float lbl_1_rodata_17888;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void* fn_1_21C85C(void* self, short flags);
void* fn_1_21C6D8(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_31E18[];
extern char lbl_1_data_31D84[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_31308[];

void fn_1_21C4E4() {
    void* meta = lbl_1_bss_5E4AC;
    char* base = lbl_1_data_31308;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x24, 8);
    u8* f1 = fn_80056674(meta, idx);
    fn_8003A1D4(f1, lbl_1_rodata_17888);
    u8* f2 = fn_80056674(meta, idx + 2);
    fn_80045A94(f2, 1);
    u8* f3 = fn_80056674(meta, idx + 3);
    *(u32*)(f3 + 0x34) = 2;
    u8* f4 = fn_80056674(meta, idx + 7);
    if (lbl_1_bss_5E568 == 0)
        lbl_1_bss_5E568 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_1_bss_5E568;
    *(u8*)(f4 + 0x34) = 1;
    fn_80056738(meta, base + 0xAC, base + 0xCC, base + 0xEC, idx);
}

void* fn_1_21C5F0() {
    Obj5F0* o = (Obj5F0*)__nw__8igObjectFUlP12igMemoryPool(0x70, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->fC = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_802155B8;
        o->f20 = 0;
        o->vt = lbl_80218628;
        o->f28 = 0;
        o->vt = lbl_1_data_31E18;
        o->vt = lbl_1_data_31D84;
        o->m58.ptr = 0;
        o->m5C.ptr = 0;
        o->m60.ptr = 0;
        o->m64.ptr = 0;
        o->m68.ptr = 0;
        o->m6C.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_21C6D8(o, 1);
    return result;
}

void* fn_1_21C6D8(void* self_, short flags) {
    Obj5F0* self = (Obj5F0*)self_;
    if (self != 0) {
        self->vt = lbl_1_data_31D84;
        if ((char*)self + 0x6C != 0) {
            self->m6C.release();
        }
        if ((char*)self + 0x68 != 0) {
            self->m68.release();
        }
        if ((char*)self + 0x64 != 0) {
            self->m64.release();
        }
        if ((char*)self + 0x60 != 0) {
            self->m60.release();
        }
        if ((char*)self + 0x5C != 0) {
            self->m5C.release();
        }
        if ((char*)self + 0x58 != 0) {
            self->m58.release();
        }
        fn_1_21C85C(self, 0);
        if (flags > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}

}
