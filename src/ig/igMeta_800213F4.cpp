// Engine unit .text 0x800213F4..0x80021454: parse two numbers from a string
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// sscanf fills two ints; the first is stored (truncated) through `out` and the
// second is returned. The declaration order of the two locals is what puts
// them on the retail stack slots (&v0 at +8, &v1 at +0xC).

extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" char lbl_801F13E0[];

extern "C" int fn_800213F4(void* unused, unsigned char* out, char* str) {
    int v1 = 0;
    int v0 = 0;
    sscanf(str, lbl_801F13E0, &v0, &v1);
    *out = v0;
    return v1;
}
