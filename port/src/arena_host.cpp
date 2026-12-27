// Host-memory stand-in for the arena allocator core fn_8001B618 (DOL
// .text 0x8001B618..0x8001C204, 0xBEC bytes, mwcc slot 0x160).
//
// The retail function is the dlmalloc-derived core of igArenaMemoryPool:
// vf_160(ptr, size, align) allocates when ptr is null, frees when size is
// (igU32)-1 and reallocates otherwise. The port replaces it with the host libc
// and keeps the same interface: every allocation of the pool then comes from
// the host heap. The decompiled unit, src/ig/ig_8001b618.cpp, is left out of
// the port by REPLACED in port/tools/gen_port.py.
//
// The arena block header at payload-4 is emulated for the short form, because
// igArenaMemoryPool::getMemorySize (a matched retail unit) reads it:
//   word +0  size bits 27..8 (payload size, low 20 bits), pool index bits 7..3,
//            bit 0 = long header.
// The host base pointer of the malloc block is kept at payload-8 and the whole
// size at payload-12 (the short header loses it from 1 MB on).

#include <stdlib.h>
#include <string.h>

typedef unsigned int port_u32;

// Effective alignment of the retail allocator: at least the pool default
// (+0x5C), the requested alignment and 8 bytes.
static port_u32 effectiveAlignment(void* pool, port_u32 align) {
    port_u32 def = *(unsigned short*)((char*)pool + 0x5C);
    if (def > align)
        align = def;
    if (align < 8)
        align = 8;
    return align;
}

extern "C" void* fn_8001B618(void* pool, void* ptr, port_u32 size, port_u32 align) {
    align = effectiveAlignment(pool, align);

    if (size == 0xFFFFFFFFu) { // free
        if (ptr != 0) {
            void* base = *(void**)((char*)ptr - 8);
            free(base);
        }
        return 0;
    }

    if (ptr == 0) { // allocate
        char* raw = (char*)malloc((size_t)size + align + 12);
        if (raw == 0)
            return 0;
        // Align the payload, keeping room for size, base and header.
        unsigned long p = ((unsigned long)raw + 12 + align - 1) & ~(unsigned long)(align - 1);
        *(port_u32*)(p - 12) = size;
        *(void**)(p - 8) = raw;
        // Short header: payload size, and the pool's index (pool +0x64 holds the
        // id from fn_8004E494) in bits 7..3, which fn_8001B060 looks up.
        port_u32 index = *(port_u32*)((char*)pool + 0x64) >> 1;
        *(port_u32*)(p - 4) = ((size << 8) & 0x0FFFFF00u) | ((index & 0x1Fu) << 3);
        // As at the end of the retail function: fn_80019D24 (calloc) relies on it.
        port_u32 flags = *(port_u32*)((char*)pool + 0x70);
        if (flags & 2)
            memset((void*)p, 0xCD, size);
        else if (flags & 4)
            memset((void*)p, 0, size);
        return (void*)p;
    }

    // realloc
    port_u32 oldSize = *(port_u32*)((char*)ptr - 12);
    void* fresh = fn_8001B618(pool, 0, size, align);
    if (fresh == 0)
        return 0;
    memcpy(fresh, ptr, oldSize < size ? oldSize : size);
    fn_8001B618(pool, ptr, 0xFFFFFFFFu, align);
    return fresh;
}
