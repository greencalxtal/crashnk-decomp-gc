// CRI unit .text 0x801BD704-0x801BD824: a plane-size setup (fn_801BD704) and
// the two dispatch-table fills (fn_801BD798). `self` is the CRI work struct;
// fields are reached by byte offset because the layout is not recovered.

extern "C" void fn_801B85A0(void);
extern "C" void fn_801B86D0(void);
extern "C" void fn_801B8ABC(void);
extern "C" void fn_801B8DEC(void);
extern "C" void fn_801CA0F4(void);
extern "C" void fn_801CA320(void);
extern "C" void fn_801CA790(void);
extern "C" void fn_801CAC50(void);

typedef void (*CriSlotFn)(void);
extern "C" {
extern CriSlotFn lbl_8027F920[8];
extern CriSlotFn lbl_8027F940[8];
}

// Sizes are rounded to 16-pixel tiles, then the 32-aligned strides are
// stored as shorts. Bit 27 of a tile count is added before halving, as retail.
extern "C" void fn_801BD704(char* self) {
    int a = *(int*)(self + 0x1d0);
    int b = *(int*)(self + 0x1d4);
    int c = *(int*)(self + 0x254);

    int wt = (a + 15) / 16;
    int wt16 = wt * 16;
    int wStride = ((wt16 + 31) / 32) * 32;
    int xw = (((wt >> 27) & 1) + wt16) >> 1;
    int wHalf = ((xw + 31) / 32) * 32;

    int ht = (b + 15) / 16;
    int ht16 = ht * 16;
    int yh = (((ht >> 27) & 1) + ht16) >> 1;

    *(short*)(self + 0x272) = (short)wStride;
    *(short*)(self + 0x270) = (short)wHalf;
    *(int*)(self + 0x26c) = c;
    *(int*)(self + 0x264) = *(int*)(self + 0x26c) + ht16 * wStride;
    *(int*)(self + 0x268) = *(int*)(self + 0x264) + yh * wHalf;
}

// Fills two 8-slot tables of function pointers in .bss. Slots 4..7 mostly
// repeat slots 0..3, as the retail stores do.
extern "C" void fn_801BD798(void) {
    lbl_8027F940[0] = fn_801B8DEC;
    lbl_8027F940[1] = fn_801B86D0;
    lbl_8027F940[2] = fn_801B8ABC;
    lbl_8027F940[3] = fn_801B85A0;
    lbl_8027F940[4] = fn_801B8DEC;
    lbl_8027F940[5] = fn_801B86D0;
    lbl_8027F940[6] = fn_801B8ABC;
    lbl_8027F940[7] = fn_801B8ABC;

    lbl_8027F920[0] = fn_801CAC50;
    lbl_8027F920[1] = fn_801CA320;
    lbl_8027F920[2] = fn_801CA790;
    lbl_8027F920[3] = fn_801CA0F4;
    lbl_8027F920[4] = fn_801CAC50;
    lbl_8027F920[5] = fn_801CA320;
    lbl_8027F920[6] = fn_801CA790;
    lbl_8027F920[7] = fn_801CA790;
}
