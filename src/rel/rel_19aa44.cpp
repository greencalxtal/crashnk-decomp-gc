// REL unit .text 0x19AA44..0x19AC40 (fn_1_19AA44): igObject destructor.
// Sets the vtable to lbl_1_data_25AD4, destroys the array sub-objects at
// +0x7C (through fn_1_19AC40) and +0x6C (through fn_1_3B9B0) with
// fn_80006FAC, releases the refcounted members at +0x68/+0x34/+0x30, walks
// the vtable chain down through lbl_1_data_24584 and lbl_8021FB28
// releasing +0x1C/+0x14/+0x10/+0xC, frees through __dl__8igObjectFPv when
// the short flag is positive, and returns this. Counterpart instantiated
// by fn_1_19AF84, which calls this with flag 1.
//
// EQUIVALENT: same calls, vtable stores and releases; register
// allocation differs from retail (cf. equiv_1888b0).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_80006FAC(void* ptr, void* fn, int size, int count);
void fn_1_19AC40();
void fn_1_3B9B0();
extern char lbl_1_data_25AD4;
extern char lbl_1_data_24584;
extern char lbl_8021FB28;
}

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* r = ptr;
        if (r != 0) {
            r->refs = r->refs - 1;
            if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
        }
    }
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[8];
    Holder fC;
    Holder f10;
    Holder f14;
    u8 pad18[4];
    Holder f1C;
    u8 pad20[0x10];
    Holder f30;
    Holder f34;
    u8 pad38[0x30];
    Holder f68;
};

extern "C" void* fn_1_19AA44(void* self, short flag) {
    short f = flag;
    Obj* o = (Obj*)self;
    if (o != 0) {
        o->vt = &lbl_1_data_25AD4;
        fn_80006FAC((char*)o + 0x7C, (void*)fn_1_19AC40, 4, 4);
        fn_80006FAC((char*)o + 0x6C, (void*)fn_1_3B9B0, 4, 4);
        if (&o->f68 != 0) {
            o->f68.release();
        }
        if (&o->f34 != 0) {
            o->f34.release();
        }
        if (&o->f30 != 0) {
            o->f30.release();
        }
        if (o != 0) {
            o->vt = &lbl_1_data_24584;
            if (o != 0) {
                o->vt = &lbl_8021FB28;
                if (&o->f1C != 0) {
                    o->f1C.release();
                }
                if (&o->f14 != 0) {
                    o->f14.release();
                }
                if (&o->f10 != 0) {
                    o->f10.release();
                }
                if (&o->fC != 0) {
                    o->fC.release();
                }
            }
        }
        if (f > 0) {
            __dl__8igObjectFPv(o);
        }
    }
    return o;
}
