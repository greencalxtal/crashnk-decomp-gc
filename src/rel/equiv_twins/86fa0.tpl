//@ group: fn_1_86FA0
//@ reference: fn_1_86FA0
// 136 B, 2 copies. Accessor dispatcher: selector 0 forwards the two out
// pointers to ${s1} on the +0xC object, selector 1 returns the +0x4C address
// and the 0x28C8 length, selector 2 and everything else return 0. The +0x1C
// byte is cleared on every path after the switch.
#include "rel/twins.h"

extern "C" {
int ${s1}(void* obj, int* out1, int* out2);
}

struct Eq86FA0 {
    char pad0[0xC];
    void* obj;   // 0x0C
    char pad1[0x1C - 0x10];
    u8 f1C;      // 0x1C
};

extern "C" int ${name}(Eq86FA0* self, int sel, int* out1, int* out2) {
    int ret = 0;
    switch (sel) {
    case 0:
        ret = ${s1}(self->obj, out1, out2);
        break;
    case 1:
        *out1 = (int)((char*)self + 0x4C);
        *out2 = 0x28C8;
        ret = 1;
        break;
    case 2:
        break;
    }
    self->f1C = 0;
    return ret;
}
