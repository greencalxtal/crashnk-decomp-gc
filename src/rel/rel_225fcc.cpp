// REL unit .text 0x225FCC..0x226194: fn_1_225FCC validates both
// arguments through fn_8005A5AC (tags lbl_8023F728 / lbl_1_bss_5F0E4),
// calls slot +0x64(arg1, 0xC, 0) and fn_1_226634(arg1, arg0);
// fn_1_22607C swaps the holder at lbl_1_bss_5F654 for
// fn_8013FA4C(fn_8004E1C0()), calls slot +0x50(0x1234), then fetches
// a holder via fn_80100948(fn_8004E1C0()) and registers fn_1_225FCC for the
// lbl_1_bss_5F0E4 global via fn_801361BC.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
u8 fn_8005A5AC(void* obj, void* tag);
void fn_1_226634(void* a, void* b);
int fn_8004E1C0();
void fn_800590E4(void* p);
void* fn_8013FA4C(int arg);
void* fn_80100948(int pool);
void fn_801361BC(void* a, void* b, void* c, void** d);
void fn_1_2232AC();
int fn_1_225FCC(void* self, void* ctx);
extern void* lbl_8023F728;
extern void* lbl_1_bss_5F0E4;
extern RefObj* lbl_1_bss_5F654;
}

extern "C" int fn_1_225FCC(void* arg0_, void* arg1_) {
    RefObj* var31 = (RefObj*)arg0_;
    RefObj* var30 = (RefObj*)arg1_;
    if (var31 == 0 || fn_8005A5AC(var31, lbl_8023F728) == 0) {
        var31 = 0;
    }
    if (var30 == 0 || fn_8005A5AC(var30, lbl_1_bss_5F0E4) == 0) {
        var30 = 0;
    }
    ((void (**)(void*, int, int))var30->vt)[0x64 / 4](var30, 0xC, 0);
    fn_1_226634(var30, var31);
    return 0;
}

extern "C" void fn_1_22607C() {
    int v = fn_8004E1C0();
    RefObj* old = lbl_1_bss_5F654;
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    RefObj* temp = (RefObj*)fn_8013FA4C(v);
    lbl_1_bss_5F654 = temp;
    ((void (**)(void*, int))temp->vt)[0x50 / 4](temp, 0x1234);
    RefObj* holder = (RefObj*)fn_80100948(fn_8004E1C0());
    if (lbl_1_bss_5F0E4 == 0 || (*(u32*)((char*)lbl_1_bss_5F0E4 + 0x24) & 4) == 0) {
        fn_1_2232AC();
    }
    fn_801361BC(holder, lbl_1_bss_5F0E4, (void*)fn_1_225FCC, &lbl_1_bss_5F0E4);
    if (holder != 0) {
        holder->refs--;
        if ((holder->refs & 0x7FFFFF) == 0) fn_800590E4(holder);
    }
}
