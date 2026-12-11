//@ group: fn_1_106E88
//@ reference: fn_1_106E88
// 92 B, 3 copies. Twelve-slot pointer sweep: for i in 0..11 load word i + 1 of the
// object (offset +4) and call the release helper on it when it is not null.
#include "rel/twins.h"

extern "C" {
extern void ${s1}(void* p);
}

extern "C" void ${name}(void* self) {
    for (int i = 0; i < 12; i++) {
        void* p = ((void**)self)[i + 1];
        if (p != 0) {
            ${s1}(p);
        }
    }
}
