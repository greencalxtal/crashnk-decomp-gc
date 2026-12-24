// main_rel unit .text 0x1322A0-0x133FB4
//
// fn_1_1322A0: key/value parser for one line of the post-race screen config.
// key (r4) is matched against each entry of a key table at lbl_1_data_17A50
// (fn_8003D81C returns 0 on a match). The first matching entry stores its
// value into self (r3) and the function returns 1. Value kinds:
//   F: (f32) fn_8007CCE8(value)   I: fn_8007DEFC(value) (s32)
//   P: sscanf(value, "%f %f", self+off, self+off+4)
//   N: sub-parser fn_1_133FB4 / fn_1_13402C on a sub-table; returns 1 if it
//      matched. Sub-parsers are tried in order and always run.
// Retail reads r4 unchanged for the first lookup (no `mr` before it), so every
// lookup uses the incoming key.

typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

extern "C" {
extern char lbl_1_data_17A50[];

s32 fn_8003D81C(const char* table_key, const char* key);
double fn_8007CCE8(s32 value);
s32 fn_8007DEFC(s32 value);
u8 fn_1_133FB4(char* dst, const char* tbl, const char* key, s32 value);
u8 fn_1_13402C(char* dst, const char* tbl, const char* key, s32 value);
int sscanf(const char* s, const char* fmt, ...);

#define KEYOFF(off) (lbl_1_data_17A50 + (off))
#define MATCH(koff) (fn_8003D81C(KEYOFF(koff), key) == 0)
#define SETF(off, koff)                                       \
    if (MATCH(koff)) {                                        \
        *(f32*)(self + (off)) = (f32)fn_8007CCE8(value);      \
        return 1;                                             \
    }
#define SETI(off, koff)                                       \
    if (MATCH(koff)) {                                        \
        *(s32*)(self + (off)) = fn_8007DEFC(value);           \
        return 1;                                             \
    }
#define SCAN2(off, koff)                                      \
    if (MATCH(koff)) {                                        \
        sscanf((const char*)value, (const char*)KEYOFF(0xBC), \
               self + (off), self + (off) + 4);               \
        return 1;                                             \
    }
#define SUB133FB4(off, koff)                                  \
    if (fn_1_133FB4(self + (off), KEYOFF(koff), key, value) != 0) { \
        return 1;                                             \
    }
#define SUB13402C(off, koff)                                  \
    if (fn_1_13402C(self + (off), KEYOFF(koff), key, value) != 0) { \
        return 1;                                             \
    }

s32 fn_1_1322A0(char* self, const char* key, s32 value) {
    SETF(0x00, 0xDC)
    SETF(0x04, 0xEC)
    SETF(0x08, 0xFC)
    SETF(0x0C, 0x10C)
    SETI(0x10, 0x11C)
    SETI(0x14, 0x13C)
    SETF(0x18, 0x15C)
    SETF(0x1C, 0x170)
    SETI(0x20, 0x184)
    SETI(0x24, 0x1A4)
    SETF(0x28, 0x1C4)
    SCAN2(0x2C, 0x1DC)
    SCAN2(0x44, 0x1F0)
    SETF(0x4C, 0x200)
    SETI(0x50, 0x214)
    SCAN2(0x54, 0x228)
    SCAN2(0x5C, 0x23C)
    SCAN2(0x64, 0x250)
    SCAN2(0x6C, 0x264)
    SUB13402C(0x74, 0x278)
    SUB133FB4(0x80, 0x288)
    SUB133FB4(0x90, 0x29C)
    SCAN2(0xA0, 0x2B0)
    SCAN2(0xA8, 0x2C4)
    SCAN2(0xB0, 0x2D8)
    SCAN2(0xB8, 0x2EC)
    SUB133FB4(0xC0, 0x300)
    SUB133FB4(0xD0, 0x314)
    SUB13402C(0xE0, 0x328)
    SUB13402C(0xEC, 0x340)
    SETI(0xF8, 0x358)
    SETF(0xFC, 0x370)
    SETI(0x100, 0x38C)
    SETF(0x104, 0x3A8)
    SCAN2(0x108, 0x3C4)
    SETI(0x34, 0x3E0)
    SETF(0x38, 0x3F4)
    SCAN2(0x3C, 0x40C)
    SCAN2(0x110, 0x420)
    SCAN2(0x118, 0x42C)
    SETI(0x120, 0x438)
    SETF(0x124, 0x448)
    SCAN2(0x128, 0x458)
    SETI(0x130, 0x468)
    SETF(0x134, 0x478)
    SCAN2(0x138, 0x488)
    SETI(0x140, 0x494)
    SETF(0x144, 0x4A0)
    SETF(0x148, 0x4AC)
    SETF(0x14C, 0x4B8)
    SETF(0x150, 0x4CC)
    SETF(0x154, 0x4DC)
    SUB13402C(0x16C, 0x4EC)
    SETI(0x158, 0x500)
    SETF(0x15C, 0x518)
    SUB13402C(0x160, 0x52C)
    SUB13402C(0x18C, 0x544)
    SETI(0x178, 0x558)
    SETF(0x17C, 0x574)
    SUB13402C(0x180, 0x58C)
    SUB13402C(0x1AC, 0x5A4)
    SUB13402C(0x1B8, 0x5B8)
    SETI(0x198, 0x5C8)
    SETF(0x19C, 0x5E4)
    SUB13402C(0x1A0, 0x600)
    SUB13402C(0x1D8, 0x61C)
    SETI(0x1C4, 0x630)
    SETF(0x1C8, 0x648)
    SUB13402C(0x1CC, 0x660)
    SUB13402C(0x1F8, 0x678)
    SETI(0x1E4, 0x694)
    SETF(0x1E8, 0x6B0)
    SUB13402C(0x1EC, 0x6C8)
    SUB13402C(0x218, 0x6E0)
    SETI(0x204, 0x6F4)
    SETF(0x208, 0x708)
    SUB13402C(0x20C, 0x718)
    SETI(0x224, 0x728)
    SETI(0x228, 0x73C)
    SETI(0x22C, 0x754)
    SUB13402C(0x230, 0x774)
    SETI(0x23C, 0x78C)
    SETF(0x240, 0x7A8)
    SUB13402C(0x244, 0x7C0)
    SUB13402C(0x250, 0x7D8)
    SETI(0x25C, 0x7F8)
    SETF(0x260, 0x818)
    SUB13402C(0x264, 0x834)
    SUB13402C(0x270, 0x854)
    SETI(0x27C, 0x86C)
    SETF(0x280, 0x884)
    SUB13402C(0x284, 0x898)
    SUB13402C(0x290, 0x8AC)
    SETI(0x29C, 0x8C4)
    SETF(0x2A0, 0x8DC)
    SUB13402C(0x2A4, 0x8F0)
    SUB13402C(0x2B0, 0x904)
    SETI(0x2BC, 0x918)
    SETF(0x2C0, 0x92C)
    SUB13402C(0x2C4, 0x940)
    SUB13402C(0x2D0, 0x954)
    SETI(0x2DC, 0x970)
    SETF(0x2E0, 0x98C)
    SUB13402C(0x2E4, 0x9A8)
    SUB13402C(0x2F0, 0x9C4)
    SETI(0x2FC, 0x9E0)
    SETF(0x300, 0x9FC)
    SUB13402C(0x304, 0xA14)
    SUB13402C(0x310, 0xA30)
    SETI(0x31C, 0xA48)
    SETF(0x320, 0xA64)
    SUB13402C(0x324, 0xA7C)
    SUB13402C(0x330, 0xA94)
    SETI(0x33C, 0xAAC)
    SETF(0x340, 0xAC4)
    SUB13402C(0x344, 0xAD8)
    SUB13402C(0x350, 0xAEC)
    SETI(0x35C, 0xB08)
    SETF(0x360, 0xB24)
    SUB13402C(0x364, 0xB40)
    SUB13402C(0x370, 0xB5C)
    SETI(0x37C, 0xB78)
    SETF(0x380, 0xB94)
    SUB13402C(0x384, 0xBAC)
    SETI(0x390, 0xBC4)
    SETF(0x394, 0xBE4)
    SUB13402C(0x398, 0xC00)
    SETI(0x3A4, 0xC1C)
    SETF(0x3A8, 0xC40)
    SUB13402C(0x3AC, 0xC60)
    SUB13402C(0x3B8, 0xC80)
    SUB13402C(0x3C4, 0xC94)
    SETF(0x3D0, 0xCAC)
    SUB13402C(0x3D4, 0xCC0)
    SUB13402C(0x3E0, 0xCD8)
    SUB13402C(0x3EC, 0xCEC)
    SUB13402C(0x400, 0xD00)
    SUB13402C(0x40C, 0xD18)
    SETI(0x418, 0xD30)
    SETF(0x41C, 0xD48)
    SUB13402C(0x420, 0xD60)
    SUB13402C(0x42C, 0xD78)
    SUB13402C(0x438, 0xD98)
    SUB13402C(0x444, 0xDB8)
    SCAN2(0x3F8, 0xDDC)
    return 0;
}
}
