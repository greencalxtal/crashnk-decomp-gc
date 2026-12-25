// ig unit .text 0x80034680-0x80034B84: statistics over the log: allocation
// totals between two records and per-name totals.
#include "ig/ig_event_log.h"
#include "string.h"

#define READ(id, out) ((igReadRecordFn)VFN(self, 0x60))(self, (id), (out))
#define NEXT(id) ((igNextRecordFn)VFN(self, 0x7C))(self, (id))

static inline bool isAllocationLike(igS32 type) {
    return type == 3 || type == 8 || type == 2 || type == 7;
}

extern "C" void fn_80034680(void* self, igS32 first, igS32 last, igS32* count, igS32* histogram,
                            igS32* liveCount, igS32* allocated, igS32* freed, igU32* current,
                            igU32* peak, igU32* largest, igU32* markA, igS32 idA, igS32 nthA,
                            igU32* markB, igS32 idB, igS32 nthB) {
    igEventRecord record;
    fn_80036CDC(&record);
    igS32 slots = LOG_INDEX(self)->count;
    if (last == -1)
        last = FLD(igS32, self, 0x20) - 1;
    igS32 seenA = -1;
    igS32 seenB = -1;
    *count = 0;
    if (histogram)
        memset(histogram, 0, 0x80);
    *liveCount = 0;
    *allocated = 0;
    *freed = 0;
    *current = 0;
    *peak = 0;
    *largest = 0;
    *markA = 0;
    *markB = 0;

    igS32 id = 0;
    igS32 i = 0;
    for (; i < first; i++)
        id = NEXT(id);
    do {
        igResult result = READ(id, &record);
        if (result.value != lbl_802339D8.value)
            break;
        igS32 type = record.type;
        (*count)++;
        if (histogram && type >= 0 && type < 0x20)
            histogram[type]++;
        switch (type) {
        case 1:
            *allocated += record._0C;
            *current = *allocated - *freed;
            if (*current > *peak)
                *peak = *current;
            if ((igU32)record._0C > *largest)
                *largest = record._0C;
            break;
        case 3:
            *freed += record._0C;
            *current = *allocated - *freed;
            break;
        case 13:
            if (idA == record._14 && (++seenA == nthA || nthA == -1))
                *markA = *current;
            if (idB == record._14 && (++seenB == nthB || nthB == -1))
                *markB = *current;
            break;
        }
        id = NEXT(id);
        i++;
        if (i >= last)
            break;
    } while (id != -1);

    for (igS32 j = 0; j < slots; j++) {
        igS32 slot = LOG_IDS(self)[j];
        if (slot != -1) {
            igResult result = READ(slot, &record);
            if (result.value != lbl_802339DC.value && record._04 >= first && record._04 <= last &&
                !isAllocationLike(record.type))
                (*liveCount)++;
        }
    }
    fn_80036E50(&record, -1);
}

extern "C" void fn_800349D8(void* self, igS32 first, igS32 last, const char* name, igS32* count6,
                            igS32* count8, igS32* total6, igS32* total8) {
    igEventRecord record;
    fn_80036CDC(&record);
    if (last == -1)
        last = FLD(igS32, self, 0x20) - 1;
    *count6 = 0;
    *count8 = 0;
    *total6 = 0;
    *total8 = 0;

    igS32 id = 0;
    igS32 i = 0;
    for (; i < first; i++)
        id = NEXT(id);
    do {
        igResult result = READ(id, &record);
        if (result.value != lbl_802339D8.value)
            break;
        if (record._30 && *record._30 && !strcmp(record._30, name)) {
            switch (record.type) {
            case 6:
                (*count6)++;
                *total6 += record._0C;
                break;
            case 8:
                (*count8)++;
                *total8 += record._0C;
                break;
            }
        }
        id = NEXT(id);
        i++;
        if (i >= last)
            break;
    } while (id != -1);
    fn_80036E50(&record, -1);
}
