// Engine unit .text 0x8001D248..0x8001D258: two pointer field accessors
// (2 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* fn_8001D248(void* self) {
    return *(void**)((char*)self + 0x394);
}

extern "C" void* fn_8001D250(void* self) {
    return *(void**)((char*)self + 0x398);
}
