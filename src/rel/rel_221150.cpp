// REL unit .text 0x221150..0x221494: instantiate a 0x80-byte object
// (fn_1_221150) and its destructor (fn_1_221220).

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
    void* f8;
    Holder mC;
    Holder m10;
    u8 pad14[0x1C - 0x14];
    Holder m1C;
    Holder m20;
    u32 pad24;
    Holder m28;
    u8 pad2C[0x5C - 0x2C];
    Holder m5C;
    u8 pad60[0x68 - 0x60];
    Holder m68;
    u8 pad6C[0x78 - 0x6C];
    Holder m78;
};

extern "C" {
RefObj* fn_1_19FE2C(void* slot);
void* fn_1_221220(void* self, int flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_32454[];
}

extern "C" void* fn_1_221150() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x80, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->vt = lbl_80218990;
        o->m1C.ptr = 0;
        o->vt = lbl_802155B8;
        o->m20.ptr = 0;
        o->vt = lbl_80218628;
        o->m28.ptr = 0;
        o->vt = lbl_1_data_32454;
        o->m5C.ptr = 0;
        o->m68.ptr = 0;
        o->m78.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_221220(o, 1);
    return result;
}

extern "C" void* fn_1_221220(void* self_, int flags) {
    Obj* self = (Obj*)self_;
    if (self != 0) {
        self->vt = lbl_1_data_32454;
        if (&self->m78 != 0) {
            self->m78.release();
        }
        if (&self->m68 != 0) {
            self->m68.release();
        }
        if (&self->m5C != 0) {
            self->m5C.release();
        }
        if (self != 0) {
            self->vt = lbl_80218628;
            if (&self->m28 != 0) {
                self->m28.release();
            }
            if (self != 0) {
                self->vt = lbl_802155B8;
                if (&self->m20 != 0) {
                    self->m20.release();
                }
                if (self != 0) {
                    self->vt = lbl_80218990;
                    if (&self->m1C != 0) {
                        self->m1C.release();
                    }
                    if (self != 0) {
                        self->vt = lbl_80219D14;
                        if (&self->m10 != 0) {
                            self->m10.release();
                        }
                        if (&self->mC != 0) {
                            self->mC.release();
                        }
                        if (self != 0) {
                            self->vt = lbl_1_data_1E2F8;
                            if (&self->f8 != 0 && self->f8 != 0) {
                                RefObj* h = (RefObj*)fn_1_19FE2C(&self->f8);
                                u32 n = h->refs - 1;
                                h->refs = n;
                                if (n == 0) fn_8006BD54(h->f0, (void*)h);
                            }
                        }
                    }
                }
            }
        }
        if ((short)flags > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
