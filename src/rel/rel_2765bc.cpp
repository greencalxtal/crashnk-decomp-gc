// REL unit .text 0x2765BC..0x2765D0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): clear the three words of a
// small object (two pointers and a count) at +0/+4/+8. Same shape as
// fn_1_2760F4 in another TU.

typedef unsigned int u32;

extern "C" void fn_1_2765BC(void* self) {
    *(u32*)((char*)self + 0) = 0;
    *(u32*)((char*)self + 4) = 0;
    *(u32*)((char*)self + 8) = 0;
}
