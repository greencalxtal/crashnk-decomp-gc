// Host-memory stand-in for the arena allocator core fn_8001B618 (DOL
// .text 0x8001B618..0x8001C204, 0xBEC bytes, mwcc slot 0x160).
//
// The retail function is the dlmalloc-derived core of igArenaMemoryPool:
// vf_160(ptr, size, align) allocates when ptr is null, frees when size is
// (igU32)-1 and reallocates otherwise. It is not decompiled yet (it is a
// 0xBEC-byte function), so the port replaces it with the host libc and keeps
// the same interface: every allocation of the pool then comes from the host
// heap. This is a PORT-ONLY replacement, not a decompiled unit: the GameCube
// build still links the retail object, and docs/EQUIVALENT.md / port/README.md
// record it.
//
// The arena block header at payload-4 is emulated for the short form, because
// igArenaMemoryPool::getMemorySize (a matched retail unit) reads it:
//   word +0  size bits 27..8 (payload size, low 20 bits), bit 0 = long header.
// The host base pointer of the malloc block is kept at payload-8.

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
        char* raw = (char*)malloc((size_t)size + align + 8);
        if (raw == 0)
            return 0;
        // Align the payload, keeping room for base (payload-8) and header
        // (payload-4).
        unsigned long p = ((unsigned long)raw + 8 + align - 1) & ~(unsigned long)(align - 1);
        *(void**)(p - 8) = raw;
        *(port_u32*)(p - 4) = (size << 8) & 0x0FFFFF00u; // short header, payload size
        return (void*)p;
    }

    // realloc
    port_u32 oldSize = (*(port_u32*)((char*)ptr - 4) >> 8) & 0xFFFFFu;
    void* fresh = fn_8001B618(pool, 0, size, align);
    if (fresh == 0)
        return 0;
    memcpy(fresh, ptr, oldSize < size ? oldSize : size);
    fn_8001B618(pool, ptr, 0xFFFFFFFFu, align);
    return fresh;
}
