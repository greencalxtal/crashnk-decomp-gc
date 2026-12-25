// The log object of ig 0x80033A50-0x80036CDC: packed records in a byte buffer,
// decoded into a 0x90-byte record.
#ifndef IG_EVENT_LOG_H
#define IG_EVENT_LOG_H

#include "ig/ig_object.h"

#define VFN(obj, off) (*(void**)((igU8*)*(void**)(obj) + (off)))
#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

/* The record built by fn_80036CDC and filled by vtable +0x60 (fn_80033A50). */
struct igEventRecord {
    igS32 type;
    igS32 _04;
    igU32 _08;
    igS32 _0C;
    igS32 _10;
    igS32 _14;
    igS32 _18;
    const char* _1C;
    igS32 _20;
    igS32 _24;
    const char* _28;
    const char* _2C;
    const char* _30;
    const char* _34;
    const char* _38;
    const char* _3C;
    const char* _40;
    igS32 _44;
    const char** _48;
    igU32 channelFlags;
    igS32 channel[16];
};

/* Array header: count at +8, capacity at +0xC, elements at +0x10. */
struct igLogArray {
    igU8  _00[8];
    igS32 count;
    igS32 capacity;
    void* data;
};

#define LOG_BUFFER(self) FLD(igLogArray*, self, 0x48) /* packed bytes */
#define LOG_INDEX(self) FLD(igLogArray*, self, 0x4C)  /* hash table of record offsets */
#define LOG_IDS(self) ((igS32*)LOG_INDEX(self)->data)

typedef igResult (*igReadRecordFn)(void* self, igS32 offset, igEventRecord* out); /* +0x60 */
typedef igResult (*igReadKeyFn)(void* self, igS32 offset, igU32* out);            /* +0x68 */
typedef igS32 (*igNextRecordFn)(void* self, igS32 offset);                        /* +0x7C */

extern "C" void fn_80036CDC(void* record);
extern "C" void fn_80036E50(void* record, igS32 flag);
extern "C" igResult lbl_802339D8;
extern "C" igResult lbl_802339DC;
extern "C" char lbl_801F4A68[]; /* +0: newest record length accepted (0x40) */

/* 7 bits per byte, low group first, bit 7 = more. */
static inline igU32 igReadUnsigned(const char*& p) {
    igS32 shift = 0;
    igU32 value = 0;
    for (;;) {
        signed char c = *p++;
        value |= (c & 0x7F) << shift;
        if (!(c & 0x80))
            break;
        shift += 7;
    }
    return value;
}

/* Same, and bit 6 of the last byte extends the highest set bit upwards. */
static inline igS32 igReadSigned(const char*& p) {
    igS32 shift = 0;
    igS32 value = 0;
    for (;;) {
        signed char c = *p;
        value |= (c & 0x7F) << shift;
        if (!(c & 0x80)) {
            if (c & 0x40) {
                igS32 mask = 0x80000000;
                while (!(value & mask))
                    mask >>= 1;
                value |= mask;
            }
            break;
        }
        p++;
        shift += 7;
    }
    p++;
    return value;
}

/* Little-endian 32-bit word. */
static inline igU32 igReadWord(const char* p) {
    const igU8* b = (const igU8*)p;
    return b[0] | (b[1] << 8) | (b[2] << 16) | ((igU32)b[3] << 24);
}

#endif
