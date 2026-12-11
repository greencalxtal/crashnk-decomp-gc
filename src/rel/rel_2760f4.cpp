// REL unit .text 0x2760F4..0x276108.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): clear the three words of a
// small object (two pointers and a count) at +0/+4/+8.

typedef unsigned int u32;

extern "C" void fn_1_2760F4(void* self) {
    *(u32*)((char*)self + 0) = 0;
    *(u32*)((char*)self + 4) = 0;
    *(u32*)((char*)self + 8) = 0;
}
