// REL unit .text 0x13DCBC..0x13E12C (carved from auto/tu_13dcbc).
//
// VV core, handle side: fn_1_13DCBC closes a slot, fn_1_13DD64 reads the size
// of a slot's file, fn_1_13DE70 copies a stream between two objects through
// their read/write virtuals, fn_1_13DFF8 opens a named entry into a 5-byte
// flag block, and fn_1_13E0E4 initialises a fresh slot record.
//
// Virtual calls: the vtable sits at +4, so VT4(o, off) is the method at off.
// Names are local placeholders; offsets are from retail.

#define VT4(o, off) ((*(void***)((char*)(o) + 4))[(off) / 4])

extern "C" {
void fn_1_13BC68(void* self, int code);
int fn_1_13E1B0(void* self, unsigned int code);
int fn_1_1405E4(const char* name, int* out);
int fn_1_14103C(int h, unsigned int off, int whence, unsigned int* out);
int fn_1_140860(int h);
}

// Closes the handle of a slot and clears it (owner 0, handle -1).
extern "C" int fn_1_13DCBC(void* self, void* rec) {
    if (rec == 0 || *(void**)rec != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    int r = fn_1_140860(*(int*)((char*)rec + 4));
    *(void**)rec = 0;
    *(int*)((char*)rec + 4) = -1;
    if (r == 0) {
        return 1;
    }
    fn_1_13BC68(self, fn_1_13E1B0(self, r));
    return 0;
}

// Size of the slot's file: seeks to the end and back, returns the end position.
extern "C" int fn_1_13DD64(void* self, void* rec) {
    if (rec == 0 || *(void**)rec != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    unsigned int t1 = 0;
    unsigned int t2 = 0;
    unsigned int t3 = 0;
    int h = *(int*)((char*)rec + 4);
    if (fn_1_14103C(h, 0, 1, &t1) != 0) {
        return 0;
    }
    if (fn_1_14103C(h, 0, 2, &t2) != 0) {
        return 0;
    }
    if (fn_1_14103C(h, t1, 0, &t3) != 0) {
        return 0;
    }
    return (int)t2;
}

// Classifies the owner word: 0 means a free slot (5), the given owner is 1.
extern "C" int fn_1_13DE0C(void* self, void* rec) {
    if (rec == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    void* owner = *(void**)rec;
    if (owner == 0) {
        return 5;
    }
    if (owner != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    return 1;
}

// Copies a stream from the file of `b` (through the handle of `a`) into the
// object `c`, in 0x400-byte chunks. Returns 1 when every byte read was written.
extern "C" int fn_1_13DE70(void* self, void* a, void* b, void* c) {
    if (*((unsigned char*)self + 0x594) == 0) {
        fn_1_13BC68(self, 1);
        return 0;
    }
    if (a == 0 || b == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (c == 0) {
        fn_1_13BC68(self, 7);
        return 0;
    }

    int h1 = ((int (*)(void*, void*, int))VT4(self, 0x14))(self, a, 1);
    int h2 = ((int (*)(void*, void*, int))VT4(c, 0x14))(c, b, 2);

    int ok = 0;
    if (h1 != 0 && h2 != 0) {
        unsigned char buf[0x400];
        unsigned int nread = 0;
        unsigned int nwritten = 0;
        for (;;) {
            int n = ((int (*)(void*, int, void*, int))VT4(self, 0x18))(self, h1, buf, 0x400);
            if (n == 0) {
                break;
            }
            nread += n;
            nwritten += ((unsigned int (*)(void*, int, void*, int))VT4(c, 0x1c))(c, h2, buf, n);
        }
        ok = (nwritten == nread);
    }
    if (h2 != 0) {
        ((void (*)(void*, int))VT4(c, 0x38))(c, h2);
    }
    if (h1 != 0) {
        ((void (*)(void*, int))VT4(self, 0x38))(self, h1);
    }
    return ok;
}

// Opens a named entry through the object (0xcc, then 0x14) and fills the
// 5-byte flag block; the handle is closed again at once.
extern "C" int fn_1_13DFF8(void* self, const char* name, unsigned char* out) {
    if (name == 0 || out == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    unsigned char buf[0xa0];
    if (!(((unsigned char (*)(void*, const char*, unsigned char*, int, int, int))VT4(self, 0xcc))(self, name, buf, 0xa0, 0, 1) & 0xff)) {
        return 0;
    }
    int h = ((int (*)(void*, const char*, int))VT4(self, 0x14))(self, name, 1);
    if (h == 0) {
        return 0;
    }
    ((void (*)(void*, int))VT4(self, 0x38))(self, h);
    out[4] = 0;
    out[2] = 1;
    out[1] = 0;
    out[3] = 0;
    out[0] = 1;
    return 1;
}

// Resets a slot record to its free state: owner and handle -1, the rest the
// retail constants (0x4000 limit at +4, 0x10 at +0x10).
extern "C" int fn_1_13E0E4(void* self, int* rec) {
    rec[0] = -1;
    rec[1] = 0x4000;
    rec[2] = -1;
    rec[3] = -1;
    rec[4] = 0x10;
    rec[5] = -1;
    rec[6] = -1;
    rec[8] = -1;
    rec[9] = -1;
    rec[10] = -1;
    rec[11] = -1;
    rec[12] = -1;
    rec[13] = -1;
    return 1;
}
