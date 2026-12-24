// ig unit .text 0x80046FA0-0x80047354
// Engine unit (7 functions): hashed table of 5-word records (list at +0x10,
// hash slots at +0x14, string tables at +0x18/+0x1C). Lists keep the count at
// +8, capacity +0xC, data +0x10. Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_800281F0(void* list, igS32 cap, igS32 elemSize);
void fn_800282F4(void* list, igS32 n, igS32 elemSize);
void fn_8006C978(void* self, int value);
void fn_8006C980(void* self, int value);
void fn_8006C988(void* self);
void fn_8006C9E4(void* self);
char* fn_8006CC28(void* table, igS32 index);
char* strncpy(char* dst, const char* src, unsigned long n);
}

extern "C" void fn_80046FA0(void* self) {
    igS32 n = FLD(igS32, self, 8) * 5;
    void* list = FLD(void*, self, 0x10);
    if (n >= FLD(igS32, list, 8))
        fn_800281F0(list, n, 4);
    ((void (*)(void*, igS32))VFN(self, 0x74))(self, FLD(igS32, self, 0xC));
    fn_8006C978(FLD(void*, self, 0x18), FLD(igS32, self, 8) << 2);
    fn_8006C980(FLD(void*, self, 0x18), FLD(igS32, self, 8));
    fn_8006C988(FLD(void*, self, 0x18));
    fn_8006C978(FLD(void*, self, 0x1C), 0x1000);
    fn_8006C980(FLD(void*, self, 0x1C), 0x100);
    fn_8006C988(FLD(void*, self, 0x1C));
}

/* Sets the count to 0 and frees the storage. `off` is the list member. */
static inline void clearList(void* self, igS32 off) {
    void* list = FLD(void*, self, off);
    if (FLD(igS32, list, 0xC) >= 0)
        FLD(igS32, list, 8) = 0;
    else
        fn_800282F4(list, 0, 4);
    list = FLD(void*, self, off);
    if (FLD(igS32, list, 8) <= 0)
        fn_800281F0(list, 0, 4);
}

extern "C" void fn_80047044(void* self) {
    clearList(self, 0x10);
    if (FLD(void*, self, 0x14))
        clearList(self, 0x14);
    fn_8006C9E4(FLD(void*, self, 0x18));
    fn_8006C9E4(FLD(void*, self, 0x1C));
}

extern "C" igS32 fn_8004710C(void* self) {
    return FLD(igS32, self, 8) != 0;
}

extern "C" igS32 fn_8004711C(void* self) {
    return FLD(igS32, FLD(void*, self, 0x10), 8) / 5;
}

extern "C" void fn_80047130(igResult* out, void* self, igS32 records) {
    igS32 n = records * 5;
    void* list = FLD(void*, self, 0x10);
    if (n >= 0) {
        if (n <= FLD(igS32, list, 0xC))
            FLD(igS32, list, 8) = n;
        else
            fn_800282F4(list, n, 4);
    }
    *out = lbl_802339D8;
}

/* Copies record `index` out; either name buffer may be null. */
extern "C" void fn_80047198(igResult* out, void* self, igS32 index, igS32* word0, char* name1,
                            unsigned long size1, igS32* word2, char* name2,
                            unsigned long size2, igS32* word4) {
    igU32 status = lbl_802339DC.value;
    if (index >= 0 && index * 5 < FLD(igS32, FLD(void*, self, 0x10), 8)) {
        igS32* rec = FLD(igS32*, FLD(void*, self, 0x10), 0x10) + index * 5;
        *word0 = rec[0];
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
    }
    out->value = status;
}

/* Linear probe of the hash slots (+0x14) from the key's hash (slot 0x6C);
 * returns the record index or -1. */
extern "C" igS32 fn_800472A4(void* self, igS32 key) {
    igS32 slot = ((igS32 (*)(void*, igS32))VFN(self, 0x6C))(self, key);
    void* hash = FLD(void*, self, 0x14);
    igS32 size = FLD(igS32, hash, 8);
    igS32 found = -1;
    igS32 i = 0;
    do {
        igS32 index = FLD(igS32*, hash, 0x10)[slot];
        if (index == -1)
            return -1;
        if (FLD(igS32*, FLD(void*, self, 0x10), 0x10)[index * 5] == key) {
            found = index;
            break;
        }
        if (++slot >= size)
            slot = 0;
    } while (++i < size);
    return found;
}
