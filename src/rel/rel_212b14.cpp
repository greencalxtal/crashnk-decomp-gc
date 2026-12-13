// REL unit .text 0x212B14..0x212DFC: instantiate a 0x411C-byte object
// (fn_1_212B14) and its destructor (fn_1_212BB8): vtable chain while
// clearing +8/+0xC..+0x24/+0x34/+0x38, meta-driven result word, tail
// destructor call; destructor releases the holders in reverse order
// under nested vtable stores and deletes when flags > 0.

typedef unsigned char u8;
typedef unsigned int u32;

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

struct Obj {
    void* vt;        // +0x00
    u32 pad4;
    u32 f8;          // +0x08
    Holder mC;       // +0x0C
    Holder m10;      // +0x10
    Holder m14;      // +0x14
    Holder m18;      // +0x18
    Holder m1C;      // +0x1C
    Holder m20;      // +0x20
    Holder m24;      // +0x24
    u8 pad28[0x34 - 0x28];
    Holder m34;      // +0x34
    Holder m38;      // +0x38
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
extern char lbl_1_data_3070C[];
extern char lbl_1_data_308E4[];
extern void* lbl_802329D0;
void* fn_1_212BB8(void* self, int flags);

void* fn_1_212B14() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x411C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_3070C;
        o->f8 = 0;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->m14.ptr = 0;
        o->m18.ptr = 0;
        o->m1C.ptr = 0;
        o->m20.ptr = 0;
        o->m24.ptr = 0;
        o->vt = lbl_1_data_308E4;
        o->m34.ptr = 0;
        o->m38.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_212BB8(o, 1);
    return result;
}

void* fn_1_212BB8(void* self_, int flags) {
    int fl = flags;
    Obj* self = (Obj*)self_;
    if (self != 0) {
        self->vt = lbl_1_data_308E4;
        if (&self->m38 != 0) {
            self->m38.release();
        }
        if (&self->m34 != 0) {
            self->m34.release();
        }
        if (self != 0) {
            self->vt = lbl_1_data_3070C;
            if (&self->m24 != 0) {
                self->m24.release();
            }
            if (&self->m20 != 0) {
                self->m20.release();
            }
            if (&self->m1C != 0) {
                self->m1C.release();
            }
            if (&self->m18 != 0) {
                self->m18.release();
            }
            if (&self->m14 != 0) {
                self->m14.release();
            }
            if (&self->m10 != 0) {
                self->m10.release();
            }
            if (&self->mC != 0) {
                self->mC.release();
            }
        }
        if ((short)fl > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
}
