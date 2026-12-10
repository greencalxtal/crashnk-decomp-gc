// Engine unit .text 0x8006A980..0x8006A9A4: forwards a float argument to the
// variadic print helper (fn_8006A980). Flags: cflags_engine (GC/2.7).

extern "C" void fn_8006A9FC(float, ...);

extern "C" void fn_8006A980(float value) {
    fn_8006A9FC(value);
}
