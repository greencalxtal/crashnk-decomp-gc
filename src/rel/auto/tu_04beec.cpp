// main_rel unit .text 0x4BEEC-0x4C054
#include "global.h"

extern "C" {
u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
const char* fn_1_9F9C(const char* dict, const char* key);
extern char lbl_1_data_A0B8[];

s32 fn_1_4BEEC(void) {
    fn_1_1A2EDC(0, 0, 1);
    return 1;
}

const char* fn_1_4BF1C(u32 id) {
    char* base = lbl_1_data_A0B8;
    const char* key;
    switch (id) {
    case 0: key = base + 0xEC; break;
    case 1: key = base + 0xF8; break;
    case 2: key = base + 0x104; break;
    case 3: key = base + 0x114; break;
    case 4: key = base + 0x124; break;
    case 5: key = base + 0x134; break;
    case 6: key = base + 0x144; break;
    case 7: key = base + 0x154; break;
    case 8: key = base + 0x164; break;
    case 9: key = base + 0x174; break;
    case 10: key = base + 0x184; break;
    case 11: key = base + 0x194; break;
    case 12: key = base + 0x1A4; break;
    case 13: key = base + 0x1B4; break;
    case 14: key = base + 0x1C4; break;
    case 15: key = base + 0x1D0; break;
    case 16: key = base + 0x1DC; break;
    case 17: key = base + 0x1E8; break;
    case 18: key = base + 0x1F4; break;
    case 19: key = base + 0x200; break;
    case 20: key = base + 0x210; break;
    case 21: key = base + 0x21C; break;
    case 22: key = base + 0x22C; break;
    case 23: key = base + 0x23C; break;
    case 24: key = base + 0x24C; break;
    case 25: key = base + 0x25C; break;
    case 26: key = base + 0x26C; break;
    case 27: key = base + 0x26C; break;
    case 28: key = base + 0x27C; break;
    default: key = base + 0x104; break;
    }
    return fn_1_9F9C(base + 0xDC, key);
}
}
