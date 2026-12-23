// REL unit .text 0x179630..0x1796B4 (carved from auto/tu_1795ac).
//
// fn_1_179630 releases the member at self+0x4: it destroys it through
// fn_1_17929C, calls virtual slot 9 of the object at member+0x0 with the member, clears
// the member and, for a positive signed 16-bit flag, frees self through
// fn_80006E00. It returns self (the deleting-destructor shape).
//
// The virtual call is made on the pointer at obj+0x0, with obj as its argument
// (retail: lwz r3,0(r31); mr r4,r31; lwz r12,0(r3); lwz r12,0x2C(r12); bctrl).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct PoolObj;

struct VTable {             // object at PoolObj+0x0, itself polymorphic
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(PoolObj* obj);
};

struct PoolObj {
    VTable* vtable;             // 0x00
    unsigned char pad04[8];     // 0x04
    u32* field0C;               // 0x0C
};

struct Reader {
    unsigned char pad00[4];     // 0x00
    PoolObj* field04;           // 0x04
};

extern "C" {
void fn_1_17929C(void* self, int count);
void fn_80006E00(void* p);

void* fn_1_179630(Reader* self, int flags) {
    if (self != 0) {
        PoolObj* obj = self->field04;
        if (obj != 0) {
            fn_1_17929C(obj, -1);
            obj->vtable->v2C(obj);
        }
        self->field04 = 0;
        if ((short)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
} // extern "C"
