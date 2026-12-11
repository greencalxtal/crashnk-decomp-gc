//@ group: fn_1_7D304
//@ reference: fn_1_7D304
// 116 B, 6 copies. One-shot registration: loads the global object at
// lbl_1_bss_E78, asks fn_1_7DC78 for the key, calls the 9-argument registrar
// with the remaining arguments zero (the 9th is homed at 8(r1)) and sets the
// ready byte at +8.
#include "rel/twins.h"

struct Eq7D304Self {
    u8 pad0[8];
    u8 f8;          // 0x08
};

extern "C" {
extern void* ${s1};
extern u32 ${s2}();
extern void ${s3}(void* g, u32 key, void* arg, int a4, int a5, int a6,
                  int a7, int a8, int a9);
}

extern "C" void ${name}(Eq7D304Self* self, void* arg) {
    void* g = ${s1};
    u32 key = ${s2}();
    ${s3}(g, key, arg, 0, 0, 0, 0, 0, 0);
    self->f8 = 1;
}
