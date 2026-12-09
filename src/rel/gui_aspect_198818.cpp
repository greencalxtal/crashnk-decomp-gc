// REL unit .text 0x198818..0x19889C: releases a reference-counted pointer
// obtained from a node and hands a new one to it. Names are placeholders:
// only offsets, symbols and callees are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct TwinRefObj {
    u32 vtable;   // 0x00
    s32 refs;     // 0x04
};

struct Node {
    unsigned char pad0[0x28];
    void* field28;   // 0x28
};

extern "C" void fn_800590E4(TwinRefObj* o);

struct TwinRef {
    TwinRefObj* ptr;   // 0x00
    void release() {
        if (ptr != 0) {
            ptr->refs--;
            if ((ptr->refs & 0x7FFFFF) == 0) {
                fn_800590E4(ptr);
            }
        }
    }
};

extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_8011302C(TwinRef* out, void* a, int b);

extern "C" void fn_1_198818(Node* self, TwinRefObj* p) {
    TwinRef local;
    fn_8011302C(&local, self->field28, 0);
    local.release();
    if (p != 0) {
        fn_80112E94(self->field28, p);
    }
}
