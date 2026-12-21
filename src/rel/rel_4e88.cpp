// REL unit .text 0x4E88..0x5028 (fn_1_4E88, 0x1A0 bytes, cold census;
// file offset 0x4F84 in the REL image).
//
// Boot/shell network setup. Once self+4 is clear, it builds a 0x58-byte
// request block on the stack (mode/flag decide the type word and the
// 0x3C word), fills it from lbl_1_bss_490B8, lbl_1_bss_8904 and
// lbl_1_bss_B834, and hands it to fn_1_1691E0 together with the manager
// chains behind lbl_1_bss_84C0 (+0xC and +0x4 then +0xC). It stores mode and
// flag at self+0x368/+0x369, copies the "network_default_server" entry
// resolved from "ldict.dct" (fn_1_9F9C) into self+0x14 through fn_1_50B0,
// and sets self+4.
//
// Retail facts (from the disassembly): the early-out tests self+4 first
// (nonzero returns). The 0x1789D0 call fills the {u32, u16} pair at block
// +4 with zero and a halfword from lbl_1_data_1E2B0; the pair is then
// overwritten from lbl_1_bss_490B8, so that call has no net effect but is
// kept for the instruction sequence. lbl_1_rodata_15C is 0.0f, loaded once
// and stored to the two float fields.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern "C" void fn_1_1789D0(void* p);
extern "C" void fn_1_1691E0(void* a, void* b, void* c, void* d);
extern "C" void fn_1_50B0(void* self, void* name);
extern "C" void* fn_1_9F9C(void* dict, void* key);

extern "C" void* lbl_1_bss_48F78;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_8904;
extern "C" void* lbl_1_bss_B834;
extern "C" u8 lbl_1_bss_490B8[];
extern "C" char lbl_1_data_D34[];
extern "C" char lbl_1_data_D40[];
extern "C" float lbl_1_rodata_15C;

struct Pair {
    u32 a;
    u16 b;
};

// Request block at sp+8 (0x58 bytes). Offsets are the retail sp offsets - 8.
struct NetRequest {
    s32 type;      // +0x00
    Pair pair;     // +0x04 (from lbl_1_bss_490B8)
    s32 f0C;       // +0x0C = 0x578
    s32 f10;       // +0x10 = 0x578
    s32 f14;       // +0x14 = 0x100
    s32 f18;       // +0x18 = 0
    s32 f1C;       // +0x1C = 0
    s32 f20;       // +0x20 = -1
    float f24;     // +0x24 = 0.0f
    s32 f28;       // +0x28 = 0
    float f2C;     // +0x2C = 0.0f
    s32 f30;       // +0x30 = value
    s32 f34;       // +0x34 = 0x80
    s32 f38;       // +0x38 = 0x40
    s32 f3C;       // +0x3C = 1 or 8
    u8 f40;        // +0x40 = 0
    s32 f44;       // +0x44 = lbl_1_bss_8904->+4 when mode != 0, else 0
    s32 f48;       // +0x48 = lbl_1_bss_B834->+4
    u8 f4C;        // +0x4C = flag
    s32 f50;       // +0x50 = self->+0x3C
    s32 f54;       // +0x54 = 0x14
};

extern "C" void fn_1_4E88(void* self, u8 mode, u8 flag, u32 value) {
    NetRequest req;
    void* mgr;
    u32 r8;

    if (*(u8*)((u8*)self + 4) != 0) {
        return;
    }

    fn_1_1789D0(&req.pair);
    r8 = 0;
    req.f18 = 0;
    req.f1C = 0;
    req.f20 = -1;
    req.f24 = lbl_1_rodata_15C;
    req.f28 = 0;
    req.f2C = lbl_1_rodata_15C;
    req.f0C = 0x578;
    req.f10 = 0x578;
    req.f14 = 0x100;
    req.f30 = value;
    req.f34 = 0x80;
    req.f38 = 0x40;

    if (mode != 0) {
        r8 = *(u32*)((u8*)lbl_1_bss_8904 + 4);
    }
    req.f44 = r8;

    req.f48 = *(u32*)((u8*)lbl_1_bss_B834 + 4);
    req.f4C = flag;
    req.f50 = *(u32*)((u8*)self + 0x3C);
    req.f54 = 0x14;

    req.pair.a = *(u32*)lbl_1_bss_490B8;
    req.pair.b = *(u16*)(lbl_1_bss_490B8 + 4);

    req.f40 = 0;
    if (mode != 0) {
        if (flag != 0) {
            req.type = 2;
            req.f3C = 8;
        } else {
            req.type = 1;
            req.f3C = 1;
        }
    } else {
        req.type = 3;
        req.f3C = 1;
    }

    mgr = lbl_1_bss_84C0;
    fn_1_1691E0(lbl_1_bss_48F78, &req.type,
                *(void**)((u8*)*(void**)((u8*)mgr + 0xC) + 0xC),
                *(void**)((u8*)*(void**)((u8*)mgr + 4) + 0xC));

    *(u8*)((u8*)self + 0x368) = mode;
    *(u8*)((u8*)self + 0x369) = flag;
    fn_1_50B0(self, fn_1_9F9C(lbl_1_data_D34, lbl_1_data_D40));
    *(u8*)((u8*)self + 4) = 1;
}
