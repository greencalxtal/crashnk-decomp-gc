// Engine unit .text 0x8001EC48..0x8001EC88: two forwarding wrappers
// (2 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* fn_80073644(unsigned int);
extern "C" void free(void* ptr);

extern "C" void* fn_8001EC48(unsigned int nb) {
    return fn_80073644(nb);
}

extern "C" void fn_8001EC68(void* ptr) {
    free(ptr);
}
