// Engine unit .text 0x8006C988..0x8006D204: string table with a growing
// character buffer (self+0x10) and an optional open-addressing hash of string
// offsets (self+0x14). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

struct Buffer {
    int _0;
    int _4;
    int length;    // 8
    int capacity;  // C
    char* data;    // 10
};

struct HashArray {
    int _0;
    int refcount;  // 4
    int count;     // 8
    int capacity;  // C
    int* slots;    // 10
};

struct StringTable {
    void** vtable;    // 0
    int _4;           // 4
    int index;        // 8
    int capacity;     // C
    Buffer* buffer;   // 10
    HashArray* hash;  // 14
};

typedef int (*GetIndexFn)(StringTable*);
typedef int (*VisitFn)(StringTable*, char*, int);
typedef void (*SetCapacityFn)(StringTable*, int);

extern "C" {
extern int lbl_802339D8;
extern int lbl_802339DC;
extern int lbl_801FC990;

void fn_800281F0(void*, int, int);
void fn_800282F4(void*, int, int);
void fn_80028424(Buffer*, int, const char*, int);
void fn_800590E4(void*);
int fn_8005A8B4(StringTable*);
void* fn_8002642C(int);
void fn_8006C980(void*, int);
int strlen(const char*);
int strcmp(const char*, const char*);
}

static inline GetIndexFn getIndexFn(StringTable* self) {
    return (GetIndexFn)(self->vtable[0x50 / 4]);
}

static inline VisitFn visitFn(StringTable* self) {
    return (VisitFn)(self->vtable[0x54 / 4]);
}

static inline SetCapacityFn setCapacityFn(StringTable* self) {
    return (SetCapacityFn)(self->vtable[0x58 / 4]);
}

extern "C" void fn_8006C988(StringTable* self) {
    Buffer* b = self->buffer;
    if (self->index >= b->length)
        fn_800281F0(b, self->index, 1);
    setCapacityFn(self)(self, self->capacity);
}

extern "C" void fn_8006C9E4(StringTable* self) {
    Buffer* b = self->buffer;
    if (b->capacity >= 0)
        b->length = 0;
    else
        fn_800282F4(b, 0, 1);
    if (b->length <= 0)
        fn_800281F0(b, 0, 1);
    HashArray* h = self->hash;
    if (h) {
        if (h->capacity >= 0)
            h->count = 0;
        else
            fn_800282F4(h, 0, 4);
        if (h->count <= 0)
            fn_800281F0(h, 0, 4);
    }
}

extern "C" void fn_8006CA9C(StringTable* self) {
    int out;
    extern void fn_8006CB14(int*, StringTable*, int);
    fn_8006CB14(&out, self, 0);
}

extern "C" int fn_8006CAC8(StringTable* self) {
    Buffer* b = self->buffer;
    char* p = b->data;
    int n = b->length;
    int count = 0;
    if (!p)
        return 0;
    if (n > 0) {
        do {
            if (*p == 0)
                count++;
            p++;
        } while (--n);
    }
    return count;
}

extern "C" void fn_8006CB14(int* out, StringTable* self, int index) {
    Buffer* b = self->buffer;
    if (index == 0) {
        if (b->capacity >= 0)
            b->length = 0;
        else
            fn_800282F4(b, 0, 1);
        setCapacityFn(self)(self, self->capacity);
        *out = lbl_802339D8;
        return;
    }
    // retail never advances p: only the first byte is tested, each pass
    char* p = b->data;
    int n = b->length;
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (*p != 0)
            continue;
        found++;
        if (found != index)
            continue;
        if (i + 1 >= 0) {
            if (i + 1 <= b->capacity)
                b->length = i + 1;
            else
                fn_800282F4(b, i + 1, 1);
        }
        *out = lbl_802339D8;
        return;
    }
    *out = lbl_802339DC;
}

extern "C" char* fn_8006CC28(StringTable* self, int i) {
    Buffer* b = self->buffer;
    if (i < 0 || i >= b->length || !b->data)
        return 0;
    char* p = b->data + i;
    if (i > 0 && p[-1] != 0)
        return 0;
    return p;
}

extern "C" int fn_8006CC74(StringTable* self, const char* s) {
    Buffer* b = self->buffer;
    int n = strlen(s) + 1;
    int oldLength = b->length;
    if (n + oldLength > b->capacity && b->capacity * 2 >= b->length)
        fn_800281F0(b, b->capacity * 2, 1);
    fn_80028424(b, n, s, 1);
    HashArray* h = self->hash;
    if (h && h->count != 0)
        visitFn(self)(self, b->data + oldLength, oldLength);
    return oldLength;
}

// retail calls fn_8006CC74 here
#pragma dont_inline on
extern "C" int fn_8006CD3C(StringTable* self, const char* s) {
    extern int fn_8006CD8C(StringTable*, const char*);
    int offset = fn_8006CD8C(self, s);
    if (offset != -1)
        return offset;
    return fn_8006CC74(self, s);
}
#pragma dont_inline reset

extern "C" int fn_8006CD8C(StringTable* self, const char* s) {
    HashArray* h = self->hash;
    if (h && h->count != 0) {
        int idx = getIndexFn(self)(self);
        int tries = 0;
        int count = h->count;
        do {
            int slot = h->slots[idx];
            if (slot == -1)
                return -1;
            if (strcmp(self->buffer->data + slot, s) == 0)
                return slot;
            idx++;
            if (idx >= count)
                idx = 0;
            tries++;
            if (tries >= count)
                return -1;
        } while (1);
    }
    Buffer* b = self->buffer;
    char* p = b->data;
    char* end = p + b->length;
    while (p < end) {
        if (strcmp(s, p) == 0)
            return p - b->data;
        p += strlen(p) + 1;
    }
    return -1;
}

extern "C" int fn_8006CEB8(StringTable* self, int i) {
    Buffer* b = self->buffer;
    char* p = b->data + i;
    int len = b->length;
    if (!p || i < 0)
        return -1;
    if (i >= len)
        return -1;
    for (int n = len - i; n > 0; n--) {
        i++;
        if (*p == 0) {
            if (i < len)
                return i;
            return -1;
        }
        p++;
    }
    return -1;
}

extern "C" int fn_8006CF1C(StringTable* self, const char* s) {
    HashArray* h = self->hash;
    int mod = h ? h->count : 0;
    unsigned int hash = 0;
    if (!s || mod == 0)
        return 0;
    while (*s) {
        hash ^= (hash << 5) + ((hash >> 2) + (signed char)*s);
        s++;
    }
    return hash % mod;
}

extern "C" int fn_8006CF90(StringTable* self, int flag, int value) {
    HashArray* h = self->hash;
    int count = h->count;
    if (count == 0)
        return 1;
    int idx = getIndexFn(self)(self);
    int tries = 0;
    int half = count / 2 + (count & 1);
    do {
        int* slot = &h->slots[idx];
        if (*slot == -1) {
            if (h->count != 0 && idx >= 0 && idx < h->count)
                *slot = value;
            return 1;
        }
        idx++;
        if (idx >= count)
            idx = 0;
        tries++;
        if (tries >= half) {
            setCapacityFn(self)(self, count * 2);
            return 0;
        }
    } while (1);
}

extern "C" void fn_8006D06C(StringTable* self, int arg) {
    fn_8006C980(self, arg);
    if (arg != 0) {
        if (!self->hash) {
            int n = fn_8005A8B4(self);
            HashArray* old = self->hash;
            if (old) {
                old->refcount--;
                if (!(old->refcount & 0x7FFFFF))
                    fn_800590E4(old);
            }
            self->hash = (HashArray*)fn_8002642C(n);
        }
        HashArray* h = self->hash;
        if (arg >= 0) {
            if (arg <= h->capacity)
                h->count = arg;
            else
                fn_800282F4(h, arg, 4);
        }
        if (arg >= h->count)
            fn_800281F0(h, arg, 4);
        h = self->hash;
        int* slots = h->slots;
        for (int i = 0; i < h->count; i++)
            slots[i] = lbl_801FC990;
        Buffer* b = self->buffer;
        char* p = b->data;
        char* end = p + b->length;
        while (p < end) {
            if (visitFn(self)(self, p, p - b->data) == 0)
                return;
            p += strlen(p) + 1;
        }
    } else if (self->hash) {
        self->hash->refcount--;
        if (!(self->hash->refcount & 0x7FFFFF))
            fn_800590E4(self->hash);
        self->hash = 0;
    }
}
