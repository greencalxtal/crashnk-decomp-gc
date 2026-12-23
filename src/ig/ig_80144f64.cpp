// Engine unit .text 0x80144F64..0x80145038 (fn_80144F64, 1 function): walks the list
// at self+0x28 backwards, releasing each TwinRef from fn_8011302C, then copies the
// constant box lbl_80239B10 into the node and sends a message to it.
#include "ig/ig_twins.h"

extern "C" float lbl_80239B10[];
extern "C" igU32 lbl_80242728;
extern "C" void fn_8011302C(void** out, void* a, igS32 b);
extern "C" void fn_8014F1B4(void* node, struct Msg3* msg);

struct Msg3 {
    igS32 kind;
    igS32 zero;
    igU32 value;
};

static void ig_unref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4((igObject*)p);
    }
}

extern "C" void fn_80144F64(char* self) {
    for (igS32 i = *(igS32*)(*(char**)(self + 0x28) + 0x08) - 1; i >= 0; --i) {
        void* ref = 0;
        fn_8011302C(&ref, *(void**)(self + 0x0C), i);
        ig_unref(ref);
    }

    char* node = *(char**)(self + 0x08);
    *(float*)(node + 0x10) = lbl_80239B10[0];
    *(float*)(node + 0x14) = lbl_80239B10[1];
    *(float*)(node + 0x18) = lbl_80239B10[2];

    Msg3 msg;
    msg.kind = 2;
    msg.zero = 0;
    msg.value = lbl_80242728;
    fn_8014F1B4(*(void**)(self + 0x08), &msg);
}
