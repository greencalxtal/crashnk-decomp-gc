// main_rel unit .text 0x83148-0x831A8
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same loads, sign extensions and
// stores as retail; the struct fields go through byte offsets like the other equivalent units.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define PTR_BYTES(p, off) ((u8*)(p) + (off))

extern "C" {
char* strncpy(char* dst, const char* src, unsigned long n);
}

// Four signed bytes at self+0x100..0x103 go to the four out-parameters.
extern "C" s32 fn_1_83148(void* self, s32* out0, s32* out1, s32* out2, s32* out3) {
    s32 b0 = (s8)*PTR_BYTES(self, 0x100);
    s32 b1 = (s8)*PTR_BYTES(self, 0x101);
    s32 b2 = (s8)*PTR_BYTES(self, 0x102);
    s32 b3 = (s8)*PTR_BYTES(self, 0x103);
    *out0 = b0;
    *out1 = b1;
    *out2 = b2;
    *out3 = b3;
    return 1;
}

// Copies up to 0x20 bytes of src into self+0x68.
extern "C" void fn_1_83180(void* self, const char* src) {
    strncpy((char*)PTR_BYTES(self, 0x68), src, 0x20);
}
