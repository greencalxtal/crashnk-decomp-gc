// REL unit .text 0xE768..0xE864 (auto unit tu_00e768).
//
// Big track buffer (0x11968 bytes) lifecycle:
//   fn_1_E768: adopt a fresh buffer for owner: record owner at +0, clear the
//              overflow flag (+0x11958), take a 0x4C2C0-byte block from the
//              owner's vtable (slot 0x1C) as the base (+0x1195C) and set the
//              limit (+0x11964 = base + 0x4C2C0); then EB38 and EB08 set it up.
//   fn_1_E7E8: release a buffer: when its base is set, ask the owner to free
//              it (vt 0x2C); free the buffer itself when flag > 0.
//   fn_1_E858: store a word at +0x1194C.
//
// Only offsets and call targets are verified against retail; names are
// placeholders. Vtable slots are byte offsets (GC 32-bit layout).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

#define RDP(p, off) (*(void**)((u8*)(p) + (off)))
#define RD32(p, off) (*(u32*)((u8*)(p) + (off)))
#define RD8(p, off) (*(u8*)((u8*)(p) + (off)))
#define VFN(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
void fn_80006E00(void* p);
void fn_1_EB38(char* self);
void fn_1_EB08(void* self);
}

// E768: adopt the buffer self for owner and set up its window.
extern "C" void* fn_1_E768(void* self, void* owner) {
    RDP(self, 0) = owner;
    RD8(self, 0x11958) = 0;
    void* base = ((void* (*)(void*, u32))VFN(owner, 0x1c))(owner, 0x4C2C0);
    RDP(self, 0x1195c) = base;
    RD32(self, 0x11964) = (u32)RDP(self, 0x1195c) + 0x4C2C0;
    fn_1_EB38((char*)self);
    fn_1_EB08(self);
    return self;
}

// E7E8: release buffer self; frees it when flag (a signed short) is positive.
extern "C" void* fn_1_E7E8(void* self, s32 flag) {
    if (self != 0) {
        void* p = RDP(self, 0x1195c);
        if (p != 0) {
            void* owner = RDP(self, 0);
            ((void (*)(void*, void*))VFN(owner, 0x2c))(owner, p);
        }
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

// E858: store a word at +0x1194C of the buffer.
extern "C" void fn_1_E858(void* self, s32 value) {
    RD32(self, 0x1194c) = (u32)value;
}
