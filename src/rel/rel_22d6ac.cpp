// Only .text 0x22D6AC..0x22D888; the neighbours live in other units.
// REL unit .text 0x22D2FC..0x22D8D0: fn_1_22D2FC rebuilds arg0's
// +0x20 slots from the lbl_1_bss_60990 chain (dedup by +0x40 id
// through the stack id array, fn_1_13AD88 test), drains the rest;
// fn_1_22D4CC dispatches through fn_801362B8 or the rebuild +
// fn_800FFAA4; fn_1_22D534 registers both handlers; fn_1_22D5E0
// fills the validated arg1 list; fn_1_X0022D6AC is the igSwitch
// validated dispatch; fn_1_22D888 forwards to fn_1_1826C0.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern void* lbl_1_bss_60990;
extern void* lbl_1_bss_60948;
extern void* lbl_1_bss_60954;
extern void* lbl_802408D8;
extern void* lbl_802420A0;
extern s32 lbl_8023F720;
extern float lbl_1_bss_49DB8[];
extern char lbl_1_data_33750[];

extern "C" {
u8 fn_1_13AD88(void* obj, f32* vec, f32 f1v, f32 f2v);
void fn_1_17D00C(s32 arg0, void* arg1);
void fn_1_1826C0(void* a, void* b);
void fn_1_22BAE0(void* arg);
void fn_1_22BFC0(void* arg);
s32 fn_8003D81C(void* a, void* b);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, void* tag);
void* fn_8005A8B4(void* arg);
void fn_8005B9F8(void* list, void* item);
void* fn_80091E38(void* arg);
void fn_800FFAA4(void* a, void* b);
void fn_80112E94(void* holder, void* item);
void fn_8012DD04(void* holder, void* item);
void fn_801361E0(s32 saved, void* globalVal, void* handler, void** globalSlot);
s32 fn_801362B8(void* arg0, void* arg1);
void fn_1_22D2FC(void* arg0);
void fn_1_22D4CC(s32 arg0, void* arg1);
}

extern "C" void fn_1_22D2FC(void* arg0_);

extern "C" void fn_1_22D4CC(s32 arg0, void* arg1);

extern "C" void fn_1_22D534();

extern "C" void fn_1_22D5E0(void* arg0_, void* arg1_);

extern "C" void fn_1_X0022D6AC(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    RefObj* sp8;
    if (arg1_ != 0 && fn_8005A5AC(arg1_, lbl_802408D8) != 0) {
        sp8 = (RefObj*)arg1_;
    } else {
        sp8 = 0;
    }
    if (sp8 != 0) {
        sp8->refs++;
    }
    if (sp8 != 0) {
        if (fn_8003D81C(*(void**)(arg0 + 0x24), (void*)lbl_1_data_33750) == 0) {
            RefObj* var28 = sp8;
            if (var28 == 0 || fn_8005A5AC(var28, lbl_802420A0) == 0) {
                var28 = 0;
            }
            RefObj* spC = var28;
            if (spC != 0) {
                spC->refs++;
            }
            s32 i = 0;
            s32 off = 0;
            for (;;) {
                char* list = *(char**)(arg0 + 0x1C);
                s32 count = list != 0 ? *(s32*)(list + 8) : 0;
                if (i >= count) {
                    break;
                }
                fn_8012DD04(spC, *(void**)(*(char**)(list + 0x10) + off));
                i++;
                off += 4;
            }
            if (spC != 0) {
                spC->refs--;
                if ((spC->refs & 0x7FFFFF) == 0) fn_800590E4(spC);
            }
        } else {
            s32 i = 0;
            s32 off = 0;
            for (;;) {
                char* list = *(char**)(arg0 + 0x1C);
                s32 count = list != 0 ? *(s32*)(list + 8) : 0;
                if (i >= count) {
                    break;
                }
                fn_80112E94(sp8, *(void**)(*(char**)(list + 0x10) + off));
                i++;
                off += 4;
            }
        }
    }
    if (sp8 != 0) {
        sp8->refs--;
        if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
    }
    if (arg1_ != 0) {
        fn_8005A5AC(arg1_, lbl_1_bss_60954);
    }
}

extern "C" void fn_1_22D888(void* arg0, void* arg1);
