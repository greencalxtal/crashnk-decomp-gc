// Engine unit .text 0x8009F10C..0x8009F874: vtable-driven event/state update
// helpers (4 functions) for an object with a 16-bit id, a bit mask, four
// floats and four byte fields. fn_8009F10C forwards a vtable call with a
// 12-byte per-id scratch area; fn_8009F170 applies a serialized update packet
// (mode -1 releases, mode 0 updates); fn_8009F6A8 permutes the packet bits;
// fn_8009F704 maps a field index to its normalized float value.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igF32 lbl_801E6F98;  // 0.0f
extern igF32 lbl_801E6F9C;  // 74.0f
extern igF32 lbl_801E6FA0;  // 170.0f
extern igF32 lbl_801E6FA4;  // 15.0f
extern igF64 lbl_801E6FB0;  // u8 -> float conversion bias
extern igF32 lbl_801E6FB8;  // 1.0f
extern void PADReset(igU32 mask);
extern void PADRead(void* out);
extern igS32 fn_8009DEAC(void* self, igS32 index);
extern igS32 fn_8009DEBC(void*, igS32);
extern void fn_8009F090(void* self);
extern igU32 fn_8009F6A8(void* self, igU16 value);
}

struct UpdObj {
    void* vt;        // 0x00
    igU8 _04[0x08];  // 0x04
    igU8 flag0C;     // 0x0C
    igU8 _0D[0x03];  // 0x0D
    igF32 f10;       // 0x10
    igF32 f14;       // 0x14
    igF32 f18;       // 0x18
    igF32 f1C;       // 0x1C
    igU32 mask20;    // 0x20
    igU16 id24;      // 0x24
    igU8 _26[0x02];  // 0x26
    igU32 h28;       // 0x28
    igU8 b2C;        // 0x2C
    igU8 b2D;        // 0x2D
    igU8 b2E;        // 0x2E
    igU8 b2F;        // 0x2F
    igU8 flag30;     // 0x30
};

extern "C" void fn_8009F10C(UpdObj* self, void* arg1) {
    igVec3f scratch;
    PADRead(&scratch);
    ((void (*)(void*, void*, void*))VT(self)[0x8C / 4])(
        self, arg1, (char*)&scratch + self->id24 * 0x0C);
}

extern "C" void fn_8009F170(UpdObj* self, void* arg1, igU8* arg2) {
    igS8 mode = (igS8)arg2[0x0A];
    igU8 flag = self->flag30;

    if (mode == -1) {
        PADReset(0x80000000U >> self->id24);
        fn_8009F090(self);
        if (flag && arg1)
            ((void (*)(void*, igU32, void*))VT(arg1)[0x88 / 4])(
                arg1, self->h28, self);
        return;
    }
    if (mode != 0)
        return;

    self->flag30 = 1;
    if (!flag && arg1)
        ((void (*)(void*, igU32, void*))VT(arg1)[0x84 / 4])(
            arg1, self->h28, self);

    igF32 f6 = (igF32)(igS8)arg2[2] / lbl_801E6F9C;
    igF32 f2 = (igF32)(igS8)arg2[3] / lbl_801E6F9C;
    igF32 f31 = (igF32)(igS8)arg2[4] / lbl_801E6F9C;
    igF32 f30 = (igF32)(igS8)arg2[5] / lbl_801E6F9C;
    if (f6 != self->f10 || f2 != self->f18) {
        self->f10 = f6;
        self->f18 = f2;
        if (arg1)
            ((void (*)(void*, igU32, void*, igS32, igF32, igF32))
                 VT(arg1)[0x74 / 4])(arg1, self->h28, self, 0,
                                    self->f10, self->f18);
    }
    if (f31 != self->f14 || f30 != self->f1C) {
        self->f14 = f31;
        self->f1C = f30;
        if (arg1)
            ((void (*)(void*, igU32, void*, igS32, igF32, igF32))
                 VT(arg1)[0x74 / 4])(arg1, self->h28, self, 1,
                                    self->f14, self->f1C);
    }

    igU32 mask = fn_8009F6A8(self, *(igU16*)arg2);
    igU32 diff = self->mask20 ^ mask;
    if (arg1) {
        igS32 i = 0;
        while (diff != 0) {
            if (diff & 1) {
                igS32 index = self->flag0C ? fn_8009DEAC(self, i) : i;
                if ((mask >> i) & 1)
                    ((void (*)(void*, igU32, void*, igS32))
                         VT(arg1)[0x78 / 4])(arg1, self->h28, self, index);
                else
                    ((void (*)(void*, igU32, void*, igS32))
                         VT(arg1)[0x7C / 4])(arg1, self->h28, self, index);
            }
            diff >>= 1;
            i++;
        }
    }
    self->mask20 = mask;

    if (arg2[6] != self->b2C) {
        self->b2C = arg2[6];
        if (arg1) {
            igS32 index = self->flag0C ? fn_8009DEAC(self, 0x0A) : 0x0A;
            ((void (*)(void*, igU32, void*, igS32, igF64*, igF32))
                 VT(arg1)[0x80 / 4])(arg1, self->h28, self, index,
                                    &lbl_801E6FB0,
                                    (igF32)self->b2C / lbl_801E6FA0);
        }
    }
    if (arg2[7] != self->b2D) {
        self->b2D = arg2[7];
        if (arg1) {
            igS32 index = self->flag0C ? fn_8009DEAC(self, 0x0B) : 0x0B;
            ((void (*)(void*, igU32, void*, igS32, igF64*, igF32))
                 VT(arg1)[0x80 / 4])(arg1, self->h28, self, index,
                                    &lbl_801E6FB0,
                                    (igF32)self->b2D / lbl_801E6FA0);
        }
    }
    if (arg2[8] != self->b2E) {
        self->b2E = arg2[8];
        if (arg1) {
            igS32 index = self->flag0C ? fn_8009DEAC(self, 0x0E) : 0x0E;
            ((void (*)(void*, igU32, void*, igS32, igF64*, igF32))
                 VT(arg1)[0x80 / 4])(arg1, self->h28, self, index,
                                    &lbl_801E6FB0,
                                    (igF32)self->b2E / lbl_801E6FA4);
        }
    }
    if (arg2[9] != self->b2F) {
        self->b2F = arg2[9];
        if (arg1) {
            igS32 index = self->flag0C ? fn_8009DEAC(self, 0x0F) : 0x0F;
            ((void (*)(void*, igU32, void*, igS32, igF64*, igF32))
                 VT(arg1)[0x80 / 4])(arg1, self->h28, self, index,
                                    &lbl_801E6FB0,
                                    (igF32)self->b2F / lbl_801E6FA4);
        }
    }
}

extern "C" igU32 fn_8009F6A8(void* self, igU16 value) {
    igU32 x = value;
    return ((x << 1) & 0x10) | ((x << 4) & 0x20) | ((x >> 9) & 0x08) |
           ((x << 4) & 0x40) | ((x << 7) & 0x80) | ((x << 5) & 0x200) |
           ((x << 4) & 0x400) | ((x << 6) & 0x800) | ((x << 1) & 0x1000) |
           ((x << 3) & 0x2000) | ((x << 6) & 0x4000) | ((x << 6) & 0x8000);
}

extern "C" igF32 fn_8009F704(UpdObj* self, igS32 arg1) {
    igS32 index = self->flag0C ? fn_8009DEBC(self, arg1) : arg1;
    switch (index) {
    case 10:
        return (igF32)self->b2C / lbl_801E6FA0;
    case 11:
        return (igF32)self->b2D / lbl_801E6FA0;
    case 14:
        return (igF32)self->b2E / lbl_801E6FA4;
    case 15:
        return (igF32)self->b2F / lbl_801E6FA4;
    default:
        if (((igU8 (*)(void*, igS32))VT(self)[0x64 / 4])(self, arg1) != 0)
            return lbl_801E6FB8;
        return lbl_801E6F98;
    }
}
