// REL unit .text 0x103858..0x1039C8 (game audio): a name lookup over the
// driver's entry list, and a line parser that strips whitespace in place and
// reads one or two floats. Equivalent C, not matching: names are placeholders.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define AT(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern u8 lbl_1_data_15888[];

int sscanf(const char* str, const char* fmt, ...);
int strcmp(const char* a, const char* b);
char* strstr(const char* a, const char* b);
}

extern "C" {

// Return the entry whose name (a string at +0x14) equals name, or 0.
void* fn_1_103858(void* self, const char* name) {
    void** arr = AT(self, 0x2D0, void**);
    s32 count = AT(self, 0x2D4, s32);
    for (s32 i = 0; i < count; i++) {
        if (strcmp((const char*)arr[i] + 0x14, name) == 0) {
            return arr[i];
        }
    }
    return 0;
}

// Drop spaces, tabs, CR and LF from buf in place: each hit shifts the tail
// left by one, and the scan then continues one byte further on (retail
// behaviour, kept). Then read out[0] and out[1] if the "pair" format matches,
// else out[0] alone with out[1] = 0.0f.
void fn_1_1038D8(char* buf, void* out) {
    const char* fmtPair = (const char*)lbl_1_data_15888 + 0x254;
    const char* fmtPairRead = (const char*)lbl_1_data_15888 + 0x258;
    const char* fmtSingle = (const char*)lbl_1_data_15888 + 0x260;
    s32 k = 0;
    for (char* src = buf; *src != 0; src++, k++) {
        char c = *src;
        if (c == ' ' || c == 9 || c == 13 || c == 10) {
            for (s32 p = k; buf[p] != 0; p++) {
                buf[p] = buf[p + 1];
            }
        }
    }
    if (strstr(buf, fmtPair) != 0) {
        sscanf(buf, fmtPairRead, (u8*)out + 4, out);
        return;
    }
    sscanf(buf, fmtSingle, out);
    AT(out, 0x4, float) = 0.0f;
}

}
