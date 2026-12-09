//@ reference: fn_8002C47C
// Bitfield extractor: bits 16..28 of the word at +0x34, shifted to 3..15.
#include "main/twins.h"
extern "C" unsigned ${name}(void* self) {
    return (*(unsigned*)((char*)self + 0x34) << 3) & 0xFFF8;
}
