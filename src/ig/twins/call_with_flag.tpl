//@ reference: fn_80086B10
// Pass an argument and a byte flag of the object to a helper.
#include "main/twins.h"
typedef unsigned char u8;
extern "C" void ${s1}(u32 value, u8 flag);
extern "C" void ${name}(void* self, u32 value) {
    u8 flag = *(u8*)((char*)self + 0xC);
    ${s1}(value, flag);
}
