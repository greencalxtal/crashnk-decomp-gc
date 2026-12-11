//@ group: fn_1_20A8C
//@ reference: fn_1_20A8C
// 108 B, 3 copies. Four objects of stride 0x170 starting at +0x168: call
// vtable slot +0x10 with 1 on each, then clear the byte at +0x7200.
#include "rel/twins.h"

extern "C" void ${name}(char* self) {
    for (int i = 0; i < 4; i++) {
        void** obj = (void**)(self + 0x168 + i * 0x170);
        void (*fn)(void*, int) = *(void (**)(void*, int))((char*)*obj + 0x10);
        fn(obj, 1);
    }
    *(u8*)(self + 0x7200) = 0;
}
