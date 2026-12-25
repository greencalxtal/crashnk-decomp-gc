// REL unit .text 0x680CC..0x68BB4 (auto/tu_0680cc): singleton manager
// constructor (fn_1_680CC) and destructor (fn_1_685CC).
//
// The constructor stores the engine allocator in two fields, builds the
// container at +0x1F90 and lazily creates sixteen singleton objects: for each
// global slot, when it is null, allocate 8 bytes through allocator vtable
// +0x1C and run the slot's constructor. The destructor tears the same
// sixteen slots down in the same order (vtable +0x8 with -1, then the
// object's +4 back-pointer gets vtable +0x2C with the object), destroys the
// container and deletes the manager when the caller's 16-bit argument is
// positive.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_0680cc.s; every call's
// arguments were traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Vtbl {
    void* slots[16];
};

struct Obj {
    Vtbl* vt;    // 0x0
    Obj* field4; // 0x4 back-pointer to the manager/allocator
};

struct Manager {
    void* field0;   // 0x0
    Obj* field4;    // 0x4 allocator (also stored at +0)
    int field8;     // 0x8
    u8 pad0C[0x1F80];  // 0xC..0x1F8C
    void* field1F8C;  // 0x1F8C
    u8 container[0x100];  // 0x1F90, opaque engine container
};

extern "C" {
extern void* lbl_1_bss_1A190;
extern void* lbl_1_bss_19DC8;
extern void* lbl_1_bss_17C48;
extern void* lbl_1_bss_19A18;
extern void* lbl_1_bss_19668;
extern void* lbl_1_bss_1A540;
extern void* lbl_1_bss_1A8F0;
extern void* lbl_1_bss_1ACA0;
extern void* lbl_1_bss_1B050;
extern void* lbl_1_bss_192A8;
extern void* lbl_1_bss_18EB8;
extern void* lbl_1_bss_1B400;
extern void* lbl_1_bss_183A8;
extern void* lbl_1_bss_18758;
extern void* lbl_1_bss_17FF8;
extern void* lbl_1_bss_18B08;

void fn_80007024(void* self, void* a, void* b, int size, int count);
void fn_80006FAC(void* self, void* dtor, int size, int count);
void fn_80006E00(void* self);
void fn_1_69124(void* self);

void* fn_1_738C0(void* obj, void* alloc);
void* fn_1_72178(void* obj, void* alloc);
void* fn_1_6C80C(void* obj, void* alloc);
void* fn_1_71794(void* obj, void* alloc);
void* fn_1_713A8(void* obj, void* alloc);
void* fn_1_73FC8(void* obj, void* alloc);
void* fn_1_742B8(void* obj, void* alloc);
void* fn_1_74660(void* obj, void* alloc);
void* fn_1_74A9C(void* obj, void* alloc);
void* fn_1_6EF7C(void* obj, void* alloc);
void* fn_1_6EB14(void* obj, void* alloc);
void* fn_1_74DE8(void* obj, void* alloc);
void* fn_1_6DB44(void* obj, void* alloc);
void* fn_1_6DE0C(void* obj, void* alloc);
void* fn_1_6D694(void* obj, void* alloc);
void* fn_1_6E5C8(void* obj, void* alloc);

void fn_1_6BCA4();
void fn_1_6BD00();
}

// Allocate 8 bytes through allocator vtable slot 0x1C.
static void* alloc8(Obj* alloc) {
    typedef void* (*Fn)(Obj*, int);
    return ((Fn)alloc->vt->slots[7])(alloc, 8);
}

// Lazily create one singleton: allocate, construct, publish.
#define CREATE(slot, ctor)                     \
    do {                                       \
        Obj* alloc = self->field4;             \
        if (slot == 0) {                       \
            void* obj = alloc8(alloc);         \
            if (obj) obj = ctor(obj, alloc);   \
            slot = obj;                        \
        }                                      \
    } while (0)

// Tear one singleton down: vtable +0x8(-1), then the +4 object gets vtable
// +0x2C with the singleton, then the slot is cleared.
#define DESTROY(slot)                                              \
    do {                                                           \
        if (slot) {                                                \
            Obj* obj = (Obj*)slot;                                 \
            Obj* inner = obj->field4;                               \
            ((void (*)(Obj*, int))obj->vt->slots[2])(obj, -1);      \
            ((void (*)(Obj*, void*))inner->vt->slots[11])(inner, obj); \
            slot = 0;                                              \
        }                                                          \
    } while (0)

extern "C" {

extern "C" void* memset(void* dst, int c, unsigned long n);

void* fn_1_680CC(Manager* self, Obj* alloc) {
    self->field0 = alloc;
    self->field1F8C = 0;
    fn_80007024(self->container, (void*)fn_1_6BCA4, (void*)fn_1_6BD00, 0x48, 0x100);
    self->field4 = alloc;
    self->field8 = 0;
    memset(self->pad0C, 0, 0x1F80);

    CREATE(lbl_1_bss_1A190, fn_1_738C0);
    CREATE(lbl_1_bss_19DC8, fn_1_72178);
    CREATE(lbl_1_bss_17C48, fn_1_6C80C);
    CREATE(lbl_1_bss_19A18, fn_1_71794);
    CREATE(lbl_1_bss_19668, fn_1_713A8);
    CREATE(lbl_1_bss_1A540, fn_1_73FC8);
    CREATE(lbl_1_bss_1A8F0, fn_1_742B8);
    CREATE(lbl_1_bss_1ACA0, fn_1_74660);
    CREATE(lbl_1_bss_1B050, fn_1_74A9C);
    CREATE(lbl_1_bss_192A8, fn_1_6EF7C);
    CREATE(lbl_1_bss_18EB8, fn_1_6EB14);
    CREATE(lbl_1_bss_1B400, fn_1_74DE8);
    CREATE(lbl_1_bss_183A8, fn_1_6DB44);
    CREATE(lbl_1_bss_18758, fn_1_6DE0C);
    CREATE(lbl_1_bss_17FF8, fn_1_6D694);
    CREATE(lbl_1_bss_18B08, fn_1_6E5C8);

    return self;
}

void* fn_1_685CC(Manager* self, int arg) {
    if (self) {
        fn_1_69124(self);

        DESTROY(lbl_1_bss_1A190);
        DESTROY(lbl_1_bss_19DC8);
        DESTROY(lbl_1_bss_17C48);
        DESTROY(lbl_1_bss_19A18);
        DESTROY(lbl_1_bss_19668);
        DESTROY(lbl_1_bss_1A540);
        DESTROY(lbl_1_bss_1A8F0);
        DESTROY(lbl_1_bss_1ACA0);
        DESTROY(lbl_1_bss_1B050);
        DESTROY(lbl_1_bss_192A8);
        DESTROY(lbl_1_bss_18EB8);
        DESTROY(lbl_1_bss_1B400);
        DESTROY(lbl_1_bss_183A8);
        DESTROY(lbl_1_bss_18758);
        DESTROY(lbl_1_bss_17FF8);
        DESTROY(lbl_1_bss_18B08);

        fn_80006FAC(self->container, (void*)fn_1_6BD00, 0x48, 0x100);
        if ((short)arg > 0) fn_80006E00(self);
    }
    return self;
}

}
