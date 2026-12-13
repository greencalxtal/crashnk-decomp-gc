// REL unit .text 0x23F260..0x23F6C4: fn_1_23F260 opens the
// video singleton (fn_1_23E2B8 probe, fn_8003D900 name test,
// fn_1_136A10 pool alloc slot 0x1C, fn_1_23F484 ctor chain,
// fn_800E02FC slot 0x2B0/0x2AC/0x2A8 chain, fn_1_94B0/
// fn_1_20910/fn_1_9550 wiring, fn_1_23F554 teardown when the
// +0x28 byte is set); fn_1_23F484 constructs the pair
// object; fn_1_23F554 destroys it; fn_1_23F5D0 clears the
// name buffer; fn_1_23F610 refreshes +0x30/+0x28 through
// slots 0x44/0x8. Call arguments checked against the retail
// registers (globals passed by value).

typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;

extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_48BE0;
extern void* lbl_1_bss_663EC;
extern s32 lbl_1_bss_7178;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_84C0;
extern char lbl_1_data_347E0[];
extern "C" void fn_1_23F6CC(s32 arg0, s32 arg1);

extern "C" {
u8 fn_1_23F260(void* arg0, s32 arg1);
void* fn_1_23F484(void* arg0, void* arg1);
void* fn_1_23F554(void* arg0, s16 arg1);
void fn_1_23F5D0(void* arg0, void* arg1);
void fn_1_23F610(void* arg0);
u8 fn_1_23E2B8(void* arg0);
s32 fn_8003D900(s32 arg0, void* name, int n);
void* fn_1_136A10(void* pool, int idx);
char* fn_1_13A368(char* dst, char* src, int size);
void fn_1_13B7E8(void* arg);
void fn_1_13B864(void* arg);
void* fn_1_23EA40(void* arg0, void* arg1);
void fn_1_23EAFC();
void fn_1_23EDF0(void* arg0);
void fn_80006E00(void* arg0);
void* fn_800E02FC(void* arg);
void fn_1_94B0(void* arg);
void fn_1_20910(s32 arg, int one);
void fn_1_20A80(s32 arg);
void fn_1_9550(void* a, void* b);
void fn_1_13A2DC(void* dst, int size, void* fmt, ...);
void fn_1_23F6C4(void* arg0, s32 arg1);
}

extern "C" u8 fn_1_23F260(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (fn_1_23E2B8(arg0_) == 0) {
        return 1;
    }
    char sp8[0x40];
    if (fn_8003D900((s32)arg0_, lbl_1_data_347E0 + 0xBC, 3) == 0) {
        fn_1_13A2DC(sp8, 0x40, lbl_1_data_347E0 + 0xC0, arg0_);
    } else {
        fn_1_13A2DC(sp8, 0x40, lbl_1_data_347E0 + 0xC8, arg0_);
    }
    void* pool = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    if (lbl_1_bss_663EC == 0) {
        void* alloc = ((void* (**)(void*, int))*(void**)pool)[0x1C / 4](
            pool, 0x34);
        void* made = alloc;
        if (alloc != 0) {
            made = fn_1_23F484(alloc, pool);
        }
        lbl_1_bss_663EC = made;
    }
    fn_1_23F5D0(lbl_1_bss_663EC, sp8);
    fn_1_23F6C4(lbl_1_bss_663EC, arg1);
    void* obj28 = lbl_1_bss_28B0;
    void* saved60 = *(void**)((char*)obj28 + 0x60);
    void* mgr = fn_800E02FC(obj28);
    ((void (**)(void*, int))*(void**)mgr)[0x2B0 / 4](mgr, 1);
    mgr = fn_800E02FC(mgr);
    ((void (**)(void*))*(void**)mgr)[0x2AC / 4](mgr);
    mgr = fn_800E02FC(mgr);
    ((void (**)(void*))*(void**)mgr)[0x2A8 / 4](mgr);
    fn_1_94B0(obj28);
    fn_1_20910(lbl_1_bss_7178, 1);
    fn_1_20A80(lbl_1_bss_7178);
    fn_1_23F610(lbl_1_bss_663EC);
    *(void**)((char*)obj28 + 0x64) = saved60;
    fn_1_9550(*(void**)((char*)obj28 + 0x6C), (char*)obj28 + 0x5C);
    u8 result = *(u8*)((char*)lbl_1_bss_663EC + 0x28);
    if (lbl_1_bss_663EC != 0) {
        void* first = *(void**)lbl_1_bss_663EC;
        fn_1_23F554(lbl_1_bss_663EC, -1);
        ((void (**)(void*, void*))*(void**)first)[0x2C / 4](
            first, lbl_1_bss_663EC);
        lbl_1_bss_663EC = 0;
    }
    return result;
}

extern "C" void* fn_1_23F484(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = arg1_;
    fn_1_13B7E8(lbl_1_bss_48BE0);
    fn_1_23EAFC();
    void* pool = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    void* alloc = ((void* (**)(void*, int))*(void**)pool)[0x1C / 4](
        pool, 0x18C0);
    void* made = alloc;
    if (alloc != 0) {
        made = fn_1_23EA40(alloc, pool);
    }
    *(void**)(arg0 + 4) = made;
    void* inner = *(void**)(arg0 + 4);
    ((void (**)(void*, int, int))*(void**)((char*)inner + 4))[0x44 / 4](inner, 0, 6);
    *(void**)((char*)inner + 0x18AC) = 0;
    *(void**)((char*)inner + 0x18B0) = (void*)fn_1_23F6CC;
    *(void**)(arg0 + 0x2C) = 0;
    *(void**)(arg0 + 0x30) = 0;
    return arg0_;
}

extern "C" void* fn_1_23F554(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        fn_1_23EDF0(arg0_);
        fn_1_13B864(lbl_1_bss_48BE0);
        void* inner = *(void**)(arg0 + 4);
        ((void (**)(void*))*(void**)((char*)inner + 4))[0x28 / 4](inner);
        *(void**)(arg0 + 4) = 0;
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" void fn_1_23F5D0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_13A368(arg0 + 8, (char*)arg1, 0x20);
    *(void**)(arg0 + 0x2C) = 0;
    *(void**)(arg0 + 0x30) = 0;
}

extern "C" void fn_1_23F610(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* temp = *(void**)(arg0 + 0x2C);
    if (temp != 0) {
        void* inner84 = *(void**)((char*)lbl_1_bss_84C0 + 0xC);
        *(void**)(arg0 + 0x30) =
            (void*)((s32)*(void**)((char*)inner84 + 0xC) + (s32)temp);
    } else {
        *(void**)(arg0 + 0x30) = 0;
    }
    *(u8*)(arg0 + 0x28) = 0;
    void* inner = *(void**)(arg0 + 4);
    ((void (**)(void*, void*, int))*(void**)((char*)inner + 4))[0x44 / 4](
        inner, *(void**)((char*)lbl_1_bss_730 + 0xA70), 6);
    u8 opened = ((u8 (**)(void*, void*))*(void**)((char*)inner + 4))[0x8 / 4](
        inner, arg0 + 8);
    if (opened == 0) {
        *(u8*)(arg0 + 0x28) = 1;
    }
}
