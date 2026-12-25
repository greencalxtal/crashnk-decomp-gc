// ig unit .text 0x80035044-0x800352E0: the hash of record offsets by key (the
// record's leading word): hash, insert, resize.
#include "ig/ig_event_log.h"

extern "C" void fn_800281F0(void* self, igS32 used, igS32 size);
extern "C" void fn_800282F4(void* array, igS32 count, igS32 elementSize);
extern "C" void fn_800326D4(void* self, int size);
extern "C" igS32 lbl_801F4FE8[]; /* [0]: the empty slot, -1 */

extern "C" igU32 fn_80035044(void* self, igU32 key) {
    igU32 slots = LOG_INDEX(self)->count;
    if (slots)
        return key % slots;
    return 0;
}

static inline void setSlot(void* self, igS32 slot, igS32 id) {
    igLogArray* index = LOG_INDEX(self);
    if (index->count != 0 && slot >= 0 && slot < index->count)
        ((igS32*)index->data)[slot] = id;
}

/* Linear probing over at most half the table; a longer run grows it (+0xBC). */
extern "C" void fn_8003506C(void* self, igU32 key, igS32 id) {
    for (;;) {
        igS32 slots = LOG_INDEX(self)->count;
        igS32 limit = slots / 2;
        igS32 i = 0;
        if (slots == 0)
            return;
        igS32 slot = ((igS32 (*)(void*, igU32))VFN(self, 0xB4))(self, key);
        do {
            igS32 other = LOG_IDS(self)[slot];
            if (other == -1) {
                setSlot(self, slot, id);
                return;
            }
            igU32 found;
            ((igReadKeyFn)VFN(self, 0x68))(self, other, &found);
            if (found == key) {
                setSlot(self, slot, id);
                return;
            }
            if (++slot >= slots)
                slot = 0;
        } while (++i < limit);
        ((void (*)(void*, igS32))VFN(self, 0xBC))(self, slots * 2);
    }
}

extern "C" void fn_800351A4(void* self, igS32 slots) {
    fn_800326D4(self, slots);
    if (slots >= LOG_INDEX(self)->count)
        fn_800281F0(LOG_INDEX(self), slots, 4);
    if (slots >= 0) {
        igLogArray* index = LOG_INDEX(self);
        if (slots <= index->capacity)
            index->count = slots;
        else
            fn_800282F4(index, slots, 4);
    }
    igLogArray* index = LOG_INDEX(self);
    for (igS32 i = 0; i < index->count; i++)
        ((igS32*)index->data)[i] = lbl_801F4FE8[0];

    const char* base = (const char*)LOG_BUFFER(self)->data;
    const char* end = base + LOG_BUFFER(self)->count;
    for (const char* p = base; p < end;) {
        igS32 offset = p - base;
        signed char length = p[1];
        igU32 key;
        igResult result = ((igReadKeyFn)VFN(self, 0x68))(self, offset, &key);
        p += 2;
        if (result.value == lbl_802339D8.value)
            ((void (*)(void*, igU32, igS32))VFN(self, 0xB8))(self, key, offset);
        p += length;
    }
}
