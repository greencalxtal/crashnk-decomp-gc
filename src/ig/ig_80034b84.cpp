// ig unit .text 0x80034B84-0x80035044: walks of the record-offset hash table
// (lookup by key, live count, iteration, free by function name).
#include "ig/ig_event_log.h"
#include "string.h"

extern "C" char lbl_801F4FE0[]; /* "main" */

static inline bool isAllocationLike(igS32 type) {
    return type == 3 || type == 8 || type == 2 || type == 7;
}

extern "C" igS32 fn_80034B84(void* self, igU32 key) {
    igS32 slot = ((igS32 (*)(void*, igU32))VFN(self, 0xB4))(self, key);
    igS32 slots = LOG_INDEX(self)->count;
    igS32 i = 0;
    do {
        igS32 id = LOG_IDS(self)[slot];
        if (id == -1)
            return -1;
        igU32 found;
        ((igReadKeyFn)VFN(self, 0x68))(self, id, &found);
        if (found == key)
            return id;
        if (++slot >= slots)
            slot = 0;
    } while (++i < slots);
    return -1;
}

extern "C" igS32 fn_80034C4C(void* self, igS32 offset) {
    igLogArray* buffer = LOG_BUFFER(self);
    igS32 size = buffer->count;
    if (offset > size)
        return -1;
    const char* p = (const char*)buffer->data + offset;
    if ((igU32)(signed char)p[0] >= 0x20)
        return -1;
    signed char length = p[1];
    if (length > *(igS32*)lbl_801F4A68)
        return -1;
    igS32 next = offset + length + 2;
    if (next < size)
        return next;
    return -1;
}

extern "C" igS32 fn_80034CC0(void* self) {
    igS32 slots = LOG_INDEX(self)->count;
    igEventRecord record;
    fn_80036CDC(&record);
    igS32 live = 0;
    for (igS32 i = 0; i < slots; i++) {
        igS32 id = LOG_IDS(self)[i];
        if (id != -1) {
            igResult result = ((igReadRecordFn)VFN(self, 0x60))(self, id, &record);
            if (result.value != lbl_802339DC.value && !isAllocationLike(record.type))
                live++;
        }
    }
    fn_80036E50(&record, -1);
    return live;
}

extern "C" igS32 fn_80034D9C(void* self, igS32* iterator) {
    igS32 slots = LOG_INDEX(self)->count;
    igEventRecord record;
    fn_80036CDC(&record);
    while (*iterator < slots) {
        igS32 id = LOG_IDS(self)[*iterator];
        if (id != -1) {
            igResult result = ((igReadRecordFn)VFN(self, 0x60))(self, id, &record);
            if (result.value != lbl_802339DC.value && !isAllocationLike(record.type)) {
                (*iterator)++;
                fn_80036E50(&record, -1);
                return id;
            }
        }
        (*iterator)++;
    }
    fn_80036E50(&record, -1);
    return -1;
}

typedef igResult (*SplitFn)(void* self, const char* path, char* dir, igS32 dirMax, char** dirOut,
                            char* name, igS32 nameMax, char** nameOut);

/* Marks as freed (type 3) every live record whose call stack has `function`
 * below "main". */
extern "C" void fn_80034E9C(void* self, const char* function) {
    igS32 slots = LOG_INDEX(self)->count;
    igEventRecord record;
    fn_80036CDC(&record);
    void* writer = FLD(void*, self, 0x54);
    if (!(igU8)((igU32 (*)(void*))VFN(writer, 0x58))(writer)) {
        fn_80036E50(&record, -1);
        return;
    }
    for (igS32 i = 0; i < slots; i++) {
        igS32 id = LOG_IDS(self)[i];
        if (id == -1)
            continue;
        igResult result = ((igReadRecordFn)VFN(self, 0x60))(self, id, &record);
        if (result.value == lbl_802339DC.value || record.type == 3 || !record._48)
            continue;
        for (; *record._48; record._48++) {
            char dir[0x100];
            char* dirOut;
            char* nameOut;
            ((SplitFn)VFN(self, 0x94))(self, *record._48, dir, 0xFF, &dirOut, 0, 0, &nameOut);
            if (!strcmp(dir, lbl_801F4FE0))
                break;
            if (strstr(dir, function)) {
                record.type = 3;
                record._40 = 0;
                record._44 = 0;
                ((void (*)(void*, igEventRecord*, igS32))VFN(self, 0x5C))(self, &record, -1);
            }
        }
    }
    fn_80036E50(&record, -1);
}
