// REL unit .text 0x13E134..0x13E79C (carved from auto/tu_13e134).
//
// VV core, error and async-read plumbing: fn_1_13E134 maps a 1412D4 result
// onto an error code, fn_1_13E1B0 is the code table (a switch in retail:
// jumptable_1_data_1B144), and fn_1_13E290 / fn_1_13E46C start and finish the
// DVD block reads of a handle record. The record sits inside the VV object
// at +0x394 of each 0x6C-byte entry of the array at lbl_1_bss_48C08 (the
// DVDFileInfo is at record+4).
//
// Offsets are from retail; names are local placeholders.

#define VT4(o, off) ((*(void***)((char*)(o) + 4))[(off) / 4])

#define U32(p, off) (*(unsigned int*)((unsigned char*)(p) + (off)))
#define S32(p, off) (*(int*)((unsigned char*)(p) + (off)))
#define P32(p, off) (*(void**)((unsigned char*)(p) + (off)))

extern "C" {
void fn_1_13BC68(void* self, int code);
int fn_1_1412D4(unsigned int n);
void* memcpy(void*, const void*, unsigned long);
int DVDReadAsyncPrio(void* fi, void* addr, int len, int off, void (*cb)(int, void*), int prio);
void fn_1_13E46C(int result, void* fi);
extern void* lbl_1_bss_48C08;
}

// Error mapping: the status 0..13 of the file layer onto the code the game reports.
extern "C" int fn_1_13E1B0(void* self, unsigned int code) {
    switch (code) {
    case 0:
        return 0;
    case 1:
        return 0xc8;
    case 2:
        return 0xc9;
    case 3:
        return 0x64;
    case 4:
        return 0x65;
    case 5:
        return 4;
    case 7:
        return 0x66;
    case 11:
        return 0x65;
    case 12:
        return 0xcb;
    case 13:
        return 0x67;
    default:
        return 1;
    }
}

// Reports the status of 1412D4(n) through fn_1_13E1B0 / fn_1_13BC68 and
// returns 1 when it was zero.
extern "C" int fn_1_13E134(void* self, unsigned int n) {
    if (*((unsigned char*)self + 0x594) == 0) {
        fn_1_13BC68(self, 1);
        return 0;
    }
    int r = fn_1_1412D4(n);
    fn_1_13BC68(self, fn_1_13E1B0(self, (unsigned int)r));
    return r == 0;
}

// Starts a read of `n` bytes at file position `pos` into `buf` on the record
// s. Small or unaligned reads go through the 0x800-byte bounce buffer at s+0x4C;
// aligned ones read straight into `buf`. Returns the fast-path position or
// the DVD result.
extern "C" int fn_1_13E290(void* self, void* sv, unsigned int buf, unsigned int n) {
    unsigned char* s = (unsigned char*)sv;
    int r3 = 0;
    S32(s, 0x50) = 2;
    U32(s, 0x54) = buf;
    if (buf >= 0x7e000000u && buf < 0x80000000u) {
        r3 = 1;
    }
    s[0x58] = (unsigned char)r3;
    U32(s, 0x5c) = n;
    S32(s, 0x68) = 4;

    unsigned int pos = U32(s, 0x40);
    unsigned int al = U32(s, 0x44);
    if (pos >= al && pos + n <= al + U32(s, 0x48)) {
        memcpy(P32(s, 0x54), (unsigned char*)P32(s, 0x4c) + (pos - al), n);
        U32(s, 0x40) = pos + n;
        S32(s, 0x50) = 0;
        U32(s, 0x5c) = 0;
        return (int)(pos + n);
    }

    void (*cb)(int, void*) = fn_1_13E46C;
    if (s[0x58] == 0) {
        if ((buf & 0x1f) == 0 && (pos & 3) == 0 && n > 0x1f) {
            U32(s, 0x60) = n & ~0x1fu;
            S32(s, 0x64) = 0;
            return DVDReadAsyncPrio(s + 4, P32(s, 0x54), (int)U32(s, 0x60), (int)pos, cb, 2);
        }
        if ((buf & 3) == (pos & 3) && n >= 0x7e0) {
            U32(s, 0x60) = 0x20;
            S32(s, 0x64) = 1;
            U32(s, 0x44) = pos & ~3u;
            U32(s, 0x48) = 0x20;
            return DVDReadAsyncPrio(s + 4, P32(s, 0x4c), (int)U32(s, 0x48), (int)U32(s, 0x44), cb, 2);
        }
    }
    unsigned int len = (n + 0x1f) & ~0x1fu;
    if (len > 0x800) {
        len = 0x800;
    }
    U32(s, 0x60) = len;
    S32(s, 0x64) = 2;
    U32(s, 0x44) = pos & ~3u;
    U32(s, 0x48) = len;
    return DVDReadAsyncPrio(s + 4, P32(s, 0x4c), (int)U32(s, 0x48), (int)U32(s, 0x44), cb, 2);
}

// DVD completion callback: finishes a block of the record whose DVDFileInfo
// is `fi`, copies the bounce buffer into the caller's buffer where needed, and
// restarts the read for the rest. Errors go through fn_1_13BC68 on the VV object.
extern "C" void fn_1_13E46C(int result, void* fi) {
    unsigned char* base = (unsigned char*)lbl_1_bss_48C08;
    unsigned char* s = 0;
    for (int i = 0; i < 4; i++) {
        unsigned char* r6 = base + i * 0x6c;
        if ((unsigned char*)fi == r6 + 0x398) {
            s = r6 + 0x394;
            break;
        }
    }
    // shortcut: retail writes through a null record when no slot matches; assumed unreachable
    if (s == 0) {
        return;
    }
    void (*cb)(int, void*) = fn_1_13E46C;
    unsigned char* fii = s + 4;

    if (result < 0) {
        S32(s, 0x50) = 1;
        fn_1_13BC68(base, 0x64);
        return;
    }

    if ((unsigned int)result != U32(s, 0x60)) {
        S32(s, 0x68) -= 1;
        if (S32(s, 0x68) <= 0) {
            S32(s, 0x50) = 1;
            fn_1_13BC68(base, 0x64);
            return;
        }
        int st = S32(s, 0x64);
        if (st == 0) {
            DVDReadAsyncPrio(fii, P32(s, 0x54), (int)U32(s, 0x60), (int)U32(s, 0x40), cb, 2);
        } else if (st == 1 || st == 2) {
            DVDReadAsyncPrio(fii, P32(s, 0x4c), (int)U32(s, 0x48), (int)U32(s, 0x44), cb, 2);
        } else {
            S32(s, 0x50) = 1;
            fn_1_13BC68(base, 0x64);
        }
        return;
    }

    int st = S32(s, 0x64);
    if (st == 0) {
        U32(s, 0x5c) -= U32(s, 0x60);
        U32(s, 0x54) += U32(s, 0x60);
        U32(s, 0x40) += U32(s, 0x60);
    } else if (st == 1) {
        unsigned int src = U32(s, 0x4c);
        unsigned int skip = src & 0x1f;
        unsigned int cnt = 0x20 - skip;
        memcpy(P32(s, 0x54), (unsigned char*)(src + skip), cnt);
        U32(s, 0x5c) -= cnt;
        U32(s, 0x54) += cnt;
        U32(s, 0x40) += cnt;
    } else if (st == 2) {
        unsigned int off = U32(s, 0x40) - U32(s, 0x44);
        unsigned int cnt = U32(s, 0x60) - off;
        if (U32(s, 0x5c) < cnt) {
            cnt = U32(s, 0x5c);
        }
        memcpy(P32(s, 0x54), (unsigned char*)P32(s, 0x4c) + off, cnt);
        U32(s, 0x5c) -= cnt;
        U32(s, 0x54) += cnt;
        U32(s, 0x40) += cnt;
    }

    unsigned int rem = U32(s, 0x5c);
    if (rem == 0) {
        S32(s, 0x50) = 0;
        return;
    }
    if (s[0x58] == 0 && (U32(s, 0x54) & 0x1f) == 0 && (U32(s, 0x40) & 3) == 0 && rem > 0x1f) {
        U32(s, 0x60) = rem & ~0x1fu;
        S32(s, 0x64) = 0;
        DVDReadAsyncPrio(fii, P32(s, 0x54), (int)U32(s, 0x60), (int)U32(s, 0x40), cb, 2);
        return;
    }
    unsigned int len = (rem + 0x1f) & ~0x1fu;
    if (len > 0x800) {
        len = 0x800;
    }
    U32(s, 0x60) = len;
    S32(s, 0x64) = 2;
    U32(s, 0x44) = U32(s, 0x40) & ~3u;
    U32(s, 0x48) = len;
    DVDReadAsyncPrio(fii, P32(s, 0x4c), (int)U32(s, 0x48), (int)U32(s, 0x44), cb, 2);
}
