// REL unit .text 0x22BCA8..0x22BFC0: meta field setup with a hash
// lookup (fn_1_X0022BCA8), then instantiate a 0x28-byte object
// (fn_1_22BDB0) with nested teardown.
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the base.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);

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

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

struct List {
    u8 pad0[8];
    u32* items;  // 0x08
    s32 count;   // 0x0C
};

static inline s32 findHash(List* list, u32 hash) {
    s32 n = list->count;
    u32* items = list->items;
    for (s32 i = 0; i < n; i++) {
        if (items[i] == hash) {
            return i;
        }
    }
    return -1;
}

struct Obj {
    void* vt;
    u32 pad4;
    void* f8;
    Holder mC;
    Holder m10;
    u8 pad14[0x1C - 0x14];
    Holder m1C;
    Holder m20;
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u32 fn_80056688(void* meta, const char* name);
void* fn_8005A4DC(u32 hash, int flag);
void fn_80069550(void* field, const char* name);
void fn_800565F4(void* meta, s32 idx, void* obj);
u8* fn_80056674(void* meta, s32 idx);
void fn_80045A94(void* field, s32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
RefObj* fn_1_19FE2C(void* slot);
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern void* lbl_1_bss_60948;
extern u8 lbl_1_bss_6094C[];
extern Glob* lbl_802329D0;
extern char lbl_80218990[];
extern char lbl_80218FC0[];
extern char lbl_80219D14[];
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_33378[];
extern char lbl_1_data_33008[];

void fn_1_X0022BCA8() {
    void* meta = lbl_1_bss_60948;
    char* base = lbl_1_data_33008;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xA4, 1);
    u32 hash = fn_80056688(meta, base + 0xC4);
    List* list = *(List**)((char*)meta + 0x28);
    s32 found = findHash(list, hash);
    u8* desc = (u8*)fn_8005A4DC(hash, 1);
    fn_80069550(desc, base + 0xD4);
    *(void**)(desc + 0x1C) = (void*)lbl_1_bss_6094C;
    fn_800565F4(meta, found, desc);
    u8* f0 = fn_80056674(meta, idx);
    fn_80045A94(f0, 2);
    fn_80056738(meta, base + 0xB8, base + 0xBC, base + 0xC0, idx);
}

void* fn_1_22BDB0() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x28, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->vt = lbl_80218990;
        o->m1C.ptr = 0;
        o->vt = lbl_80218FC0;
        o->m20.ptr = 0;
        o->vt = lbl_1_data_33378;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_33378;
        if (o != 0) {
            o->vt = lbl_80218FC0;
            if (&o->m20 != 0) {
                o->m20.release();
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
