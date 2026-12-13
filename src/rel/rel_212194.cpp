// REL unit .text 0x212194..0x2123C8 (fn_1_212194): meta field setup.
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

struct Obj25C {
    void* vt;
    u32 pad4;
    Holder m8;
    u32 fC;
    u8 pad10[0x18 - 0x10];
    u32 f18;
    u8 pad1C[0x48 - 0x1C];
    Holder m48;
    u8 pad4C[0x54 - 0x4C];
    Holder m54;
};


extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_5D4EC;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
extern char lbl_1_data_30454[];
extern char lbl_1_data_2FFEC[];
extern char lbl_1_data_309F0[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_212194() {
    void* meta = lbl_1_bss_5D4EC;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xC0C, 7);
    u8* f1 = fn_80056674(meta, idx + 2);
    *(u16*)(f1 + 0x14) = 16;
    u8* f2 = fn_80056674(meta, idx + 3);
    *(u16*)(f2 + 0x14) = 40;
    u8* f3 = fn_80056674(meta, idx + 4);
    *(u16*)(f3 + 0x14) = 14;
    u8* f4 = fn_80056674(meta, idx + 5);
    *(u16*)(f4 + 0x14) = 6;
    fn_80056738(meta, base + 0xC7C, base + 0xC98, base + 0xCB4, idx);
}

void* fn_1_21225C() {
    Obj25C* o = (Obj25C*)__nw__8igObjectFUlP12igMemoryPool(0x58, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_30454;
        o->m8.ptr = 0;
        o->fC = 0;
        o->vt = lbl_1_data_2FFEC;
        o->f18 = 0;
        o->m48.ptr = 0;
        o->vt = lbl_1_data_309F0;
        o->m54.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_309F0;
        if (&o->m54 != 0) {
            o->m54.release();
        }
        if (o != 0) {
            o->vt = lbl_1_data_2FFEC;
            if (&o->m48 != 0) {
                o->m48.release();
            }
            if (o != 0) {
                o->vt = lbl_1_data_30454;
                if (&o->m8 != 0) {
                    o->m8.release();
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}

}
