// REL unit .text 0x141B4..0x14290: constructor and deleting destructor of a
// class with a vtable at +0, fields at +4/+8/+0x34/+0x38 and ten owned child
// pointers at +0xC..+0x33 (each released through virtual slot 0x1C).
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef short s16;

struct Child {
    void* pad0;  // 0
    struct VT {
        void* v08;
        void* v0C;
        void* v10;
        void* v14;
        void* v18;
    };
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void release();  // vtable slot 0x1C
};

struct Owner {
    void** vtbl;      // 0
    int f04;          // 4
    int f08;          // 8
    Child* kids[10];  // 0xC
    int f34;          // 0x34
    char f38;         // 0x38
};

extern void* lbl_1_data_2250[];
extern "C" void fn_80006E00(void* ptr);

extern "C" void fn_1_141B4(Owner* self) {
    int zero = 0;
    int neg = -1;
    void** vt = lbl_1_data_2250;
    self->vtbl = vt;
    self->f04 = zero;
    self->f08 = neg;
    self->f34 = zero;
    self->f38 = zero;
    int i = zero;
    for (int n = 0; n < 10; n++, i++) {
        self->kids[i] = (Child*)zero;
    }
}

extern "C" Owner* fn_1_141F8(Owner* self, s16 flags) {
    if (self != 0) {
        self->vtbl = lbl_1_data_2250;
        for (int i = 0; i < 10; i++) {
            if (self->kids[i] != 0) {
                self->kids[i]->release();
                self->kids[i] = 0;
            }
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
