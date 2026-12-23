// REL unit .text 0x1CE494..0x1CE52C (from tu_1ce494).
//
// fn_1_1CE494(self): count = self+0x1C ? *(self+0x1C+8) : 0;
//   for i = count-1 down to 0: fn_8011302C(&sp8, self, i); release sp8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

extern "C" {
void fn_800590E4(void* p);
void fn_8011302C(void** a, void* b, s32 c);
}

struct RefLocal {
    RefObj* p;  // 0x00
};

extern "C" void fn_1_1CE494(void* self) {
    void* sub = *(void**)((char*)self + 0x1C);
    s32 count = (sub != 0) ? *(s32*)((char*)sub + 8) : 0;
    s32 i;
    RefLocal local;

    for (i = count - 1; i >= 0; i--) {
        fn_8011302C((void**)&local, self, i);
        if (local.p != 0) {
            local.p->refs = local.p->refs - 1;
            if ((local.p->refs & 0x7FFFFF) == 0) {
                fn_800590E4(local.p);
            }
        }
    }
}
