// REL unit .text 0x22AD54..0x22AE20: clear lbl_1_bss_604D4, fetch a
// holder via fn_80100948(0, &lbl_1_bss_604D4), call fn_1_22978C()
// when the global at lbl_1_bss_5FCA4 is null or its +0x24 bit 4 is
// clear, register via fn_801361BC, then release the holder.

typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* f0;
    u32 refs;       // +0x04
};

extern "C" {
void fn_1_22978C();
void* fn_80100948(int arg0, int* arg1);
void fn_801361BC(void* a, void* b, void* c, void** d);
void fn_800590E4(void* p);
void fn_1_22AD24();
extern void* lbl_1_bss_5FCA4;
extern int lbl_1_bss_604D4;
}

extern "C" void fn_1_22AD54() {
    lbl_1_bss_604D4 = 0;
    RefObj* holder = (RefObj*)fn_80100948(0, &lbl_1_bss_604D4);
    if (lbl_1_bss_5FCA4 == 0 || (*(u32*)((char*)lbl_1_bss_5FCA4 + 0x24) & 4) == 0) {
        fn_1_22978C();
    }
    fn_801361BC(holder, lbl_1_bss_5FCA4, (void*)fn_1_22AD24, &lbl_1_bss_5FCA4);
    if (holder != 0) {
        holder->refs--;
        if ((holder->refs & 0x7FFFFF) == 0) fn_800590E4(holder);
    }
}
