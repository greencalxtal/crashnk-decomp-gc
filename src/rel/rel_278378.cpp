// REL unit .text 0x278378..0x278398.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): initialise a small range
// object: two cleared words at +0/+4, the byte from the argument at +8, and
// the pointer to its own +4 at +0xC.

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" void fn_1_278378(void* self, u8* src) {
    *(u32*)((char*)self + 0) = 0;
    *(u32*)((char*)self + 4) = 0;
    *(u8*)((char*)self + 8) = *src;
    *(void**)((char*)self + 0xC) = (char*)self + 4;
}
