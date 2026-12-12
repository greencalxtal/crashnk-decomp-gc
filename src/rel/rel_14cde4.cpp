// REL unit .text 0x14CDE4..0x14CEA4: fn_1_14CDE4 writes 1 to self+0x4C
// and returns 0. fn_1_14CDF4 stores its second argument at self+0x68;
// when that is nonzero it calls the vtable +0x1C method of the object
// whose vptr sits at self+4 with lbl_1_data_1CC18+0x610, then
// fn_1_14CECC(self, 0, 0), fn_1_14CEDC(self, 1, 0, base+0x400) and
// fn_1_14CF20(self, 0, base, 1, 2), and finally returns the result of
// the vtable +0x38 method of the self+0x68 object called on self. When
// the stored pointer is null it returns self unchanged.
typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern char lbl_1_data_1CC18;
void fn_1_14CECC(void* self, int a, int b);
void fn_1_14CEDC(void* self, int a, int b, void* c);
void fn_1_14CF20(void* self, int a, void* b, int c, int d);
}

struct Rel14CDE4Self {
    u8 pad0[0x4C];
    u32 f4C;                // 0x4C
};

struct Rel14CDF4Base {
    void* f0;               // 0x00
};

struct Rel14CDF4Self : Rel14CDF4Base {
    virtual void v0();                 // vtable +0x08
    virtual void v1();                 // vtable +0x0C
    virtual void v2();                 // vtable +0x10
    virtual void v3();                 // vtable +0x14
    virtual void v4();                 // vtable +0x18
    virtual void method1C(void* arg);  // vtable +0x1C
    u8 pad8[0x68 - 8];
    void* f68;                         // 0x68
};

struct Rel14CDF4TailBase {
    void* f0;               // 0x00
};

struct Rel14CDF4Tail : Rel14CDF4TailBase {
    virtual void v0();                 // vtable +0x08
    virtual void v1();                 // vtable +0x0C
    virtual void v2();                 // vtable +0x10
    virtual void v3();                 // vtable +0x14
    virtual void v4();                 // vtable +0x18
    virtual void v5();                 // vtable +0x1C
    virtual void v6();                 // vtable +0x20
    virtual void v7();                 // vtable +0x24
    virtual void v8();                 // vtable +0x28
    virtual void v9();                 // vtable +0x2C
    virtual void v10();                // vtable +0x30
    virtual void v11();                // vtable +0x34
    virtual void* method38(void* arg); // vtable +0x38
};

extern "C" int fn_1_14CDE4(Rel14CDE4Self* self) {
    self->f4C = 1;
    return 0;
}

extern "C" void* fn_1_14CDF4(Rel14CDF4Self* self, void* arg) {
    char* base = &lbl_1_data_1CC18;
    self->f68 = arg;
    if (self->f68 == 0) {
        return self;
    }
    self->method1C(base + 0x610);
    fn_1_14CECC(self, 0, 0);
    fn_1_14CEDC(self, 1, 0, base + 0x400);
    fn_1_14CF20(self, 0, base, 1, 2);
    return ((Rel14CDF4Tail*)self->f68)->method38(self);
}
