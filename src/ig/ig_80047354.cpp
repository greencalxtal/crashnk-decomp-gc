// ig unit .text 0x80047354-0x80047878
// Engine unit: the rest of the hashed record table of ig_80046fa0.cpp (list at
// +0x10, hash slots at +0x14, string tables at +0x18/+0x1C; records are 5 words,
// word 0 the key). Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_800281F0(void* list, igS32 cap, igS32 elemSize);
void fn_800282F4(void* list, igS32 n, igS32 elemSize);
void fn_8002878C(void* list, igS32 count, void* source);
void fn_80046F98(void* self, igS32 value);
char* fn_8006CC28(void* table, igS32 index);
igS32 fn_8006CD3C(void* table, const char* s);
char* strncpy(char* dst, const char* src, unsigned long n);
extern igS32 lbl_801F7D10;
}

/* Copies out the record with key `key`; either name buffer may be null. */
extern "C" void fn_80047354(igResult* out, void* self, igS32 key, char* name1,
                            unsigned long size1, igS32* word2, char* name2,
                            unsigned long size2, igS32* word4) {
    igS32 slot = ((igS32 (*)(void*, igS32))VFN(self, 0x6C))(self, key);
    igU32 status = lbl_802339DC.value;
    void* hash = FLD(void*, self, 0x14);
    igS32 size = FLD(igS32, hash, 8);
    igS32 i = 0;
    do {
        igS32 index = FLD(igS32*, hash, 0x10)[slot];
        if (index == -1)
            break;
        igS32* rec = FLD(igS32*, FLD(void*, self, 0x10), 0x10) + index * 5;
        if (rec[0] == key) {
            if (name1) {
                char* s = fn_8006CC28(FLD(void*, self, 0x18), rec[1]);
                if (s)
                    strncpy(name1, s, size1);
                else
                    name1[0] = 0;
            }
            *word2 = rec[2];
            if (name2) {
                char* s = fn_8006CC28(FLD(void*, self, 0x1C), rec[3]);
                if (s)
                    strncpy(name2, s, size2);
                else
                    name2[0] = 0;
            }
            *word4 = rec[4];
            status = lbl_802339D8.value;
            break;
        }
        if (++slot >= size)
            slot = 0;
    } while (++i < size);
    out->value = status;
}

/* Find (slot 0x5C), else add (slot 0x68); returns the record index. */
extern "C" igS32 fn_800474AC(void* self, igS32 key, const char* name1, igS32 word2,
                             const char* name2, igS32 word4) {
    igS32 index = ((igS32 (*)(void*, igS32))VFN(self, 0x5C))(self, key);
    if (index != -1)
        return index;
    return ((igS32 (*)(void*, igS32, const char*, igS32, const char*, igS32))VFN(self, 0x68))(
        self, key, name1, word2, name2, word4);
}

/* Appends a record unless the key is present; returns its index. */
extern "C" igS32 fn_80047534(void* self, igS32 key, const char* name1, igS32 word2,
                             const char* name2, igS32 word4) {
    igS32 index = ((igS32 (*)(void*, igS32))VFN(self, 0x5C))(self, key);
    if (index != -1)
        return index;
    index = FLD(igS32, FLD(void*, self, 0x10), 8) / 5;
    igS32 string1 = -1;
    igS32 string2 = -1;
    if (name1 && name1[0])
        string1 = fn_8006CD3C(FLD(void*, self, 0x18), name1);
    if (name2 && name2[0])
        string2 = fn_8006CD3C(FLD(void*, self, 0x1C), name2);
    igS32 rec[5];
    rec[0] = key;
    rec[1] = string1;
    rec[2] = word2;
    rec[3] = string2;
    rec[4] = word4;
    void* list = FLD(void*, self, 0x10);
    igS32 count = FLD(igS32, list, 8);
    igS32 capacity = FLD(igS32, list, 0xC);
    if (count + 5 > capacity && capacity * 2 >= count)
        fn_800281F0(list, capacity * 2, 4);
    fn_8002878C(FLD(void*, self, 0x10), 5, rec);
    ((void (*)(void*, igS32, igS32))VFN(self, 0x70))(self, key, index);
    return index;
}

extern "C" igU32 fn_80047668(void* self, igU32 key) {
    igS32 n = FLD(igS32, self, 0xC);
    if (n)
        return key % (igU32)n;
    return 0;
}

/* Puts `value` in the first empty hash slot from the key's slot; after probing
 * half the table it grows it (slot 0x74) and returns 0. */
extern "C" igS32 fn_8004768C(void* self, igS32 key, igS32 value) {
    void* hash = FLD(void*, self, 0x14);
    igS32 count = FLD(igS32, hash, 8);
    igS32 tries = 0;
    igS32 half = count / 2;
    if (count == 0)
        return 1;
    igS32 slot = ((igS32 (*)(void*, igS32))VFN(self, 0x6C))(self, key);
    hash = FLD(void*, self, 0x14);
    do {
        igS32* slots = FLD(igS32*, hash, 0x10);
        if (slots[slot] == -1) {
            igS32 n = FLD(igS32, hash, 8);
            if (n != 0 && slot >= 0 && slot < n)
                slots[slot] = value;
            return 1;
        }
        if (++slot >= count)
            slot = 0;
    } while (++tries < half);
    ((void (*)(void*, igS32))VFN(self, 0x74))(self, count << 1);
    return 0;
}

/* Rebuilds the hash table with `n` slots. */
extern "C" void fn_80047768(void* self, igS32 n) {
    fn_80046F98(self, n);
    void* hash = FLD(void*, self, 0x14);
    if (n >= FLD(igS32, hash, 8))
        fn_800281F0(hash, n, 4);
    hash = FLD(void*, self, 0x14);
    if (n >= 0) {
        if (n <= FLD(igS32, hash, 0xC))
            FLD(igS32, hash, 8) = n;
        else
            fn_800282F4(hash, n, 4);
    }
    hash = FLD(void*, self, 0x14);
    igS32 i;
    igS32 count = FLD(igS32, hash, 8);
    for (i = 0; i < count; i++)
        FLD(igS32*, hash, 0x10)[i] = lbl_801F7D10;
    void* list = FLD(void*, self, 0x10);
    igS32* data = FLD(igS32*, list, 0x10);
    igS32* end = data + FLD(igS32, list, 8) / 5 * 5;
    igS32* rec;
    for (rec = data; rec < end; rec += 5) {
        if (!((igU8 (*)(void*, igS32, igS32))VFN(self, 0x70))(self, rec[0], (rec - data) / 5))
            break;
    }
}
