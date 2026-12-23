// main_rel unit .text 0x1BA674-0x1BB014: localised text with <tag> substitution
// and the loaders of the screen data around it.

typedef unsigned int u32;
typedef unsigned char u8;

struct Array;

struct ArrayVTable {
    void* rtti0;
    void* rtti1;
    u8 (*equals)(Array* self, int* a, int* b);                      // 0x08
    u8 (*add)(Array* self, int* item);                              // 0x0C
};

// Fixed-capacity array; `kind` selects the heap that owns `data`.
struct Array {
    int capacity;           // 0x00
    void* data;             // 0x04
    ArrayVTable* vtbl;      // 0x08
    int kind;               // 0x0C
    int count;              // 0x10
};

struct TextEntry {
    int key;                // 0x00
    const char* text;       // 0x04
    u8 present;             // 0x08
};

struct Writer {
    char* buf;              // 0x00
    int used;               // 0x04
    int size;               // 0x08
};

struct TextLine {
    int type;               // 0x00
    int value;              // 0x04: const char* for type 0, key for type 1
};

struct TextBlock {
    char pad00[4];
    TextLine* lines;        // 0x04
    char pad08[8];
    int count;              // 0x10
};

struct Stream {
    char pad00[0xC];
    char* cur;              // 0x0C
};

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
u32 strlen(const char* s);
Array* fn_1_1A23AC();
void fn_1_1A1D54(char* dst, const char* src, int n);
void fn_1_1A1DB8(char* dst, const char* src, int n);
int fn_1_1BB3CC(Array* dict, const char* name);
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8D78(u32 size);
void* fn_1_1B8E40(u32 size);
void fn_1_1B8EB8(void* p);
void fn_1_1BA378(void* self, Stream* stream);
extern Array* lbl_1_bss_4DFEC;
extern char* lbl_1_bss_4DFF0[];     // [0] string pool, [1] its size
extern ArrayVTable lbl_1_data_254E4;
extern ArrayVTable lbl_1_data_254F4;
}

// Leaves *text alone when the key is missing or has no text.
static inline void findText(Array* dict, int key, const char** text) {
    for (int i = 0; i < dict->count; i++) {
        TextEntry* e = (TextEntry*)dict->data + i;
        if (e->key == key) {
            if (e->present) {
                *text = e->text;
            }
            break;
        }
    }
}

// Appends `text` to `out`, replacing each <name> with its dictionary entry.
static inline void expand(const char* text, Writer* out) {
    char* result = (char*)fn_1_1B8E40(0x200);
    int size = strlen(text) + 1;
    char* copy = (char*)fn_1_1B8E40(size);
    fn_1_1A1D54(copy, text, size);
    *result = 0;
    char* start = copy;
    char* p = copy;
    // Retail reads an uninitialised stack slot when a tag has no text; it holds
    // the previous tag's text, or garbage for the first one.
    const char* value = "";
    while (*start != 0) {
        if (*start == '<') {
            while (*p != 0 && *++p != '>') {
            }
            char saved = *p;
            *p = 0;
            Array* dict = fn_1_1A23AC();
            findText(dict, fn_1_1BB3CC(dict, start + 1), &value);
            fn_1_1A1DB8(result, value, 0x200);
            *p = saved;
            p++;
        } else {
            while (*p != 0 && *++p != '<') {
            }
            char saved = *p;
            *p = 0;
            fn_1_1A1DB8(result, start, 0x200);
            *p = saved;
        }
        start = p;
    }
    fn_1_1B8EB8(copy);
    fn_1_1A1D54(out->buf + out->used, result, out->size - out->used);
    out->used += strlen(result);
    fn_1_1B8EB8(result);
}

extern "C" int fn_1_1BA674(TextLine* line, Writer* out) {
    switch (line->type) {
    case 0:
        expand((const char*)line->value, out);
        break;
    case 1: {
        const char* text = 0;
        Array* dict = fn_1_1A23AC();
        if (dict == 0) {
            return 1;
        }
        findText(dict, line->value, &text);
        if (text != 0) {
            expand(text, out);
        }
        break;
    }
    }
    return 0;
}

extern "C" char* fn_1_1BAB18(TextBlock* block, int size) {
    Writer out;
    out.buf = (char*)fn_1_1B8E40(size);
    TextLine* lines = block->lines;
    int count = block->count;
    out.used = 0;
    out.size = size;
    for (int i = 0; i < count; i++) {
        if (fn_1_1BA674(&lines[i], &out) == 1) {
            break;
        }
    }
    return out.buf;
}

static inline void read4(void* dst, Stream* s) {
    memcpy(dst, s->cur, 4);
    s->cur += 4;
}

// Retail emits both arms although they are identical.
static inline void readPair(int* dst, Stream* s) {
    read4(dst, s);
    if (dst[0] != 0) {
        read4(dst + 1, s);
    } else {
        read4(dst + 1, s);
    }
}

extern "C" void fn_1_1BAB9C(char* self, Stream* stream) {
    fn_1_1BA378(self, stream);
    readPair((int*)(self + 0x64), stream);
    readPair((int*)(self + 0x5C), stream);
    readPair((int*)(self + 0x74), stream);
    readPair((int*)(self + 0x6C), stream);
}

static inline void allocData(Array* a, int n) {
    switch (a->kind) {
    case 0:
        a->data = fn_1_1B8D78(n * 4);
        break;
    case 1:
        a->data = fn_1_1B8D58(n * 4);
        break;
    case 2:
        a->data = fn_1_1B8E40(n * 4);
        break;
    }
}

// Loads the string offset table and the string pool.
extern "C" int fn_1_1BAD6C(Stream* stream) {
    int count;
    int value;
    read4(&count, stream);
    read4(&lbl_1_bss_4DFF0[1], stream);
    if (count > 0) {
        Array* a = (Array*)fn_1_1B8D58(0x14);
        if (a != 0) {
            a->vtbl = &lbl_1_data_254F4;
            a->capacity = count;
            a->kind = 1;
            allocData(a, count);
            a->vtbl = &lbl_1_data_254E4;
            a->count = 0;
        }
        lbl_1_bss_4DFEC = a;
    }
    for (int i = 0; i < count; i++) {
        read4(&value, stream);
        lbl_1_bss_4DFEC->vtbl->add(lbl_1_bss_4DFEC, &value);
    }
    if (lbl_1_bss_4DFF0[1] == 0) {
        return 1;
    }
    lbl_1_bss_4DFF0[0] = (char*)fn_1_1B8D58((u32)lbl_1_bss_4DFF0[1]);
    int size = (int)lbl_1_bss_4DFF0[1];
    memcpy(lbl_1_bss_4DFF0[0], stream->cur, size);
    stream->cur += size;
    return 1;
}

extern "C" int fn_1_1BAF04(Array* self, int* item) {
    if (item == 0) {
        return 0;
    }
    if (self->capacity > self->count) {
        u8 unique = 1;
        for (int i = 0; i < self->count; i++) {
            if (self->vtbl->equals(self, item, (int*)self->data + i)) {
                unique = 0;
                break;
            }
        }
        if (!unique) {
            return 0;
        }
        ((int*)self->data)[self->count] = *item;
        self->count++;
    } else {
        return 0;
    }
    return 1;
}
