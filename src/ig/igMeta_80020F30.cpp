// Engine unit .text 0x80020F30..0x80020F3C: accessor of a 32-bit field read as
// 16 bits (1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" unsigned short fn_80020F30(void* self) {
    return (unsigned short)*(unsigned*)((char*)self + 0x34);
}
