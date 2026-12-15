// Dolphin SDK: OSAlloc.
// Source: doldecomp/dolsdk2004 src/os/OSAlloc.c (CC0).
//
// Adapted for Crash Nitro Kart (GCNE7D): DLAddFront and DLExtract are `inline`
//     (inlined into their callers); DLLookup, DLOverlap, DLSize, OSAllocFixed,
//     OSDestroyHeap, OSAddToHeap, OSReferentSize, OSDumpHeap and
//     OSVisitAllocated are absent from this retail range and were removed.
//     ASSERTLINE/ASSERTMSGLINE are no-ops, as in the retail release build.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: every function byte-identical, .text 0x8017BA08..0x8017C078.
// Data: .data 0x8022A5E8..0x8022A904 (OSCheckHeap strings; the OSDumpHeap
//       strings after them stay with the auto object),
//       .sdata 0x80297450..0x80297454 (slot to 0x80297458),
//       .sbss 0x802978A0..0x802978B0 (HeapArray, NumHeaps, ArenaStart, ArenaEnd)
//
#include <dolphin/os.h>

#define ASSERTLINE(line, exp) ((void)0)
#define ASSERTMSGLINE(line, exp, ...) ((void)0)
#define OFFSET(addr, align) (((u32)(addr) & ((align)-1)))

#define ALIGNMENT 32
#define HEADERSIZE 32u
#define MINOBJSIZE 64u

#define InRange(cell, arenaStart, arenaEnd) \
    ((u32)arenaStart <= (u32)cell) && ((u32)cell < (u32)arenaEnd)

typedef struct Cell Cell;
typedef struct HeapDesc HeapDesc;

struct Cell {
    Cell* prev;
    Cell* next;
    s32 size;
};

struct HeapDesc {
    s32 size;
    Cell* free;
    Cell* allocated;
};

volatile int __OSCurrHeap = -1;

static HeapDesc* HeapArray;
static int NumHeaps;
static void* ArenaStart;
static void* ArenaEnd;

inline Cell* DLAddFront(Cell* list, Cell* cell) {
    cell->next = list;
    cell->prev = 0;
    if (list) {
        list->prev = cell;
    }
    return cell;
}

inline Cell* DLExtract(Cell* list, Cell* cell) {
    if (cell->next) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        return cell->next;
    }
    cell->prev->next = cell->next;
    return list;
}

static Cell* DLInsert(Cell* list, Cell* cell) {
    Cell* prev;
    Cell* next;

    for (next = list, prev = NULL; next != 0; prev = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }

    cell->next = next;
    cell->prev = prev;
    if (next) {
        next->prev = cell;
        if ((u8*)cell + cell->size == (u8*)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next) {
                next->prev = cell;
            }
        }
    }
    if (prev) {
        prev->next = cell;
        if ((u8*)prev + prev->size == (u8*)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

void* OSAllocFromHeap(int heap, u32 size) {
    HeapDesc* hd;
    Cell* cell;
    Cell* newCell;
    s32 leftoverSize;

    hd = &HeapArray[heap];
    size += 0x20;
    size = (size + 0x1F) & 0xFFFFFFE0;

    for (cell = hd->free; cell != NULL; cell = cell->next) {
        if ((signed)size <= (signed)cell->size) {
            break;
        }
    }

    if (cell == NULL) {
        return NULL;
    }

    leftoverSize = cell->size - size;
    if (leftoverSize < 0x40U) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = size;
        newCell = (void*)((u8*)cell + size);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != NULL) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev != NULL) {
            newCell->prev->next = newCell;
        } else {
            hd->free = newCell;
        }
    }

    hd->allocated = DLAddFront(hd->allocated, cell);
    return (u8*)cell + 0x20;
}

void OSFreeToHeap(int heap, void* ptr) {
    HeapDesc* hd;
    Cell* cell;

    cell = (void*)((u32)ptr - 0x20);
    hd = &HeapArray[heap];
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
}

int OSSetCurrentHeap(int heap) {
    int prev;

    prev = __OSCurrHeap;
    __OSCurrHeap = heap;
    return prev;
}

void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps) {
    u32 arraySize;
    int i;
    HeapDesc* hd;

    arraySize = maxHeaps * sizeof(HeapDesc);
    HeapArray = arenaStart;
    NumHeaps = maxHeaps;

    for (i = 0; i < NumHeaps; i++) {
        hd = &HeapArray[i];
        hd->size = -1;
        hd->free = hd->allocated = 0;
    }
    __OSCurrHeap = -1;
    arenaStart = (void*)((u32)((char*)HeapArray + arraySize));
    arenaStart = (void*)(((u32)arenaStart + 0x1F) & 0xFFFFFFE0);
    ArenaStart = arenaStart;
    ArenaEnd = (void*)((u32)arenaEnd & 0xFFFFFFE0);
    return arenaStart;
}

int OSCreateHeap(void* start, void* end) {
    int heap;
    HeapDesc* hd;
    Cell* cell;

    start = (void*)(((u32)start + 0x1FU) & ~((32)-1));
    end = (void*)(((u32)end) & ~((32)-1));

    for (heap = 0; heap < NumHeaps; heap++) {
        hd = &HeapArray[heap];
        if (hd->size < 0) {
            hd->size = (u32)end - (u32)start;
            cell = start;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            return heap;
        }
    }
    return -1;
}

// custom macro for OSCheckHeap
#define ASSERTREPORT(line, cond) \
    if (!(cond)) { OSReport("OSCheckHeap: Failed " #cond " in %d", line); return -1; }

s32 OSCheckHeap(int heap) {
    HeapDesc* hd;
    Cell* cell;
    s32 total = 0;
    s32 free = 0;

    ASSERTREPORT(893, HeapArray);
    ASSERTREPORT(894, 0 <= heap && heap < NumHeaps);
    hd = &HeapArray[heap];
    ASSERTREPORT(897, 0 <= hd->size);

    ASSERTREPORT(899, hd->allocated == NULL || hd->allocated->prev == NULL);

    for (cell = hd->allocated; cell; cell = cell->next) {
        ASSERTREPORT(902, InRange(cell, ArenaStart, ArenaEnd));
        ASSERTREPORT(903, OFFSET(cell, ALIGNMENT) == 0);
        ASSERTREPORT(904, cell->next == NULL || cell->next->prev == cell);
        ASSERTREPORT(905, MINOBJSIZE <= cell->size);
        ASSERTREPORT(906, OFFSET(cell->size, ALIGNMENT) == 0);
        total += cell->size;
        ASSERTREPORT(909, 0 < total && total <= hd->size);
    }

    ASSERTREPORT(917, hd->free == NULL || hd->free->prev == NULL);

    for (cell = hd->free; cell; cell = cell->next) {
        ASSERTREPORT(920, InRange(cell, ArenaStart, ArenaEnd));
        ASSERTREPORT(921, OFFSET(cell, ALIGNMENT) == 0);
        ASSERTREPORT(922, cell->next == NULL || cell->next->prev == cell);
        ASSERTREPORT(923, MINOBJSIZE <= cell->size);
        ASSERTREPORT(924, OFFSET(cell->size, ALIGNMENT) == 0);
        ASSERTREPORT(925, cell->next == NULL || (char*) cell + cell->size < (char*) cell->next);
        total += cell->size;
        free = (cell->size + free);
        free -= HEADERSIZE;
        ASSERTREPORT(929, 0 < total && total <= hd->size);
    }
    ASSERTREPORT(936, total == hd->size);
    return free;
}
