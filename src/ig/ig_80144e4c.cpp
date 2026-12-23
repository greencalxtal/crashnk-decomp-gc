// Engine unit .text 0x80144E4C..0x80144F64 (fn_80144E4C, 1 function): takes the
// component-wise maximum of the child boxes (fn_80144B58), stores it on self and on
// its node at +0x08, then sends a message to the node.
#include "ig/ig_twins.h"

extern "C" float lbl_801E7F7C;
extern "C" igU32 lbl_80242728;
extern "C" void fn_80144B58(float* out, char* p);
extern "C" void fn_8014F1B4(void* node, struct Msg3* msg);

struct Msg3 {
    igS32 kind;
    igS32 zero;
    igU32 value;
};

extern "C" void fn_80144E4C(char* self) {
    float f31 = lbl_801E7F7C;
    float f30 = f31;
    float f29 = f31;
    for (igS32 i = 0; i < *(igS32*)(*(char**)(self + 0x28) + 0x08); ++i) {
        char** items = *(char***)(*(char**)(self + 0x28) + 0x10);
        float t[3];
        fn_80144B58(t, items[i]);
        if (f31 < t[0]) f31 = t[0];
        if (f30 < t[1]) f30 = t[1];
        if (f29 < t[2]) f29 = t[2];
    }
    *(float*)(self + 0x10) = f31;
    *(float*)(self + 0x14) = f30;
    *(float*)(self + 0x18) = f29;
    char* node = *(char**)(self + 0x08);
    *(float*)(node + 0x10) = f31;
    *(float*)(node + 0x14) = f30;
    *(float*)(node + 0x18) = f29;

    Msg3 msg;
    msg.kind = 2;
    msg.zero = 0;
    msg.value = lbl_80242728;
    fn_8014F1B4(node, &msg);
}
