// Engine unit .text 0x8006F3A4..0x8006F3B8: stores -1 through two out
// parameters and reports success (fn_8006F3A4).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" int fn_8006F3A4(void* self, void* unused, int* a, int* b) {
    *a = -1;
    *b = -1;
    return 1;
}
