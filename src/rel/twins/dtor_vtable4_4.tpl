//@ reference: fn_1_2C164
// deleting destructor of a class four levels deep: vtable pointer at +4,
// each base destructor inlined and resetting the vtable
#include "rel/twins.h"
extern "C" void* ${s1}[];
extern "C" void* lbl_1_data_12588[];
extern "C" void* lbl_1_data_1E1B0[];
extern "C" void* lbl_1_data_1D70[];
extern "C" void fn_80006E00(void* ptr);
static inline void ${name}_base3(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1D70;
    }
}
static inline void ${name}_base2(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_1E1B0;
        ${name}_base3(self);
    }
}
static inline void ${name}_base1(void* self) {
    if (self != 0) {
        ((void**)self)[1] = lbl_1_data_12588;
        ${name}_base2(self);
    }
}
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[1] = ${s1};
        ${name}_base1(self);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
