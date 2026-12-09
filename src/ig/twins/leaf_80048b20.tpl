//@ reference: fn_80048B20
#include "main/twins.h"
typedef unsigned long long u64; extern "C" u64 ${name}(void* s) { return *(u64*)((char*)s + 0x30) - *(u64*)((char*)s + 0x18); }
