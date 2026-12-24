// REL unit .text 0x6B644..0x6BC74: queue the per-mode HUD resources on the
// loader; the mode is the word at +0x17C of lbl_1_bss_28B0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef int s32;

extern "C" {
extern char lbl_1_data_D130[];
extern char* lbl_1_bss_28B0;
s32 fn_1_68BBC(void* self, const char* name, const char* key, s32 a, s32 b, s32 c, s32 d, void* cb, s32 e);
}

#define ADD(name, key, bias) fn_1_68BBC(self, name, data + key, 2, bias, 0, 0, 0, 0)

extern "C" void fn_1_6B644(void* self) {
    char* data = lbl_1_data_D130;
    ADD(data + 0x9f4, 0x294, 1);
    switch (*(s32*)(lbl_1_bss_28B0 + 0x17C)) {
    case 2:
    case 3:
    case 4:
        ADD(data + 0xa0c, 0xcc, -16);
        ADD(data + 0xa20, 0xd4, -24);
        ADD(data + 0xa30, 0x20c, 0);
        ADD(data + 0xa48, 0x20c, 0);
        break;
    case 5:
    case 6:
    case 7:
        ADD(data + 0xa58, 0xcc, -16);
        ADD(data + 0xa68, 0xd4, -24);
        ADD(data + 0xa78, 0x20c, 0);
        ADD(data + 0xa8c, 0x20c, 0);
        break;
    case 8:
    case 9:
    case 10:
        ADD(data + 0xaa0, 0xcc, -16);
        ADD(data + 0xab4, 0xcc, -16);
        ADD(data + 0xac8, 0xd4, -24);
        ADD(data + 0xae0, 0xd4, -24);
        ADD(data + 0xaf4, 0x20c, 0);
        ADD(data + 0xb08, 0x30c, 0);
        break;
    case 11:
    case 12:
    case 13:
        ADD(data + 0xb1c, 0xcc, -16);
        ADD(data + 0xb30, 0xd4, -24);
        ADD(data + 0xb44, 0xd4, -24);
        ADD(data + 0xb58, 0x20c, 0);
        ADD(data + 0xb70, 0x20c, 0);
        ADD(data + 0xb84, 0x30c, 0);
        ADD(data + 0xb9c, 0x30c, 0);
        break;
    default:
        ADD(data + 0xbb8, 0xcc, -16);
        ADD(data + 0xbc8, 0xd4, -24);
        ADD(data + 0xbd8, 0xd4, -24);
        ADD(data + 0xb58, 0x20c, 0);
        ADD(data + 0xb84, 0x30c, 0);
        ADD(data + 0xb9c, 0x30c, 0);
        ADD(data + 0xaf4, 0x20c, 0);
        ADD(data + 0xb08, 0x30c, 0);
        ADD(data + 0xa78, 0x20c, 0);
        ADD(data + 0xa8c, 0x20c, 0);
        ADD(data + 0xa30, 0x20c, 0);
        break;
    }
}
