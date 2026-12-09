// Engine unit .text 0x8001B280..0x8001B288: pointer field accessor
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* fn_8001B280(void* self) {
    return *(void**)((char*)self + 0x60);
}
