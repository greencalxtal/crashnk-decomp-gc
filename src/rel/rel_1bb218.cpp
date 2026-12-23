// main_rel unit .text 0x1BB218-0x1BB494: the text dictionary (entries by key,
// plus a table of 32-byte tag names).

typedef unsigned int u32;

// Fixed-capacity array; `kind` selects the heap that owns `data`.
struct Array {
    int capacity;           // 0x00
    void* data;             // 0x04
    void* vtbl;             // 0x08
    int kind;               // 0x0C
    int count;              // 0x10
};

struct TextDict {
    Array entries;          // 0x00: 12-byte entries
    Array* names;           // 0x14: 32-byte names
};

struct Pending {
    int type;               // 0x00
    int pad04;
    int handle;             // 0x08
};

extern "C" {
int strcmp(const char* a, const char* b);
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8D78(u32 size);
void* fn_1_1B8E40(u32 size);
int fn_1_1A2A8C(int handle);
extern char lbl_1_data_24B0C[];
extern char lbl_1_data_24B18[];
extern char lbl_1_data_24B28[];
extern char lbl_1_data_24B34[];
extern char lbl_1_data_24B44[];
extern char lbl_1_data_24B54[];
}

static inline void allocData(Array* a, int bytes) {
    switch (a->kind) {
    case 0:
        a->data = fn_1_1B8D78(bytes);
        break;
    case 1:
        a->data = fn_1_1B8D58(bytes);
        break;
    case 2:
        a->data = fn_1_1B8E40(bytes);
        break;
    }
}

extern "C" TextDict* fn_1_1BB218(TextDict* self, int capacity) {
    self->entries.vtbl = lbl_1_data_24B0C;
    self->entries.capacity = capacity;
    self->entries.kind = 1;
    allocData(&self->entries, capacity * 12);
    self->entries.vtbl = lbl_1_data_24B18;
    self->entries.count = 0;
    self->entries.vtbl = lbl_1_data_24B54;
    Array* names = (Array*)fn_1_1B8D58(sizeof(Array));
    if (names != 0) {
        names->vtbl = lbl_1_data_24B28;
        names->capacity = capacity;
        names->kind = 1;
        allocData(names, capacity * 32);
        names->vtbl = lbl_1_data_24B34;
        names->count = 0;
        names->vtbl = lbl_1_data_24B44;
    }
    self->names = names;
    return self;
}

extern "C" void fn_1_1BB384(Pending* self) {
    switch (self->type) {
    case 0:
        break;
    case 1:
        self->handle = fn_1_1A2A8C(self->handle);
        break;
    }
}

// Index of `name` in the tag name table, or -1.
extern "C" int fn_1_1BB3CC(TextDict* dict, const char* name) {
    Array* names = dict->names;
    if (names == 0) {
        return -1;
    }
    int result = -1;
    if (name == 0) {
        return -1;
    }
    for (int i = 0; i < names->count; i++) {
        if (strcmp((char*)names->data + i * 32, name) == 0) {
            result = i;
            break;
        }
    }
    return result;
}
