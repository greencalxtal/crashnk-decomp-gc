// Engine unit .text 0x8006EF34..0x8006EF44: two constant getters,
// fn_8006EF34 (0x1000) and fn_8006EF3C (0x10000).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" int fn_8006EF34() {
    return 0x1000;
}

extern "C" int fn_8006EF3C() {
    return 0x10000;
}
