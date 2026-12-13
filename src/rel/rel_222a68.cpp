// REL unit .text 0x222A68..0x222C1C: instantiate a 0x4C-byte object
// (fn_1_222A68) and its destructor (fn_1_222B30).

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
    u32 f24;
    u32 pad28;
    u32 f2C;
    u32 f30;
    u8 pad34[0x44 - 0x34];
    Holder m44;
    Holder m48;
};

extern "C" {
void* fn_1_17C9DC(void* self, int flags);
void* fn_1_222B30(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_1_data_200C8[];
extern char lbl_1_data_325B4[];
}

extern "C" void* fn_1_222A68() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x4C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->fC = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_1_data_200C8;
        o->f20 = 0;
        o->f24 = 0;
        o->f2C = 0;
        o->f30 = 0;
        o->vt = lbl_1_data_325B4;
        o->m44.ptr = 0;
        o->m48.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_222B30(o, 1);
    return result;
}

extern "C" void* fn_1_222B30(void* self_, short flags) {
    Obj* self = (Obj*)self_;
    if (self != 0) {
        self->vt = lbl_1_data_325B4;
        if (&self->m48 != 0) {
            self->m48.release();
        }
        if (&self->m44 != 0) {
            self->m44.release();
        }
        fn_1_17C9DC(self, 0);
        if (flags > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
