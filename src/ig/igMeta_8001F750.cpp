// Engine unit .text 0x8001F750..0x8001F760: two pointer setters of one object
// (2 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8001F750(void* self, void* value) {
    *(void**)((char*)self + 0x8) = value;
}

extern "C" void fn_8001F758(void* self, void* value) {
    *(void**)((char*)self + 0xC) = value;
}
