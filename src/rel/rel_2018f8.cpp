// REL unit .text 0x2018F8..0x2019D4: instantiate function of vvExpSparksGen2:
// constructs an object, reads the word at the engine offset (+0x390) and
// destroys it again.
typedef unsigned long u32;

struct Global {
    char pad0[0x390];
    u32 offset;    // 0x390
};

struct SparksGen2 {
    void* vt;
    u32 rc;
    void* f8;
    void* fC;
    void* f10;
    u32 pad14[2];
    void* f1C;
    void* f20;
    u32 pad24;
    void* f28;
    u32 pad2C[3];
    void* f38;
    u32 pad3C;
    void* f40;
    void* f44;
    u32 pad48[(0xAC - 0x48) / 4];
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void* fn_1_2019D4(void* self, short flag);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_2C418[];
extern char lbl_1_data_2D6B8[];
extern Global* lbl_802329D0;

u32 fn_1_2018F8() {
    SparksGen2* o = (SparksGen2*)__nw__8igObjectFUlP12igMemoryPool(sizeof(SparksGen2), 0);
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
        o->vt = lbl_1_data_2C418;
        o->f38 = 0;
        o->f40 = 0;
        o->f44 = 0;
        o->vt = lbl_1_data_2D6B8;
    }
    u32 result = *(u32*)((char*)o + lbl_802329D0->offset);
    fn_1_2019D4(o, 1);
    return result;
}
}
