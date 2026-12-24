// CRI MPS/GC decoder getters (.text 0x801B5B38..0x801B5C74). Surrounding
// range: CRI middleware (docs/CENSUS.md). Flags: cflags_engine in
// configure.py (GC/2.7). `self` is reached by fixed byte offsets.

extern "C" {
int fn_801B57D4(void* self, int code);
int fn_801B7C28(void* self);

// Retail fn_801B5B38: the two words at +0x284/+0x288.
int fn_801B5B38(void* self, int* a, int* b) {
    char* s = (char*)self;
    if (fn_801B7C28(self) != 0) return fn_801B57D4(0, (int)0xFF03020E);
    *a = *(int*)(s + 0x284);
    *b = *(int*)(s + 0x288);
    return 0;
}

// Retail fn_801B5BAC: VBV buffer size in bytes, VBV delay (90 kHz) and the
// bytes that arrive in that delay at the stream's bit rate (in units of 400
// bit/s), or -1 when the rate is the "variable" value 0x3FFFF.
int fn_801B5BAC(void* self, int* size, int* delay, int* bytes) {
    char* s = (char*)self;
    if (fn_801B7C28(self) != 0) return fn_801B57D4(0, (int)0xFF03020F);
    *size = *(int*)(s + 0x27C) << 11;
    *delay = *(int*)(s + 0x28C);
    if (*(int*)(s + 0x278) == 0x3FFFF)
        *bytes = -1;
    else
        *bytes = *(int*)(s + 0x28C) * *(int*)(s + 0x278) / 1800;
    return 0;
}
}
