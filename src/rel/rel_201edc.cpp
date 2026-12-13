// REL unit .text 0x201EDC..0x2020C8: per-item record build loops
// (fn_1_201EDC, fn_1_201FB4) over the count at +0x5C: slot 0xA8
// allocation stored at +0x68, per-item back-pointer and float clears
// in the +0x60/+0x68 arrays. Verified against the retail
// disassembly.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and loop bounds; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct VtA8 {
    u8 pad000[0xA8];
    void* (*slotA8)(void* self, u32 a);       // +0xA8
};

struct Arg1EDC {
    void** vt;             // +0x00
    u8 pad04[0x58 - 4];
    u8 byte58;             // +0x58
    u8 pad59[0x5C - 0x59];
    s32 count5C;           // +0x5C
    u8* arr60;             // +0x60
    u32 f64;               // +0x64
    u8* arr68;             // +0x68
    u8 pad6C[0x74 - 0x6C];
    u32 f74;               // +0x74
    u8 pad78[0xA4 - 0x78];
    f32 fA4;               // +0xA4
    u8 byteA8;             // +0xA8
    u8 byteA9;             // +0xA9
    u8 byteAA;             // +0xAA
};

extern "C" {
void fn_80058A34(void* arg0);
void fn_1_1F8484(void* arg0, u8 arg1);
extern f32 lbl_1_rodata_175E0;
}

static inline void buildLoop(Arg1EDC* arg0) {
    arg0->arr68 = (u8*)((VtA8*)arg0->vt)->slotA8(arg0, arg0->f64);
    for (s32 i = 0; i < arg0->count5C; i++) {
        u8* rec60 = arg0->arr60 + i * 0x1C;
        u8* rec68 = arg0->arr68 + i * 0x34;
        *(void**)(rec60 + 0x18) = rec68;
        *(f32*)(rec60 + 8) = lbl_1_rodata_175E0;
        *(f32*)(rec60 + 0x14) = lbl_1_rodata_175E0;
        *(u32*)(rec68 + 8) = arg0->f74;
        *(f32*)(rec68 + 0x2C) = lbl_1_rodata_175E0;
        *(f32*)(rec68 + 0x28) = lbl_1_rodata_175E0;
    }
}

extern "C" void fn_1_201EDC(Arg1EDC* arg0) {
    fn_80058A34(arg0);
    if (arg0->byte58 != 0)
        buildLoop(arg0);
}

extern "C" void fn_1_201FB4(Arg1EDC* arg0, u8 arg1) {
    arg0->byteA8 = 0;
    arg0->byteA9 = 0;
    arg0->byteAA = 1;
    arg0->fA4 = lbl_1_rodata_175E0;
    arg0->arr68 = 0;
    if (arg1 != 0 && arg0->byte58 != 0)
        buildLoop(arg0);
    fn_1_1F8484(arg0, arg1);
}
