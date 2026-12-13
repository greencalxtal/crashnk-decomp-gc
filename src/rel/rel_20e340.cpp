// REL unit .text 0x20E340 (fn_1_20E340): clear the word at +0x7C, refill
// it from vtable slot 0xA8 when arg1 and the byte at +0x58 are set, then
// call fn_1_1F8484. Verified against the retail disassembly.

typedef unsigned char u8;
typedef unsigned long u32;

struct VtA8 {
    u8 pad000[0xA8];
    u32 (*slotA8)(void* self, u32 a);   // +0xA8
};

struct ArgE340 {
    void** vt;             // +0x00
    u8 pad04[0x58 - 4];
    u8 byte58;             // +0x58
    u8 pad59[0x7C - 0x59];
    u32 f7C;               // +0x7C
    u8 pad80[0x80 - 0x80];
    u32 f80;               // +0x80
};

extern "C" void fn_1_1F8484(void* arg0, u8 arg1);

extern "C" void fn_1_20E340(ArgE340* arg0, u8 arg1) {
    arg0->f7C = 0;
    if (arg1 != 0 && arg0->byte58 != 0)
        arg0->f7C = ((VtA8*)arg0->vt)->slotA8(arg0, arg0->f80);
    fn_1_1F8484(arg0, arg1);
}
