// REL unit .text 0x59B60..0x59CFC (unidentified race code): character mode
// (0..26) classification helpers and a mode -> name string lookup.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same code as retail where the
// compiler agrees; see the audit rows.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern "C" u8 lbl_1_data_B318[];

extern "C" s32 fn_1_59BB8(s32 m);

extern "C" s32 fn_1_59B60(s32 m) {
    return fn_1_59BB8(m) == 2;
}

extern "C" s32 fn_1_59B8C(s32 m) {
    return fn_1_59BB8(m) == 3;
}

extern "C" s32 fn_1_59BB8(s32 m) {
    if (m != 0xD) {
        if (m < 0xD) {
            if (m < 4) {
                if (m < 1) {
                    return 1;
                }
                return 1;
            }
            if (m < 7) {
                return 2;
            }
            return 3;
        }
        if (m < 0x1B) {
            if (m < 0xF) {
                return 1;
            }
            return 3;
        }
        return 1;
    }
    return 2;
}

extern "C" void* fn_1_59C14(u32 m) {
    u8* b = lbl_1_data_B318;
    switch (m) {
    default:
        return b + 0x47C;
    case 1:
        return b + 0x484;
    case 14:
        return b + 0x490;
    case 9:
        return b + 0x494;
    case 4:
        return b + 0x4A0;
    case 5:
        return b + 0x4A8;
    case 2:
        return b + 0x4B0;
    case 13:
        return b + 0x4B8;
    case 10:
        return b + 0x4BC;
    case 11:
        return b + 0x4C4;
    case 6:
        return b + 0x4CC;
    case 3:
        return b + 0x4D4;
    case 8:
        return b + 0x4DC;
    case 12:
        return b + 0x4E4;
    case 7:
        return b + 0x4EC;
    case 15:
        return b + 0x4F4;
    case 16:
        return b + 0x500;
    case 17:
        return b + 0x50C;
    case 18:
        return b + 0x518;
    case 19:
        return b + 0x528;
    case 20:
        return b + 0x534;
    case 21:
        return b + 0x53C;
    case 22:
    case 23:
        return b + 0x54C;
    case 24:
    case 25:
        return b + 0x55C;
    }
}
