// REL unit .text 0x211B94..0x211DA8 (fn_1_211B94): meta field setup.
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

struct ObjC74 {
    void* vt;        // +0x00
    u32 pad4;
    Holder m8;       // +0x08
    u32 fC;          // +0x0C
    u8 pad10[0x18 - 0x10];
    u32 f18;         // +0x18
    void* f1C;       // +0x1C (string data)
};


extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D4D0;
extern u32 lbl_80232F98;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern char lbl_1_data_30454[];
extern char lbl_1_data_307F0[];
extern char lbl_1_data_30A50[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_211B94() {
    void* meta = lbl_1_bss_5D4D0;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xB6C, 4);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_80232F98 == 0)
        lbl_80232F98 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_80232F98;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = fn_80056674(meta, idx + 3);
    *(u16*)(f2 + 0x14) = 96;
    fn_80056738(meta, base + 0xBA8, base + 0xBB8, base + 0xBC8, idx);
}

void* fn_1_211C74() {
    ObjC74* o = (ObjC74*)__nw__8igObjectFUlP12igMemoryPool(0x28, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_30454;
        o->m8.ptr = 0;
        o->fC = 0;
        o->vt = lbl_1_data_307F0;
        o->f18 = 0;
        o->f1C = 0;
        o->vt = lbl_1_data_30A50;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_30A50;
        if (o != 0) {
            o->vt = lbl_1_data_307F0;
            if (&o->f1C != 0) {
                char* p = (char*)o->f1C;
                if (p != 0) {
                    u32* h = (u32*)(p - 8);
                    u32 n = h[1] - 1;
                    h[1] = n;
                    if (n == 0) fn_8006BD54((void*)h[0], (void*)h);
                }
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
