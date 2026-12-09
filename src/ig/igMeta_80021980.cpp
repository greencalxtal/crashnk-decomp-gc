// Engine unit .text 0x80021980..0x80021988: halfword field accessor
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" unsigned short fn_80021980(void* self) {
    return *(unsigned short*)((char*)self + 0x14);
}
