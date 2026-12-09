//@ reference: fn_80039C6C
// Bitfield extractor: bits 16..30 of the word at +0x34, shifted to 1..15.
#include "main/twins.h"
extern "C" unsigned ${name}(void* self) {
    return (*(unsigned*)((char*)self + 0x34) << 2) & 0xFFFE;
}
