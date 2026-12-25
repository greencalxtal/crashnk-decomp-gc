// ig unit .text 0x800C008C-0x800C1628: TEV stage state setters and
// fn_800C01DC, which sends the state of a stage to the visual context.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

struct GXColor {
    igU8 r, g, b, a;
};

extern "C" {
void GXSetTevColor(int id, GXColor color);
extern const igS32 lbl_801E72F8[4]; // alpha input of a source
extern const igS32 lbl_801E7308[4]; // color input of a source
extern igS8 lbl_8023A458[];         // includes function-static flags and their guards
extern GXColor lbl_80209FE0;
extern GXColor lbl_80209FE4;
void fn_800C01DC(struct igTevState* self, igS32 stage);
}

struct igTevState {
    igU8 _00[0x14];
    void* _14; // visual context, called through its vtable
    igS8 alphaSource[16][2]; // 0x18
    igS8 alphaEnable[16];    // 0x38
    igS8 alphaMode[16];      // 0x48
    igS8 colorSource[16][2]; // 0x58
    igS8 colorEnable[16];    // 0x78
    igS8 colorMode[16];      // 0x88
};

extern "C" void fn_800C008C(igTevState* self, igS32 stage, igS32 channel, igS8 value) {
    switch (channel) {
    case 1:
        self->alphaEnable[stage] = value;
        break;
    case 0:
        self->colorEnable[stage] = value;
        break;
    case 2:
        self->alphaEnable[stage] = value;
        self->colorEnable[stage] = value;
        break;
    }
    fn_800C01DC(self, stage);
}

extern "C" void fn_800C00F4(igTevState* self, igS32 stage, igS32 channel, igS8 value) {
    switch (channel) {
    case 1:
        self->alphaMode[stage] = value;
        break;
    case 0:
        self->colorMode[stage] = value;
        break;
    case 2:
        self->alphaMode[stage] = value;
        self->colorMode[stage] = value;
        break;
    }
    fn_800C01DC(self, stage);
}

extern "C" void fn_800C015C(igTevState* self, igS32 stage, igS32 channel, igS32 input, igS8 value) {
    switch (channel) {
    case 1:
        self->alphaSource[stage][input] = value;
        break;
    case 0:
        self->colorSource[stage][input] = value;
        break;
    case 2:
        self->alphaSource[stage][input] = value;
        self->colorSource[stage][input] = value;
        break;
    }
    fn_800C01DC(self, stage);
}

#define CTX self->_14
#define VFN(off, type) ((type)(*(void***)CTX)[(off) / 4])
#define CALL1(off, a) VFN(off, void (*)(void*, igS32, igS32))(CTX, stage, a)
#define CALL4(off, a, b, c, d) VFN(off, void (*)(void*, igS32, igS32, igS32, igS32, igS32))(CTX, stage, a, b, c, d)

// Writes the two TEV stages state (alpha, then color) of one stage to the context.
extern "C" void fn_800C01DC(igTevState* self, igS32 stage) {
    igS32 a0 = self->alphaSource[stage][0];
    igS32 a1 = self->alphaSource[stage][1];
    igS32 c0 = self->colorSource[stage][0];
    igS32 c1 = self->colorSource[stage][1];
    igU8 any2 = a0 == 2 || a1 == 2 || c0 == 2 || c1 == 2;
    igU8 any1 = a0 == 1 || a1 == 1 || c0 == 1 || c1 == 1;
    igS32 alpha0 = lbl_801E72F8[a0];
    igS32 alpha1 = lbl_801E72F8[a1];
    igS32 color0 = lbl_801E7308[c0];
    igS32 color1 = lbl_801E7308[c1];

    if (any2 && !any1) {
        CALL1(0x448, 2);
    } else if (any1 && !any2) {
        CALL1(0x448, 1);
    } else if (any2 && any1) {
        if (!lbl_8023A458[0x206]) {
            lbl_8023A458[0x205] = 0;
            lbl_8023A458[0x206] = 1;
        }
        if (!lbl_8023A458[0x205])
            lbl_8023A458[0x205] = 1;
        CALL1(0x448, 1);
    } else {
        CALL1(0x448, 1);
    }
    CALL1(0x470, 3);
    CALL1(0x468, 3);

    if (!self->alphaEnable[stage]) {
        CALL4(0x458, 7, 7, 7, 3);
        CALL4(0x460, 0, 0, 0, 1);
    } else {
        switch (self->alphaMode[stage]) {
        case 0:
        case 4:
            CALL4(0x458, 7, 7, 7, alpha0);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 1:
            CALL4(0x458, 7, alpha0, alpha1, 7);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 2:
            CALL4(0x458, alpha0, 7, 7, alpha1);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 3:
            CALL4(0x458, alpha0, 7, 7, alpha1);
            CALL4(0x460, 0, 0, 1, 1);
            break;
        case 5:
            CALL4(0x458, 7, 7, 7, alpha1);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 6:
            CALL4(0x458, 7, alpha0, alpha1, 7);
            CALL4(0x460, 0, 1, 0, 1);
            break;
        case 7:
            CALL4(0x458, 7, alpha0, alpha1, 7);
            CALL4(0x460, 0, 2, 0, 1);
            break;
        case 8:
            CALL4(0x458, alpha0, 7, 7, alpha1);
            CALL4(0x460, 2, 0, 0, 1);
            break;
        case 9:
            CALL4(0x458, alpha0, 7, 7, alpha1);
            CALL4(0x460, 2, 1, 0, 1);
            break;
        case 10:
            CALL4(0x458, alpha1, 7, alpha0, alpha0);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 11:
            CALL4(0x458, alpha0, alpha1, 4, 7);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 12:
            CALL4(0x458, alpha0, alpha1, 3, 7);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 14:
            if (!lbl_8023A458[0x208]) {
                lbl_8023A458[0x207] = 0;
                lbl_8023A458[0x208] = 1;
            }
            if (!lbl_8023A458[0x207])
                lbl_8023A458[0x207] = 1;
            CALL4(0x458, 7, 7, 7, 3);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 13:
            if (!lbl_8023A458[0x20A]) {
                lbl_8023A458[0x209] = 0;
                lbl_8023A458[0x20A] = 1;
            }
            if (!lbl_8023A458[0x209])
                lbl_8023A458[0x209] = 1;
            CALL4(0x458, 7, 7, 7, 3);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        case 26:
        default:
            CALL4(0x458, 7, 7, 7, 3);
            CALL4(0x460, 0, 0, 0, 1);
            break;
        }
    }

    CALL1(0x468, 3);
    if (!lbl_8023A458[0x20C]) {
        lbl_8023A458[0x20B] = 1;
        lbl_8023A458[0x20C] = 1;
    }
    if (!lbl_8023A458[0x20E]) {
        lbl_8023A458[0x20D] = 0;
        lbl_8023A458[0x20E] = 1;
    }
    if (!lbl_8023A458[0x210]) {
        lbl_8023A458[0x20F] = 0;
        lbl_8023A458[0x210] = 1;
    }
    if (!self->colorEnable[stage]) {
        CALL4(0x440, 0x12, 0x12, 0x12, 0x12);
        CALL4(0x450, 0, 0, 0, 1);
    } else {
        switch (self->colorMode[stage]) {
        case 0:
        case 4:
            CALL4(0x440, 0x12, 0x12, 0x12, color0);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 1:
            CALL4(0x440, 0x12, color0, color1, 0x12);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 2:
            CALL4(0x440, color0, 0x12, 0x12, color1);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 3:
            CALL4(0x440, color0, 0x12, 0x12, color1);
            CALL4(0x450, 0, 0, 1, 1);
            break;
        case 5:
            CALL4(0x440, 0x12, 0x12, 0x12, color1);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 6:
            CALL4(0x440, 0x12, color0, color1, 0x12);
            CALL4(0x450, 0, 1, 0, 1);
            break;
        case 7:
            CALL4(0x440, 0x12, color0, color1, 0x12);
            CALL4(0x450, 0, 2, 0, 1);
            break;
        case 8:
            CALL4(0x440, color0, 0x12, 0x12, color1);
            CALL4(0x450, 2, 0, 0, 1);
            break;
        case 9:
            CALL4(0x440, color0, 0x12, 0x12, color1);
            CALL4(0x450, 2, 1, 0, 1);
            break;
        case 10:
            CALL4(0x440, color1, 0x12, color0, color0);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 11:
            CALL4(0x440, color0, color1, 0xC, 0x12);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 12:
            CALL4(0x440, color0, color1, 7, 0x12);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 14:
            CALL4(0x440, color1, 0x12, 0xE, color0);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 13:
            CALL4(0x440, 0x12, 0xE, color1, color0);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 15:
            CALL4(0x440, 0x12, 0x12, 0x12, color0);
            CALL4(0x450, 1, 0, 0, 0);
            CALL1(0x468, 0);
            break;
        case 16:
            CALL4(0x440, color0, 0x12, 0x12, 0);
            CALL4(0x450, 1, 3, 1, 0);
            CALL1(0x468, 0);
            break;
        case 17:
            CALL4(0x440, 0x12, 0, 3, 0x12);
            CALL4(0x450, 0, 1, 0, 1);
            break;
        case 18:
            CALL4(0x440, 0x12, 0x12, 0x12, color0);
            CALL4(0x450, 0, 0, 0, 1);
            CALL1(0x468, 0);
            break;
        case 19:
            if (lbl_8023A458[0x20B]) {
                CALL4(0x440, 0, color0, 0xF, 0x12);
                CALL4(0x450, 0, 0, 4, 1);
            } else {
                GXColor color = lbl_80209FE0;
                GXSetTevColor(2, color);
                if (lbl_8023A458[0x20D]) {
                    CALL4(0x440, 0x12, 1, 0, 0x12);
                } else if (lbl_8023A458[0x20F]) {
                    CALL4(0x440, 0x12, 1, color0, 0x12);
                }
                CALL4(0x450, 0, 0, 0, 1);
            }
            CALL1(0x468, 0);
            break;
        case 20:
            if (lbl_8023A458[0x20B]) {
                CALL4(0x440, 0, color0, 0xF, 0x12);
                CALL4(0x450, 0, 0, 2, 1);
            } else {
                GXColor color = lbl_80209FE4;
                GXSetTevColor(2, color);
                if (lbl_8023A458[0x20D]) {
                    CALL4(0x440, 0x12, 1, 0, 0x12);
                } else if (lbl_8023A458[0x20F]) {
                    CALL4(0x440, 0x12, 1, color0, 0x12);
                }
                CALL4(0x450, 0, 0, 0, 1);
            }
            CALL1(0x468, 0);
            break;
        case 21:
            CALL4(0x440, 0x12, 0, 0xF, 2);
            CALL4(0x450, 0, 0, 0, 1);
            CALL1(0x468, 1);
            break;
        case 22:
            if (lbl_8023A458[0x20B]) {
                CALL4(0x440, 0x12, color0, 1, 0x12);
            } else if (lbl_8023A458[0x20D] || lbl_8023A458[0x20F]) {
                CALL4(0x440, 0x12, 0x12, 0x12, 0);
            }
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 23:
            CALL4(0x440, 0x12, color0, 0, color1);
            CALL4(0x450, 0, 0, 0, 1);
            break;
        case 24:
            CALL4(0x440, 0x12, 0, color0, 0x12);
            CALL4(0x450, 0, 0, 0, 1);
            CALL1(0x468, 0);
            break;
        case 25:
            CALL4(0x440, 0xF, color0, 0, 0x12);
            CALL4(0x450, 0, 0, 0, 1);
            CALL1(0x468, 1);
            break;
        case 26:
            CALL4(0x440, color0, 0x12, 0, 0x12);
            CALL4(0x450, 0, 0, 0, 1);
            CALL1(0x468, 0);
            break;
        }
    }
}
