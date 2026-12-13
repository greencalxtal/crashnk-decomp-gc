// REL unit .text 0x221EF0..0x222110: instantiate a 0xA0-byte object
// with a 4-element array at +0x80 (fn_1_221EF0) and its destructor
// (fn_1_221FEC), which chains to fn_1_221220.

typedef unsigned char u8;
typedef unsigned int u32;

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

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern void* lbl_802329D0;
}

struct Obj {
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
    u8 pad2C[0x5C - 0x2C];
    u32 f5C;
    u8 pad60[0x68 - 0x60];
    u32 f68;
    u8 pad6C[0x78 - 0x6C];
    u32 f78;
    u32 pad7C;
    u32 arr80[4];
};

extern "C" {
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int size, int count);
void* fn_1_221220(void* self, int flags);
void* fn_1_221FEC(void* self, short flags);
void fn_1_2220DC();
void fn_1_222068();
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_32454[];
extern char lbl_1_data_326E0[];
}

extern "C" void* fn_1_221EF0() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0xA0, 0);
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
        o->vt = lbl_1_data_32454;
        o->f5C = 0;
        o->f68 = 0;
        o->f78 = 0;
        o->vt = lbl_1_data_326E0;
        fn_80007024((char*)o + 0x80, (void*)fn_1_2220DC, (void*)fn_1_222068, 4, 4);
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_221FEC(o, 1);
    return result;
}

extern "C" void* fn_1_221FEC(void* self_, short flags) {
    Obj* self = (Obj*)self_;
    if (self != 0) {
        self->vt = lbl_1_data_326E0;
        fn_80006FAC((char*)self + 0x80, (void*)fn_1_222068, 4, 4);
        fn_1_221220(self, 0);
        if (flags > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
