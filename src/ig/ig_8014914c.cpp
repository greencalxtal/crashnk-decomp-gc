// Engine unit .text 0x8014914C..0x80149234: vector setter (fn_8014914C) and byte setter (fn_801491E0), both post an event on change.
#include "ig/ig_twins.h"

extern "C" igU32 lbl_80242728;
extern "C" igU32 lbl_8024272C;
extern "C" void fn_8014F1B4(void* self, void* arg);

struct EventMsg {
    igS32 kind;
    igS32 zero;
    igU32 payload;
};

extern "C" void fn_8014914C(void* self, const igF32* v) {
    igF32* cur = (igF32*)((igU8*)self + 0x10);
    if (cur[0] != v[0] || cur[1] != v[1] || cur[2] != v[2]) {
        cur[0] = v[0];
        cur[1] = v[1];
        cur[2] = v[2];
        EventMsg msg = {2, 0, lbl_80242728};
        fn_8014F1B4(self, &msg);
    }
}

extern "C" void fn_801491E0(void* self, igU32 value) {
    igU8 v = (igU8)value;
    igU8* flag = (igU8*)self + 0x1c;
    if (*flag != v) {
        *flag = v;
        EventMsg msg = {2, 0, lbl_8024272C};
        fn_8014F1B4(self, &msg);
    }
}
