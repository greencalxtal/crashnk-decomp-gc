// CRI SFX slot table, sound manager buffer setup and channel bookkeeping
// (.text 0x801AE648..0x801AED28).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
// lbl_80278E40 is the manager (count +0, flag +4, size +8, bytes +0xC,
// ARAM buffer +0x10); lbl_80278E54 is 32 entries of 12 bytes.
extern "C" {
void* memset(void* p, int v, unsigned long n);
int memcmp(const void* a, const void* b, unsigned long n);
int strncmp(const char* a, const char* b, unsigned long n);
unsigned int ARAlloc(unsigned int length);
unsigned int ARFree(unsigned int* length);
void fn_801ACD38(const char* msg);
void fn_801AE634(void** p);

extern char lbl_80278E40[];
extern char lbl_80278E54[];
extern const char lbl_801EB4C0[];
extern const char lbl_801EB4E4[];
extern const char lbl_801EB588[];
extern const char lbl_801EB5BC[];
extern const char lbl_801EB5C0[];
extern const char lbl_801EB5C4[];
extern const char lbl_801EB5C8[];
extern const char lbl_801EB5D8[];
extern const char lbl_801EB5E0[];
extern char lbl_80277FBC[];
extern int lbl_80278FD8;
extern const char* lbl_80278FDC;
void* fn_801AB114(const void* in, const char* name, const char* name2, void* out);
}

struct SfxEnt {
    unsigned int used;   // +0, 1 while the slot is taken
    unsigned int addr;   // +4
    unsigned int len;    // +8
};

extern "C" {

// Claim the first free entry of the 32-entry table.
void* fn_801AE648(void) {
    SfxEnt* t = (SfxEnt*)lbl_80278E54;
    int i;
    for (i = 0; i < 32; i++) {
        if (t[i].used == 0) {
            break;
        }
    }
    if (i == 32) {
        fn_801ACD38(lbl_801EB4C0);
        return 0;
    }
    t[i].used = 1;
    return &t[i];
}

// Last user gone: free the ARAM buffer and clear the table.
void fn_801AE750(void) {
    unsigned int* m = (unsigned int*)lbl_80278E40;
    if (--m[0] != 0) {
        return;
    }
    SfxEnt* t = (SfxEnt*)lbl_80278E54;
    for (int i = 0; i < 32; i++) {
        if (t[i].used == 1) {
            t[i].used = 0;
        }
    }
    memset(lbl_80278E54, 0, 0x180);
    if (m[1] == 0) {
        unsigned int len;
        ARFree(&len);
        if (len != m[3]) {
            fn_801ACD38(lbl_801EB4E4);
        }
        m[2] = 0;
        m[3] = 0;
        m[4] = 0;
    }
}

// First user: allocate 0x40000 bytes of ARAM and seed the 32 entries with
// half-address and 0x1000 length, 0x2000 apart.
void fn_801AE8BC(void) {
    unsigned int* m = (unsigned int*)lbl_80278E40;
    if (m[0] == 0) {
        if (m[1] == 0) {
            m[2] = 0x20;
            m[3] = 0x40000;
            m[4] = ARAlloc(0x40000);
        }
        memset(lbl_80278E54, 0, 0x180);
        if (m[2] != 0) {
            SfxEnt* t = (SfxEnt*)lbl_80278E54;
            for (unsigned int e = 0; e < m[2]; e++) {
                t[e].addr = (m[4] + e * 0x2000) >> 1;
                t[e].len = 0x1000;
            }
        }
    }
    m[0]++;
}

// Set up the manager: buffer, bytes, count (rejects bad args with a message).
void fn_801AEA34(unsigned int buf, unsigned int bytes, unsigned int n) {
    unsigned int* m = (unsigned int*)lbl_80278E40;
    if (buf == 0) {
        fn_801ACD38(lbl_801EB4C0 + 0x50);
    } else if (bytes == 0) {
        fn_801ACD38(lbl_801EB4C0 + 0x7C);
    } else if (bytes < (n << 12)) {
        fn_801ACD38(lbl_801EB4C0 + 0xA8);
    } else {
        m[2] = n;
        m[3] = bytes;
        m[4] = buf;
        m[1] = 1;
    }
}

// Scan the string at s for the 8-byte tag; *out1 gets the last hit, *out2 is
// 0x14 when one was found.
void fn_801AEAB4(char* s, int n, char** out1, int* out2) {
    *out1 = 0;
    *out2 = 0;
    if (s == 0 || n <= 0) {
        return;
    }
    for (int i = 0; i < n; i++, s++) {
        if (memcmp(s, lbl_801EB5C4, 1) == 0) {
            if (memcmp(s, lbl_801EB5C8, 8) == 0) {
                *out1 = s;
                *out2 = (*out1 == 0) ? 0 : 0x14;
            }
        }
    }
}

// 1 when p is non-null, n >= 0 and the byte at +0x13 matches the tag.
int fn_801AEB7C(char* p, int n) {
    if (p == 0 || n < 0) {
        return 0;
    }
    return strncmp(p + 0x13, lbl_801EB5C0, 1) == 0;
}

// Same as fn_801AEB7C with the 0x12 offset and the other tag.
int fn_801AEBCC(char* p, int n) {
    if (p == 0 || n < 0) {
        return 0;
    }
    return strncmp(p + 0x12, lbl_801EB5BC, 1) == 0;
}

// Decrement the counter while positive.
void fn_801AEC1C(void) {
    if (lbl_80278FD8 > 0) {
        lbl_80278FD8 = lbl_80278FD8 - 1;
    }
}

// Increment the counter once and remember the tag string.
void fn_801AEC3C(void) {
    int n = lbl_80278FD8;
    if (n >= 1) {
        return;
    }
    lbl_80278FD8 = n + 1;
    lbl_80278FDC = lbl_801EB588;
}

// Halve n (truncating), then store the half-size fields in the object.
void fn_801AEC6C(int* p, int n) {
    int h = n / 2;
    int a = h * 2;
    int b = (int)(((unsigned int)h >> 30) & 1);
    p[3] = a;
    int c = (b + a) >> 1;
    p[7] = c;
    p[11] = c;
}

// Scale the object's position and step fields by the half-size of n.
void fn_801AEC98(int* p, int n) {
    int h = n / 2;
    int a = h * 2;
    int b = (int)(((unsigned int)h >> 30) & 1);
    p[1] = p[1] + a * p[2];
    p[3] = p[3] - a;
    int c = (b + a) >> 1;
    p[5] = p[5] + c * p[6];
    p[7] = p[7] - c;
    p[9] = p[9] + c * p[10];
    p[11] = p[11] - c;
}

int fn_801AED18(char* p) {
    return *(int*)(p + 0x64);
}

int fn_801AED20(char* p) {
    return *(int*)(p + 0x60);
}

}
