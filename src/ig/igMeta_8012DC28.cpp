// Engine unit .text 0x8012DC28..0x8012DC70: set one bit in the bitmap
// (retail fn_8012DC28, 1 function). Flags: cflags_engine in configure.py (GC/2.7).
//
// Equivalent, not matching: the instruction sequence, scheduling and size
// are identical to retail, but mwcc allocates the mask to r0 and the loaded
// word to r3 (slw r0,r3,r0 / lwzx r3) where retail keeps the mask in r3 and
// loads the word into r0 (slw r3,r3,r0 / lwzx r0). Declaration order,
// operand order, named word-index/bit variables, struct-field access and
// -O4,p/-O3/-O4,s flags were all tried; mwcc canonicalises them to the same
// allocation.

extern "C" void fn_8012DC28(void* self, unsigned index) {
    char* set = *(char**)((char*)self + 0x20);
    unsigned* bits = *(unsigned**)(set + 0x10);
    unsigned wordBits = bits[index >> 5];
    unsigned mask = 1u << (index & 31);
    unsigned word = wordBits | mask;
    int limit = *(int*)(set + 8);
    if (limit == 0) {
        return;
    }
    if ((int)(index >> 5) < 0) {
        return;
    }
    if ((int)(index >> 5) >= limit) {
        return;
    }
    bits[index >> 5] = word;
}
