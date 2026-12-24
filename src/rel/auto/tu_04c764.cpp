// main_rel unit .text 0x4C764-0x4CAB0
#include "global.h"

class Allocator {
public:
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);
};

// Race/session setup block, copied into three objects.
struct Setup {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2C;
    s32 f30;
    u8 f34;
    u8 f35;
    s32 f38;
    u8 f3C;
};

struct Request {
    u8 pad0[4];
    u8 b4;
    u8 pad5[7];
    s32 state;
};

extern "C" {
extern char* lbl_1_bss_730;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_1ED2C;
extern char* lbl_1_bss_27C0;
extern char* lbl_1_bss_28B0;
extern void* lbl_1_bss_B834;
extern char lbl_1_data_A9E8[];
Allocator* fn_1_136A10(void* pools, s32 index);
void* fn_1_26394(void* self, Allocator* allocator);
void fn_1_4E88(void* self, u8 mode, u8 flag, void* value);
void fn_1_80B18(void* manager);
void fn_1_9550(void* a, void* b);
void fn_1_26EC0(void* self, s32 flag);
void fn_1_39238(void* self, s32 a, s32 b, s32 c, const char* name);
void fn_1_389E8(void* self);
}

#define AT(p, T, off) (*(T*)((char*)(p) + (off)))

static inline void Store(char* obj, s32 off, const Setup& setup) {
    AT(obj, s32, off) = 3;
    AT(obj, Setup, off + 4) = setup;
}

extern "C" void fn_1_4C764(Request* req, s32 a, s32 b, s32 c, s32 d) {
    Allocator* allocator = fn_1_136A10(AT(lbl_1_bss_730, void*, 0x54), 0);
    if (lbl_1_bss_8904 == 0) {
        void* mem = allocator->alloc(0x3F4);
        if (mem != 0) {
            mem = fn_1_26394(mem, allocator);
        }
        lbl_1_bss_8904 = mem;
    }
    fn_1_4E88(lbl_1_bss_950, 1, 0, fn_1_136A10(AT(lbl_1_bss_730, void*, 0x54), 3));

    Setup setup;
    setup.f00 = a;
    setup.f04 = b;
    setup.f08 = -1;
    setup.f0C = d;
    setup.f10 = 0;
    setup.f14 = 10;
    setup.f18 = 10;
    setup.f1C = 10;
    setup.f20 = 0;
    setup.f24 = 0;
    setup.f28 = 0;
    setup.f2C = 1;
    setup.f30 = -1;
    setup.f34 = 0;
    setup.f35 = 0;
    setup.f38 = 0;
    setup.f3C = 0;
    fn_1_80B18(lbl_1_bss_1ED2C);

    Store(lbl_1_bss_27C0, 0x90, setup);
    fn_1_9550(AT(lbl_1_bss_27C0, void*, 0x118), lbl_1_bss_27C0 + 0x48);
    Store(lbl_1_bss_27C0, 0x4C, setup);
    Store(lbl_1_bss_28B0, 0x178, setup);

    AT(lbl_1_bss_27C0, u8, 0x13D) = lbl_1_data_A9E8[0xC0];
    fn_1_9550(AT(lbl_1_bss_27C0, void*, 0x140), lbl_1_bss_27C0 + 0x138);
    fn_1_26EC0(lbl_1_bss_8904, 1);
    fn_1_39238(lbl_1_bss_B834, 0, c, 0, lbl_1_data_A9E8 + 0xCC);

    AT(lbl_1_bss_28B0, s32, 0x50) = AT(lbl_1_data_A9E8, s32, 0xC4);
    fn_1_9550(AT(lbl_1_bss_28B0, void*, 0x58), lbl_1_bss_28B0 + 0x48);
    AT(lbl_1_bss_28B0, u8, 0x81) = lbl_1_data_A9E8[0xC8];
    fn_1_9550(AT(lbl_1_bss_28B0, void*, 0x84), lbl_1_bss_28B0 + 0x7C);
    AT(lbl_1_bss_28B0, u8, 0x80) = lbl_1_data_A9E8[0xC9];
    fn_1_389E8(lbl_1_bss_B834);

    req->state = 7;
    req->b4 = 0;
}
