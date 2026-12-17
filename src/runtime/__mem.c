typedef unsigned int u32;

void fn_8000DE90(void* dest, int val, u32 count);

__declspec(section ".init") static void __fill_mem(void* dest, int val, u32 count);

__declspec(section ".init") void* memset(void* dest, int val, u32 count) {
    __fill_mem(dest, val, count);
    return dest;
}

__declspec(section ".init") static void __fill_mem(void* dest, int val, u32 count) {
    char* cdest = (char*)dest;
    u32 cval = (unsigned char)val;
    int* idest = (int*)dest;
    int r0;
    cdest--;
    if (count >= 0x20) {
        r0 = ~(int)(cdest)&3;
        if (r0) {
            count -= r0;
            do {
                *++cdest = cval;
            } while (--r0);
        }
        if (cval) {
            cval = (cval << 0x18) | (cval << 0x10) | (cval << 0x8) | cval;
        }
        r0 = count >> 5;
        idest = (int*)(cdest - 3);
        if (r0) {
            do {
                idest[1] = cval;
                --r0;
                idest[2] = cval;
                idest[3] = cval;
                idest[4] = cval;
                idest[5] = cval;
                idest[6] = cval;
                idest[7] = cval;
                *(idest += 8) = cval;
            } while (r0);
        }
        r0 = (count >> 2) & 7;
        if (r0) {
            do {
                *++idest = cval;
            } while (--r0);
        }
        cdest = (char*)idest + 3;
        count &= 3;
    }
    if (count) {
        do {
            *++cdest = cval;
        } while (--count);
    }
}

__declspec(section ".init") void* memcpy(void* dest, const void* src, u32 count) {
    const char* csrc = (const char*)src;
    char* cdest = (char*)dest;
    if (src >= dest) {
        csrc--;
        cdest--;
        count++;
        while (--count) {
            *++cdest = *++csrc;
        }
    } else {
        csrc += count;
        cdest += count;
        count++;
        while (--count) {
            *--cdest = *--csrc;
        }
    }
    return dest;
}

// Second memset copy (docs/MSL_TRANSFER.md): same wrapper shape as memset
// above, but calls the .text copy of __fill_mem at 0x8000DE90. Its only
// retail caller (TRK buffer init at 0x8000A548) passes (ptr + 0x10, 0, 0x880).
__declspec(section ".init") void* fn_80003238(void* dest, int val, u32 count) {
    fn_8000DE90(dest, val, count);
    return dest;
}

// Forward-only byte copy: the src >= dest branch of memcpy above, standalone
// (no direction test). TRK callers pass (dest, src, count) and ignore the
// return value, but retail keeps dest in r3 throughout, so it returns dest.
__declspec(section ".init") void* fn_80003268(void* dest, const void* src, u32 count) {
    const char* csrc = (const char*)src;
    char* cdest = (char*)dest;
    csrc--;
    cdest--;
    count++;
    while (--count) {
        *++cdest = *++csrc;
    }
    return dest;
}
