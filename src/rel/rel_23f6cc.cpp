// REL unit .text 0x23F6CC..0x23F85C: fn_1_23F6CC forwards
// (*lbl_1_bss_663EC, arg0, arg1) to fn_1_23F6FC; fn_1_23F6FC
// calls slot 0x34 (struct pair return) on *(arg0+4) and
// returns through slot 0x14 unless the result's +0x1C word
// exceeds arg1, then resets five singletons and scans up to
// four channels via fn_1_208DC/slot 0x34(0xF), setting the
// +0x28 byte on a hit. Arguments checked against the retail
// registers (globals by value, slot 0x34 takes arg1).

typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_663EC;
extern s32 lbl_1_bss_7178;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_84C0;
extern s32 lbl_1_bss_950;
extern s32 lbl_1_bss_E78;

struct Pair {
    void* a;
    s32 b;
};

extern "C" {
void fn_1_23F6CC(s32 arg0, s32 arg1);
void fn_1_23F6FC(void* arg0, s32 arg1, s32 arg2);
void fn_1_25868(void* arg);
void fn_1_209B8(s32 arg);
void fn_1_1213C(void* arg);
void fn_1_67F8(s32 arg);
void fn_1_3618(void* arg);
void fn_1_6D24(s32 arg);
void* fn_1_208DC(s32 arg, s32 idx);
void fn_1_48A88(s32 arg);
}

extern "C" void fn_1_23F6CC(s32 arg0, s32 arg1) {
    fn_1_23F6FC(lbl_1_bss_663EC, arg0, arg1);
}

extern "C" void fn_1_23F6FC(void* arg0_, s32 arg1, s32 arg2) {
    (void)arg2;
    char* arg0 = (char*)arg0_;
    void* inner = *(void**)(arg0 + 4);
    void* temp30 = lbl_1_bss_84C0;
    Pair pr = ((Pair (**)(void*, s32))*(void**)((char*)inner + 4))[0x34 / 4](inner, arg1);
    if (*(s32*)((char*)pr.a + 0x1C) <= arg1) {
        void* inner2 = *(void**)(arg0 + 4);
        ((void (**)(void*))*(void**)((char*)inner2 + 4))[0x14 / 4](inner2);
        return;
    }
    fn_1_25868(temp30);
    fn_1_209B8(lbl_1_bss_7178);
    fn_1_1213C(lbl_1_bss_4604);
    fn_1_67F8(lbl_1_bss_950);
    fn_1_3618(lbl_1_bss_730);
    fn_1_6D24(lbl_1_bss_E78);
    void* temp_r4 = *(void**)(arg0 + 0x30);
    void* chain = *(void***)((char*)temp30 + 0xC);
    if (temp_r4 == 0 ||
        (u32)*(void**)((char*)chain + 0xC) > (u32)temp_r4) {
        s32 var = 0;
        for (;;) {
            void* chan = fn_1_208DC(lbl_1_bss_7178, var);
            if (chan != 0) {
                Pair pr2 = ((Pair (**)(void*, int))*(void**)chan)[0x34 / 4](
                    chan, 0xF);
                if (pr2.a != 0) {
                    fn_1_48A88(var);
                    void* inner3 = *(void**)(arg0 + 4);
                    ((void (**)(void*))*(void**)((char*)inner3 + 4))[0x14 / 4](inner3);
                    *(unsigned char*)(arg0 + 0x28) = 1;
                    return;
                }
            }
            var++;
            if (var >= 4) {
                break;
            }
        }
    }
}
