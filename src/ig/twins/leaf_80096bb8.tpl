//@ reference: fn_80096BB8
#include "main/twins.h"
extern "C" void ${name}(void* self) {
    *(unsigned short*)((char*)self + 0xA) = *(unsigned*)((char*)self + 0x4C);
}
