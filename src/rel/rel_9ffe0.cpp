// REL unit .text 0x9FFE0-0xA0178: fn_1_9FFE0 (initialise a 0x70-byte object:
// owner, parent, position, flag, clear the slot list), fn_1_A0074 (release),
// fn_1_A00D4 (ring-buffer timer step), fn_1_A0150 (indexed read).
//
// EQUIVALENT (docs/EQUIVALENT.md): every call, field offset and store follows
// the retail disassembly; mwcc schedules the flag and loop code differently.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_22108;
extern "C" void* lbl_1_bss_84C0;

extern "C" u8 fn_1_5792C(void* b);
extern "C" void fn_1_9EF70(void* self, void* obj);
extern "C" void fn_1_9EFC0(void* self, void* obj);
extern "C" void fn_80006E00(void* p);
extern "C" void* memset(void* p, int c, unsigned long n);

extern "C" void* fn_1_9FFE0(void* obj, void* owner, f32* vec, void* b) {
    PTR(obj, 0x0) = owner;
    PTR(obj, 0x4) = b;
    F32(obj, 0x8) = vec[0];
    F32(obj, 0xC) = vec[1];
    F32(obj, 0x10) = vec[2];
    U8(obj, 0x14) = ((u8)fn_1_5792C(b) == 0);
    fn_1_9EF70(lbl_1_bss_22108, obj);
    U32(obj, 0x4C) = 0;
    U32(obj, 0x6C) = 0;
    memset((u8*)obj + 0x50, 0, 0x1C);
    return obj;
}

extern "C" void* fn_1_A0074(void* p, s32 flag) {
    if (p != 0) {
        fn_1_9EFC0(lbl_1_bss_22108, p);
        if ((s16)flag > 0) {
            fn_80006E00(p);
        }
    }
    return p;
}

// Ring of up to 7 timer slots at obj+0x50; the shared counter (in the clock
// object at lbl_1_bss_84C0->+0x10) is rounded down to a multiple of 10 and
// the slot keeps the delta. The earliest nonzero delta goes to +0x6C.
extern "C" void fn_1_A00D4(void* obj) {
    s32 idx = (s32)U32(obj, 0x2C) - 2;
    if (idx < 0 || idx >= 7) {
        return;
    }
    u32 t = U32(PTR(lbl_1_bss_84C0, 0x10), 0xC);
    u32 r = (t / 10) * 10;
    s32 val = (s32)(r - U32(obj, 0x4C));
    U32(obj, 0x50 + idx * 4) = (u32)val;
    U32(obj, 0x4C) = r;
    u32 cur = U32(obj, 0x6C);
    if (cur != 0 && cur <= (u32)val) {
        return;
    }
    U32(obj, 0x6C) = (u32)val;
}

extern "C" s32 fn_1_A0150(void* obj, s32 idx) {
    if (idx < 1 || (u32)idx > 7) {
        return 0;
    }
    return S32(obj, idx * 4 + 0x4C);
}
