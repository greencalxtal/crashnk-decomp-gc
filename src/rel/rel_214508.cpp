// REL unit .text 0x214508..0x214578: replace the global holder at
// lbl_1_bss_5D564 with fn_8006D214(fn_8004E1C0()), releasing the old
// holder first (fn_8006BD54-style refcount release).

typedef unsigned int u32;

extern "C" {
int fn_8004E1C0();
void fn_800590E4(void* p);
void* fn_8006D214(int arg);
extern void* lbl_1_bss_5D564;
}

struct RefObj {
    void* f0;
    u32 refs;       // +0x04
};

extern "C" void fn_1_214508() {
    int v = fn_8004E1C0();
    RefObj* old = (RefObj*)lbl_1_bss_5D564;
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    lbl_1_bss_5D564 = fn_8006D214(v);
}
