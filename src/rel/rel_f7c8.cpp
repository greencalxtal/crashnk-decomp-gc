// REL unit .text 0xF7C8..0xF804: constructor body of a 0x16-byte object. It
// stores the owner pointer (r4) at +0, sets the vtable pointer at +4 to the
// first table (lbl_1_data_2034) and then to the second (lbl_1_data_2074),
// clears the byte at +8, stores 13 at +0xC, zeroes +0x10 and the byte at +0x14,
// and stores the low byte of the third argument (r5) at +0x15. The vptr store
// of lbl_1_data_2034 is overwritten by the store of lbl_1_data_2074, but retail
// keeps both stores, so both are kept here, in the same order.
//
// r3 (this) is not modified, so the function returns it; fn_1_F710 uses that
// return value (see the declaration in src/rel/rel_f710.cpp).
//
// Names are local placeholders: only offsets and the two table addresses are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;
typedef unsigned char u8;

extern "C" void* lbl_1_data_2034[];
extern "C" void* lbl_1_data_2074[];

struct F7C8Object {
    void* owner;        // 0x00
    void** vtable;      // 0x04
    u8 flag08;          // 0x08
    s32 field0C;        // 0x0C
    s32 field10;        // 0x10
    u8 flag14;          // 0x14
    u8 arg15;           // 0x15
};

extern "C" {
void* fn_1_F7C8(void* self, void* owner, s32 arg) {
    F7C8Object* obj = (F7C8Object*)self;
    obj->owner = owner;
    obj->vtable = lbl_1_data_2034;
    obj->flag08 = 0;
    obj->field0C = 13;
    obj->field10 = 0;
    obj->vtable = lbl_1_data_2074;
    obj->flag14 = 0;
    obj->arg15 = (u8)arg;
    return self;
}
}
