// REL unit .text 0x6980..0x6ABC (carved from auto/tu_006980).
//
// Boot object setup: creates the object's pool from its owner, registers the
// boot callback on three pool indices, walks the three static keys, calls the
// secondary-vtable slot 0xB4 of every found object and releases the key, then
// allocates a 0x14-byte object from the owner and stores it at 0x5DCC.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_006980.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

// Engine object: vptr at +0, virtual slot n at 8 + 4n.
struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);  // 0x1C
};

struct BootObj {
    VObj* owner;  // 0x00
    void* pool;   // 0x04
};

// Object whose vptr sits at +4: a class with a non-polymorphic base.
#define V(n) virtual void v##n();
struct Base0 {
    u32 field;
};
struct VObj2 : Base0 {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42)
    virtual void target(void* arg);  // 0xB4
};
#undef V

extern "C" {
extern void (*lbl_1_bss_65940)(int, int, int, int);
extern void* lbl_1_bss_5D554;
extern u32 lbl_1_data_1934[3];
extern u32 lbl_1_data_1940;

VObj* fn_1_13B388(VObj* owner);
void fn_1_13BB04(void* pool, int index, void (*callback)(int, int, int, int),
                 int arg);
void* fn_1_13B5B4(void* pool, u32 key);
void fn_1_13B630(void* pool, u32 key);
void fn_1_17A87C(void* pool);
void* fn_1_138C28(void* obj, VObj* owner);
void fn_1_86EC(int a, int b, int c, int d);
void fn_1_8BB8();

void fn_1_6980(BootObj* self) {
    VObj* owner;
    self->pool = fn_1_13B388(self->owner);
    fn_1_13BB04(self->pool, 0, fn_1_86EC, 0);
    fn_1_13BB04(self->pool, 1, fn_1_86EC, 0);
    fn_1_13BB04(self->pool, 2, fn_1_86EC, 0);
    lbl_1_bss_65940 = fn_1_86EC;
    lbl_1_bss_5D554 = (void*)fn_1_8BB8;
    for (u32 i = 0; i < 3; i++) {
        void* obj = fn_1_13B5B4(self->pool, lbl_1_data_1934[i]);
        if (obj != 0) {
            ((VObj2*)obj)->target(&lbl_1_data_1940);
            fn_1_13B630(self->pool, lbl_1_data_1934[i]);
        }
    }
    fn_1_17A87C(self->pool);
    owner = self->owner;
    void* obj;
    if ((obj = owner->alloc(0x14)) != 0)
        obj = fn_1_138C28(obj, owner);
    *(void**)((u8*)self + 0x5DCC) = obj;
}
}
