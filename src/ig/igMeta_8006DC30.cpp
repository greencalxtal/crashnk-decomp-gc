// Engine unit .text 0x8006DC30..0x8006E41C: id/name table (16-byte entries
// in a growable buffer at self+0x1C, an open-addressing hash of entry indices
// at self+0x20, and two string tables at self+0x24/0x28). Reconstructed from
// the retail disassembly; every call's arguments were traced in the asm.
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

struct StringTable;

struct Table {
    void** vtable;       // 0
    int _4;              // 4
    int _8;              // 8
    int _C;              // C
    int _10;             // 10
    int _14;             // 14
    int stride;          // 18
    Buffer* entries;     // 1C
    HashArray* hash;     // 20
    StringTable* strings;  // 24
    StringTable* types;    // 28
};

struct Entry {
    int stringOffset;  // 0
    int id;            // 4
    int typeId;        // 8
    int typeOffset;    // C
};

typedef int (*V5CFn)(void*, int);
typedef void (*V58Fn)(void*, void*, int, int, int, int, int, int, int);
typedef void (*V68Fn)(void*, int, int, int, int);
typedef int (*V6CFn)(void*);
typedef int (*V70Fn)(void*, int, int, int);
typedef void (*V74Fn)(void*, int);

extern "C" {
extern int lbl_802339D8;
extern int lbl_802339DC;
extern int lbl_801FCBA8;

void fn_800281F0(void*, int, int);
void fn_800282F4(void*, int, int);
void fn_8002878C(void*, int, void*);
void fn_800590E4(void*);
void fn_8006DB0C(void*, int);
char* fn_8006CC28(StringTable*, int);
int fn_8006CD3C(StringTable*, const char*);
void strncpy(char*, const char*, int);
}

static inline void** vt(void* self) {
    return *(void***)self;
}

extern "C" void fn_8006DC30(int* out, Table* self, int n) {
    int size = n * 4;
    Buffer* b = self->entries; // retail loads it before the sign test
    if (size >= 0) {
        if (size <= b->capacity)
            b->length = size;
        else
            fn_800282F4(b, size, 4);
    }
    *out = lbl_802339D8;
}

extern "C" void fn_8006DC94(int* out, Table* self, int idx, char* name,
                            int nameLen, int* idOut, int* typeOut,
                            char* typeName, int typeNameLen) {
    int result = lbl_802339DC;
    if (idx >= 0 && idx * 4 < self->entries->length) {
        Entry* e = (Entry*)(self->entries->data + idx * 0x10);
        *idOut = e->id;
        if (name) {
            char* s = fn_8006CC28(self->strings, e->stringOffset);
            if (s)
                strncpy(name, s, nameLen);
            else
                *name = 0;
        }
        *typeOut = e->typeId;
        if (typeName) {
            char* s = fn_8006CC28(self->types, e->typeOffset);
            if (s)
                strncpy(typeName, s, typeNameLen);
            else
                *typeName = 0;
        }
        result = lbl_802339D8;
    } else {
        if (name)
            *name = 0;
        *idOut = 0;
        *typeOut = 0;
        if (typeName)
            *typeName = 0;
    }
    *out = result;
}

extern "C" int fn_8006DDC0(Table* self, unsigned int addr) {
    HashArray* h = self->hash;
    int idx = ((V6CFn)self->vtable[0x6C / 4])(self);
    int tries = 0;
    int count = h->count;
    int start = idx;
    do {
        int slot = h->slots[idx];
        if (slot == -1)
            break;
        Entry* e = (Entry*)(self->entries->data + slot * 0x10);
        unsigned int end = e->typeId ? (unsigned int)(e->id + e->typeId)
                                     : (unsigned int)(e->id + e->typeId + 1);
        if (addr >= (unsigned int)e->id && addr <= end)
            return slot;
        idx++;
        if (idx >= count)
            idx = 0;
        tries++;
        if (tries >= count)
            return -1;
    } while (1);
    int i = start - 1;
    for (; i > 0; i--) {
        if (h->slots[i] != -1)
            break;
    }
    for (; i > 0; i--) {
        int slot = h->slots[i];
        if (slot == -1)
            return -1;
        Entry* e = (Entry*)(self->entries->data + slot * 0x10);
        unsigned int end = e->typeId ? (unsigned int)(e->id + e->typeId)
                                     : (unsigned int)(e->id + e->typeId + 1);
        if (addr >= (unsigned int)e->id && addr <= end)
            return slot;
    }
    return -1;
}

extern "C" void fn_8006DF48(int* out, void** selfPtr, int arg2, int arg3,
                            int arg4, int arg5, int arg6, int arg7,
                            int stackArg, int* stackOut) {
    int idx = ((V5CFn)((void**)*selfPtr)[0x5C / 4])(selfPtr, arg2);
    int result = lbl_802339DC;
    *stackOut = 0;
    if (idx != -1) {
        int tmp;
        ((V58Fn)((void**)*selfPtr)[0x58 / 4])(&tmp, selfPtr, idx, arg3, arg4, arg5,
                                      arg6, arg7, stackArg);
        result = tmp;
    }
    *out = result;
}

extern "C" void fn_8006E008(void** selfPtr, int a1, int a2, int a3, int a4) {
    if (((V5CFn)((void**)*selfPtr)[0x5C / 4])(selfPtr, a2) != -1)
        return;
    ((V68Fn)((void**)*selfPtr)[0x68 / 4])(selfPtr, a1, a2, a3, a4);
}

extern "C" int fn_8006E08C(Table* self, char* name, int a2, int a3,
                           char* typeName) {
    Buffer* b = self->entries;
    int nameId = -1;
    int typeId = -1;
    int count = (b->length >> 2) + ((b->length >> 1) & 1);
    if (name && *name)
        nameId = fn_8006CD3C(self->strings, name);
    if (typeName && *typeName)
        typeId = fn_8006CD3C(self->types, typeName);
    int record[4];
    record[0] = nameId;
    record[1] = a2;
    record[2] = a3;
    record[3] = typeId;
    b = self->entries;
    if (b->length + 4 > b->capacity && b->capacity * 2 >= b->length)
        fn_800281F0(b, b->capacity * 2, 4);
    fn_8002878C(self->entries, 4, record);
    ((V70Fn)self->vtable[0x70 / 4])(self, a2, a3, count);
    return count;
}

extern "C" int fn_8006E198(Table* self, int addr) {
    int a = self->_C;
    if (a != 0) {
        unsigned int stride = self->stride;
        if (stride != 0)
            return ((unsigned int)(addr - self->_10) / stride) % a;
    }
    return 0;
}

extern "C" int fn_8006E1D4(Table* self, int, int, int value) {
    HashArray* h = self->hash;
    int count = h->count;
    if (count == 0)
        return 1;
    int idx = ((V6CFn)self->vtable[0x6C / 4])(self);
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
            ((V74Fn)self->vtable[0x74 / 4])(self, count * 2);
            return 0;
        }
    } while (1);
}

extern "C" void fn_8006E2B0(Table* self, int arg) {
    fn_8006DB0C(self, arg);
    HashArray* h = self->hash;
    if (arg >= h->count)
        fn_800281F0(h, arg, 4);
    if (arg >= 0) {
        h = self->hash;
        if (arg <= h->capacity)
            h->count = arg;
        else
            fn_800282F4(h, arg, 4);
    }
    h = self->hash;
    int count = h->count;
    for (int i = 0; i < count; i++)
        h->slots[i] = lbl_801FCBA8;
    if (self->_C != 0) {
        self->stride = (unsigned)(self->_14 - self->_10) / (unsigned)self->_C;
        if ((unsigned)(self->_14 - self->_10) % (unsigned)self->_C != 0)
            self->stride++;
    } else {
        self->stride = 1;
    }
    Buffer* b = self->entries;
    Entry* p = (Entry*)b->data;
    Entry* end = (Entry*)(b->data + (b->length / 4) * 0x10);
    while (p < end) {
        if (((V70Fn)self->vtable[0x70 / 4])(self, p->id, p->typeId,
                                           ((char*)p - b->data) / 16) == 0)
            break;
        p++;
    }
}
