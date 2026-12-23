// REL unit .text 0x220954..0x220B14: fn_1_X00220954, the link step of a VV
// object with a counted handle. It takes a reference to the argument (if the
// class checks pass), then forwards every list entry at +0x1C to one of two
// callees, depending on the name at +0x24, and drops the reference again.
#include "rel/vv_ref.h"

struct Obj954 {
    u8 pad0[0x1C];
    VList* list;         // 0x1C
    u8 pad20[4];
    const char* name;    // 0x24
};

extern "C" {
void* lbl_802408D8[];
void* lbl_802420A0[];
char lbl_1_data_31CDC[];
u8 fn_8005A5AC(void* p, void* meta);
s32 fn_8003D81C(const char* a, const char* b);
void fn_8012DD04(void* a, void* b);
void fn_80112E94(void* a, void* b);
}

extern "C" void fn_1_X00220954(Obj954* self, FRt* arg) {
    FRt* cand = (arg && fn_8005A5AC(arg, lbl_802408D8[0])) ? arg : 0;
    if (cand) cand->addRef();
    VRef h(cand);
    if (h.p) {
        if (fn_8003D81C(self->name, lbl_1_data_31CDC) == 0) {
            FRt* c2 = (h.p && fn_8005A5AC(h.p, lbl_802420A0[0])) ? h.p : 0;
            if (c2) c2->addRef();
            VRef h2(c2);
            for (s32 i = 0; self->list && i < self->list->count; i++) {
                fn_8012DD04(h2.p, self->list->data[i]);
            }
        } else {
            for (s32 i = 0; self->list && i < self->list->count; i++) {
                fn_80112E94(h.p, self->list->data[i]);
            }
        }
    }
}
