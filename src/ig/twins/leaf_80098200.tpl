//@ reference: fn_80098200
#include "main/twins.h"
extern "C" void ${name}(void* self) { *(unsigned short*)((char*)self + 0xA) = *(int*)((char*)self + 0x10); }
