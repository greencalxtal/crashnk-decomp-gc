// REL unit .text 0x13D7E8..0x13DCB4 (carved from auto/tu_13d7e8).
//
// VV core, archive side: the open step (fn_1_13D7E8) takes a free slot of
// the 16-entry table at self+0x598 (8 bytes: owner, handle), and the slot
// helpers fn_1_13DA38..fn_1_13DC24 validate a slot against its owner and
// forward to the handle functions in the file layer (fn_1_140C00, fn_1_14103C,
// fn_1_140860). Error codes go through fn_1_13BC68(self, code) as in retail.
//
// Virtual calls: the object's vtable sits at +4, so VT4(self, off) is the
// method at off. Names are local placeholders; offsets are from retail.

#define VT4(o, off) ((*(void***)((char*)(o) + 4))[(off) / 4])

extern "C" {
void fn_1_13BC68(void* self, int code);
int fn_1_13E1B0(void* self, unsigned int code);
int fn_1_1405E4(const char* name, int* out);
int fn_1_14103C(int h, unsigned int off, int whence, unsigned int* out);
int fn_1_140C00(unsigned char* dst, unsigned int len, int h);
int fn_1_140860(int h);
int fn_1_1412D4(unsigned int n);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_13A3B0(char* dst, const char* src, int max, int n);
char* strcpy(char*, const char*);
char* strstr(const char*, const char*);
extern char lbl_1_data_1B140[];
}

// Opens one entry: the name is resolved through the virtual path list, the
// first match wins. Returns the slot (owner, handle) or 0.
extern "C" void* fn_1_13D7E8(void* self, const char* name, unsigned int flags) {
    if (*((unsigned char*)self + 0x594) == 0) {
        fn_1_13BC68(self, 1);
        return 0;
    }
    if (name == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (flags & 2) {
        fn_1_13BC68(self, 7);
        return 0;
    }
    if (!(flags & 1)) {
        fn_1_13BC68(self, 3);
        return 0;
    }

    char* slot = 0;
    for (int i = 0; i < 16; i++) {
        char* e = (char*)self + 0x598 + i * 8;
        if (*(void**)e == 0) {
            slot = e;
            break;
        }
    }
    if (slot == 0) {
        fn_1_13BC68(self, 0xcb);
        return 0;
    }

    char dir[0x80];
    char base[0x80];
    char nm[0xa0];
    int h = -1;

    strcpy(base, ((const char* (*)(void*))VT4(self, 0xa8))(self));
    const char* cur = ((const char* (*)(void*))VT4(self, 0xb8))(self);
    h = -1;
    for (;;) {
        if (!(((unsigned char (*)(void*, const char*, char*, int, int, int))VT4(self, 0xcc))(self, name, nm, 0xa0, 0, 1) & 0xff)) {
            return 0;
        }
        if (fn_1_1405E4(nm, &h) == 0) {
            break;
        }
        h = -1;
        if (cur == 0 || *cur == 0) {
            break;
        }
        const char* p = strstr(cur, lbl_1_data_1B140);
        if (p == 0) {
            fn_1_13A368(dir, cur, 0x80);
            cur = 0;
        } else {
            fn_1_13A3B0(dir, cur, 0x80, (int)(p - cur));
            cur = p + 1;
        }
        ((void (*)(void*, const char*))VT4(self, 0xac))(self, base);
        ((void (*)(void*, const char*))VT4(self, 0xac))(self, dir);
    }
    ((void (*)(void*, const char*))VT4(self, 0xac))(self, base);
    if (h == -1) {
        fn_1_13BC68(self, 0xca);
        return 0;
    }
    *(void**)slot = self;
    *(int*)(slot + 4) = h;
    return slot;
}

// Reads a block through the slot at the file position; returns the count.
extern "C" int fn_1_13DA38(void* self, void* rec, unsigned char* dst, unsigned int len) {
    if (rec == 0 || dst == 0 || len == 0 || *(void**)rec != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    int n = fn_1_140C00(dst, len, *(int*)((char*)rec + 4));
    if (((unsigned int)n + 0x10000u) == 0xffffu) {
        fn_1_13BC68(self, 100);
        return 0;
    }
    return n;
}

// Seek: the mode maps 0..3 onto whence 0..2 (0 returns 0 at once).
extern "C" int fn_1_13DAC4(void* self, void* rec, int mode, unsigned int off) {
    if (rec == 0 || *(void**)rec != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    int whence;
    if (mode == 0) {
        return 0;
    } else if (mode == 1) {
        whence = 0;
    } else if (mode == 2) {
        whence = 1;
    } else if (mode == 3) {
        whence = 2;
    } else {
        whence = 1;
    }
    unsigned int out = 0;
    int r = fn_1_14103C(*(int*)((char*)rec + 4), off, whence, &out);
    if (r == 0) {
        return 1;
    }
    fn_1_13BC68(self, fn_1_13E1B0(self, r));
    return 0;
}

// Tell: returns the current position of the slot's handle.
extern "C" int fn_1_13DB98(void* self, void* rec) {
    if (rec == 0 || *(void**)rec != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    unsigned int pos = 0;
    int r = fn_1_14103C(*(int*)((char*)rec + 4), 0, 1, &pos);
    if (r == 0) {
        return (int)pos;
    }
    fn_1_13BC68(self, fn_1_13E1B0(self, r));
    return 0;
}

// Returns 1 when the object's value (0x2C) is not below the handle's (0x3C):
// the unsigned compare the retail does through subfc/subfze.
extern "C" int fn_1_13DC24(void* self, void* rec) {
    if (rec == 0 || *(void**)rec != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    unsigned int a = ((unsigned int (*)(void*))VT4(self, 0x2c))(self);
    unsigned int b = ((unsigned int (*)(void*, void*))VT4(self, 0x3c))(self, rec);
    return a >= b;
}
