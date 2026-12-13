// REL unit .text 0x22F00..0x236D8 (inside auto/tu_022f00): the per-frame
// controller update. Six functions:
//   fn_1_22F00  poll the four SI ports, translate them into the four 0x54-byte
//               port records and the pressed-bit mask
//   fn_1_2341C  per-port time accumulator and button-hold filter
//   fn_1_234EC  dispatch the latched port events for one port kind
//   fn_1_235F4  port active flag
//   fn_1_23614  two analog values of one port sub-channel
//   fn_1_23668  one analog value or one digital button bit
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The structures are inferred from the offsets retail
// reads and writes (the port record is 0x54 bytes: state word at +4, button
// halfword at +8, ten floats +0xC..+0x28 and +0x34/+0x38, flags, latches at
// +0x30/+0x3C, a counter at +0x40, handles at +0x44/+0x48/+0x50).
// fn_1_2341C is called with &port + 4 and touches the float at +0x50 from
// there, i.e. port + 0x54 (the next record's first word) - reproduced as is.
// Names are local placeholders.

#include "ig/ig_object.h"

typedef void (*FnV)(void*);
typedef void (*FnVf)(void*, igS32, igF32, igF32);
typedef void (*FnVu)(void*, igS32, igU8);

#define VT(obj) (*(void***)(obj))

// One SI port record, 0x54 bytes.
struct Port {
    igU8 _00[4];
    igU32 state04;   // 0x04
    igU16 buttons08; // 0x08
    igU8 _0A[2];
    igF32 f0C;  // 0x0C
    igF32 f10;  // 0x10
    igF32 f14;  // 0x14
    igF32 f18;  // 0x18
    igF32 f1C;  // 0x1C
    igF32 f20;  // 0x20
    igF32 f24;  // 0x24
    igF32 f28;  // 0x28
    igU8 b2C;   // 0x2C
    igU8 _2D[3];
    igU8 b30;  // 0x30
    igU8 _31[3];
    igF32 f34;  // 0x34
    igF32 f38;  // 0x38
    igU8 b3C;   // 0x3C
    igU8 b3D;   // 0x3D
    igU8 _3E[2];
    igU32 n40;  // 0x40
    igU32 h44;  // 0x44
    igU32 h48;  // 0x48
    igU8 _4C[4];
    igU32 h50;  // 0x50
};

struct Self {
    Port ports[4];  // 0x00..0x150
    igU8 _150[8];
    igU8 b158;  // 0x158
    igU8 b159;  // 0x159
    igU8 b15A;  // 0x15A
    igU8 _15B;
    igU8 area15C[4];  // 0x15C
};

// The 12-byte controller block initialised by fn_80174784.
struct PadFull {
    igU16 buttons;  // +0
    igS8 s2;        // +2
    igS8 s3;        // +3
    igS8 s4;        // +4
    igS8 s5;        // +5
    igU8 a6;        // +6
    igU8 a7;        // +7
    igU8 a8;        // +8
    igU8 a9;        // +9
    igS8 status;    // +10
    igU8 _0B;
};

// The 10-byte controller block initialised by fn_80082DE4.
struct PadShort {
    igU16 buttons;  // +0
    igS8 s2;        // +2
    igS8 s3;        // +3
    igU8 a4;        // +4
    igU8 a5;        // +5
    igU8 a6;        // +6
    igU8 a7;        // +7
    igU8 a8;        // +8
    igS8 status;    // +9
};

// The view fn_1_2341C gets of a port record: &port + 4.
struct PortSub {
    igU8 _00[4];
    igU16 flags08;  // +0x04 (port +0x08)
    igU8 _06[0x22];
    igU8 b2C;   // +0x28 (port +0x2C)
    igU8 _29[0x27];
    igF32 f54;  // +0x50 (port +0x54)
};

extern "C" {
extern void* lbl_1_bss_84C0;

igS32 SIProbe(igS32 chan);
void fn_80082C90(igU32 handle);
void fn_800831E4(igU32 handle);
void fn_80082AC8(igS32 chan, igU32* handle);
void fn_80082DE4(PadShort* pads);
void fn_80174784(PadFull* pads);
void fn_8017446C(igU32 mask);

void fn_1_22F00(Self* self);
void fn_1_2341C(void* unused, PortSub* port);
void fn_1_234EC(Self* self, igS32 which);
igU8 fn_1_235F4(Self* self, igS32 index);
void fn_1_23614(Self* self, igS32 index, igS32 sub, igF32* out0, igF32* out1);
igF32 fn_1_23668(Self* self, igS32 index, igS32 sub);

void fn_1_238C8(Self* self, igS32 port);
void fn_1_23D5C(void* self, void* pressed, igU32 ticks);
void fn_1_24034(void* self);
void fn_1_236D8(Self* self, igS32 port, igF32 a, igF32 b);
void fn_1_23720(Self* self, igS32 port, igF32 a, igF32 b);
void fn_1_237D0(Self* self, igS32 port, igU8 a);
void fn_1_23810(Self* self, igS32 port, igU8 a);
}

extern "C" void fn_1_22F00(Self* self) {
    igS32 probe[4];
    PadFull full[4];
    PadShort pad[4];
    igU32 pressed = 0;

    fn_80174784(full);
    fn_80082DE4(pad);

    for (igS32 i = 0; i < 4; i++) {
        Port* p = &self->ports[i];
        PadShort* ps = &pad[i];
        PadFull* pf = &full[i];

        if (ps->status == -1 && p->h44 != 0xFFFFFFFFu) {
            fn_80082C90(p->h44);
            fn_800831E4(p->h48);
            fn_800831E4(p->h50);
            p->h44 = 0xFFFFFFFFu;
        }

        igS32 r = SIProbe(i);
        probe[i] = r;

        igU8 notify;
        if (r == (igS32)0x08000000) {
            p->state04 = 1;
            if (p->h44 == 0xFFFFFFFFu) {
                fn_80082AC8(i, &p->h44);
                ps->status = 0;
                fn_1_238C8(self, i);
                p->b2C = 0;
            } else {
                p->b2C = ps->status == 0;
                if (p->b2C) {
                    p->f1C = (igF32)ps->a7 / 255.0f;
                    p->f20 = (igF32)ps->a8 / 255.0f;
                    p->f24 = (igF32)ps->a4 / 255.0f;
                    p->f28 = (igF32)ps->a5 / 255.0f;
                    p->buttons08 = ps->buttons;
                    p->f0C = (igF32)ps->s3 * (1.0f / 128.0f);
                    p->f10 = (igF32)ps->s3 * (1.0f / 128.0f);
                    p->n40++;
                    if (p->n40 > 5) {
                        p->f14 = (ps->s2 & 0x4) ? 0.0f : 1.0f;
                        p->f18 = (ps->s2 & 0x8) ? 0.0f : 1.0f;
                    } else {
                        p->f14 = 0.0f;
                        p->f18 = 0.0f;
                    }
                }
            }
            notify = 0;
        } else if (r == (igS32)0x09000000 || r == (igS32)0x8B100000) {
            p->state04 = 0;
            igS8 status = pf->status;
            p->b2C = status == 0 || status == -3;
            if (p->b2C && status != -3) {
                p->f1C = (igF32)pf->a6 / 255.0f;
                p->f20 = (igF32)pf->a7 / 255.0f;
                p->f24 = (igF32)pf->a8 / 255.0f;
                p->f28 = (igF32)pf->a9 / 255.0f;
                p->buttons08 = pf->buttons;
                p->f0C = (igF32)pf->s2 * (1.0f / 128.0f);
                p->f10 = (igF32)pf->s3 * (1.0f / 128.0f);
                p->f14 = (igF32)pf->s4 * (1.0f / 128.0f);
                p->f18 = (igF32)pf->s5 * (1.0f / 128.0f);
                p->n40++;
            }
            notify = status == -1;
        } else {
            p->b2C = 0;
            p->n40 = 0;
            notify = 1;
        }

        if (notify)
            pressed |= 0x80000000u >> i;

        fn_1_2341C(self, (PortSub*)&p->state04);
    }

    fn_1_234EC(self, 1);
    fn_1_234EC(self, 0);

    if (self->b158) {
        void* a = *(void**)&lbl_1_bss_84C0;
        igU32 ticks = *(igU32*)((char*)*(void**)((char*)a + 0xC) + 8);
        fn_1_23D5C(&self->b159, probe, ticks);
    }
    if (self->b15A)
        fn_1_24034(&self->area15C);
    if (pressed)
        fn_8017446C(pressed);
}

extern "C" void fn_1_2341C(void* unused, PortSub* port) {
    (void)unused;
    if (port->b2C != 0) {
        if ((port->flags08 & 0x200) && (port->flags08 & 0x400) &&
            (port->flags08 & 0x1000)) {
            void* a = *(void**)&lbl_1_bss_84C0;
            igU32 ticks = *(igU32*)((char*)*(void**)((char*)a + 0xC) + 8);
            port->f54 += 0.001f * (igF32)ticks;
        } else {
            port->f54 = 0.0f;
        }
    } else {
        port->f54 = 0.0f;
    }

    if (port->f54 > 0.5f)
        port->flags08 |= 0x80;
    else
        port->flags08 &= ~0x80;
}

extern "C" void fn_1_234EC(Self* self, igS32 which) {
    for (igS32 i = 0; i < 4; i++) {
        Port* p = &self->ports[i];
        if (p->b2C == 0 || (igS32)p->state04 != which)
            continue;
        switch (p->state04) {
        case 0:
            if (p->b30)
                fn_1_236D8(self, i, p->f34, p->f38);
            if (p->b3C)
                fn_1_237D0(self, i, p->b3D);
            break;
        case 1:
            if (p->b30)
                fn_1_23720(self, i, p->f34, p->f38);
            if (p->b3C)
                fn_1_23810(self, i, p->b3D);
            break;
        }
        p->b30 = 0;
        p->b3C = 0;
    }
}

extern "C" igU8 fn_1_235F4(Self* self, igS32 index) {
    if (index >= 4)
        return 0;
    return self->ports[index].b2C;
}

extern "C" void fn_1_23614(Self* self, igS32 index, igS32 sub, igF32* out0,
                           igF32* out1) {
    igF32 f0 = 0.0f;
    igF32 f1 = 0.0f;
    if (index < 4) {
        Port* p = &self->ports[index];
        if (p->b2C != 0) {
            igF32* f = (igF32*)((char*)p + sub * 8);
            f0 = *(igF32*)((char*)f + 0x0C);
            f1 = *(igF32*)((char*)f + 0x10);
        }
    }
    if (out0)
        *out0 = f0;
    if (out1)
        *out1 = f1;
}

extern "C" igF32 fn_1_23668(Self* self, igS32 index, igS32 sub) {
    if (index >= 4)
        return 0.0f;
    Port* p = &self->ports[index];
    if (p->b2C == 0)
        return 0.0f;
    if (sub < 4)
        return *(igF32*)((char*)p + sub * 4 + 0x1C);
    if (p->buttons08 & (1 << (sub - 4)))
        return 1.0f;
    return 0.0f;
}
