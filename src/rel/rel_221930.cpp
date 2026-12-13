// REL unit .text 0x221930..0x221AD8: instantiate a 0x94-byte object
// (fn_1_221930) and its destructor (fn_1_221A14).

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
    u8 pad2C[0x38 - 0x2C];
    u32 f38;
    u32 pad3C;
    u32 f40;
    u32 f44;
    u8 pad48[0x84 - 0x48];
    Holder m84;
    u8 pad88[0x90 - 0x88];
    Holder m90;
};

extern "C" {
void* fn_1_1F72B8(void* self, int flags);
void* fn_1_221A14(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_2C418[];
extern char lbl_1_data_324F8[];
}

extern "C" void* fn_1_221930() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x94, 0);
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
        o->vt = lbl_1_data_324F8;
        o->m84.ptr = 0;
        o->m90.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_221A14(o, 1);
    return result;
}

extern "C" void* fn_1_221A14(void* self_, short flags) {
    Obj* self = (Obj*)self_;
    if (self != 0) {
        self->vt = lbl_1_data_324F8;
        if (&self->m90 != 0) {
            self->m90.release();
        }
        if (&self->m84 != 0) {
            self->m84.release();
        }
        fn_1_1F72B8(self, 0);
        if (flags > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
