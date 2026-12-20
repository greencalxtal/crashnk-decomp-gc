//@ reference: fn_1_9D08
// copies the word at +4 to +0xC, then the word at +8 to +4.
#include "rel/twins.h"
extern "C" void ${name}(void* arg0) {
    *(s32*)((char*)arg0 + 0xC) = *(s32*)((char*)arg0 + 0x4);
    *(s32*)((char*)arg0 + 0x4) = *(s32*)((char*)arg0 + 0x8);
}
