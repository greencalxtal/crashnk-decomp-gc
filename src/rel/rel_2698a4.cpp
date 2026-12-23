// REL unit .text 0x2698A4..0x26A000: fn_1_2698A4 removes an entry (arg) from
// every container of self and removes self from arg's back-link list; fn_1_269F80
// erases every 8-byte pair of a list whose key matches (used by 2698A4).
//
// Vec layout (as in rel_2696a8.cpp): count (int) at +4, base at +8. Flag byte
// 0x80 of arg->0x18 selects which of the parallel containers hold arg.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void fn_1_25AE08(void* vec, void* pos);
unsigned char* fn_1_274680(void* list, unsigned char* pos);
unsigned char* fn_1_274918(void* list, unsigned char* pos);
unsigned char* fn_1_275578(void* list, unsigned char* pos);
unsigned char* fn_1_97CE0(void* list, unsigned char* pos);
}

static char* vec_base(char* v) { return *(char**)(v + 8); }
static char* vec_end(char* v, int stride) { return vec_base(v) + *(int*)(v + 4) * stride; }

// Erases every 4-byte entry equal to key.
// After an erase the entry at p is the next one, so no rescan from the base is needed.
static void remove_words(char* vec, u32 key) {
    char* p = vec_base(vec);
    while (p != vec_end(vec, 4)) {
        if (*(u32*)p == key)
            fn_1_25AE08(vec, p);
        else
            p += 4;
    }
}

// 8-byte entries: erase when either word equals key.
static void erase_pairs(char* vec, u32 key) {
    char* p = vec_base(vec);
    while (p != vec_end(vec, 8)) {
        if (*(u32*)p == key || *(u32*)(p + 4) == key)
            p = (char*)fn_1_274680(vec, (unsigned char*)p);
        else
            p += 8;
    }
}

// 12-byte entries: erase when the word at +8 equals key.
static void erase_stride12(char* vec, u32 key) {
    char* p = vec_base(vec);
    while (p < vec_end(vec, 12)) {
        if (*(u32*)(p + 8) == key)
            p = (char*)fn_1_275578(vec, (unsigned char*)p);
        else
            p += 12;
    }
}

// 128-byte entries: erase when the word at +8 or +0xC equals key.
static void erase_stride128(char* vec, u32 key) {
    char* p = vec_base(vec);
    while (p < vec_end(vec, 0x80)) {
        if (*(u32*)(p + 8) == key || *(u32*)(p + 0xc) == key)
            p = (char*)fn_1_274918(vec, (unsigned char*)p);
        else
            p += 0x80;
    }
}

// 8-byte entries: zero the first matching word of each entry.
static void zero_key(char* vec, u32 key) {
    for (char* p = vec_base(vec); p != vec_end(vec, 8); p += 8) {
        if (*(u32*)p == key)
            *(u32*)p = 0;
        else if (*(u32*)(p + 4) == key)
            *(u32*)(p + 4) = 0;
    }
}

// Erases self from a back-link list (key in word 0 of each 8-byte entry).
static void unlink_from_list(char* list, char* self) {
    char* p = vec_base(list);
    while (p < vec_end(list, 8)) {
        if (*(u32*)p == (u32)self)
            p = (char*)fn_1_97CE0(list, (unsigned char*)p);
        else
            p += 8;
    }
}

static u8 owner_flags(char* arg) {
    return *(u8*)(*(char**)(arg + 0x18) + 0x18);
}

extern "C" void fn_1_269F80(void* self, void* list, u32 key) {
    (void)self;
    erase_pairs((char*)list, key);
}

extern "C" void fn_1_2698A4(void* self_, void* arg_) {
    char* self = (char*)self_;
    char* arg = (char*)arg_;
    u32 key = (u32)arg;

    *(u8*)(self + 0x184) = 0;
    if (owner_flags(arg) & 0x80) {
        remove_words(self + 0x34, key);
    } else {
        remove_words(self + 0x28, key);
        remove_words(self + 0x1c, key);
    }
    remove_words(self + 0x80, key);
    remove_words(self + 0x8c, key);
    erase_pairs(self + 0x5c, key);
    erase_pairs(self + 0x98, key);
    erase_pairs(self + 0xb0, key);
    erase_pairs(self + 0xbc, key);

    u32 owner = (u32)*(char**)(arg + 0x18);
    remove_words(self + 0x74, owner);
    remove_words(self + 0x68, owner);

    if (owner_flags(arg) & 0x80) {
        erase_stride12(self + 0x1b8, key);
    } else {
        erase_stride12(self + 0x1a0, key);
        erase_stride12(self + 0x1ac, key);
    }
    erase_stride128(self + 0xf8, key);

    fn_1_269F80(self, self + 0xec, key);
    fn_1_269F80(self, self + 0xc8, key);
    fn_1_269F80(self, self + 0xe0, key);
    zero_key(self + 0xd4, key);
    unlink_from_list(arg + 8, self);
}
