//@ reference: fn_80154B30
#include "main/twins.h"
extern "C" void ${name}(void* self) {
    *(unsigned*)((char*)self + 0x30) |= 0x1000;
}
