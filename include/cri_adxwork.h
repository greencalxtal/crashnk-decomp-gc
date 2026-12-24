// Work area and helpers of the CRI ADX audio track of the CRI player object
// (retail 0x801CB300-0x801CCFB4). Offsets are retail ones.
#ifndef CRI_ADXWORK_H
#define CRI_ADXWORK_H

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

struct AdxParams {
    int w[7]; // [0] ?, [1] ?, [2] buffer, [3] channels, [4] work, [5] ?, [6] work (see ADXT_Create)
};

struct AdxInfo {
    int valid;    // 0x00
    int byteRate; // 0x04
    int ready;    // 0x08
    int nch;      // 0x0C
    int sfreq;    // 0x10
    int nsmpl;    // 0x14
};

struct AdxWork;
typedef void (*AdxSupplyFn)(void* self, char* data, int size, int* consumed);

struct AdxWork {
    void* adxt;           // 0x00
    void* sj;             // 0x04
    AdxParams params;     // 0x08
    int time;             // 0x24
    int scale;            // 0x28
    int paused;           // 0x2C
    int discard;          // 0x30
    int started;          // 0x34
    int skip;             // 0x38
    AdxSupplyFn supply;   // 0x3C
    int unk40;            // 0x40
    int svrFreq;          // 0x44
    int total;            // 0x48
};

#define ADXWORK(self) (*(AdxWork**)((char*)(self) + 0x1B74))

static inline AdxInfo* adxInfo(void* self) {
    char* p = (char*)FP(self, 0x2908);
    AdxWork* w = ADXWORK(self);
    if (p == 0) return 0;
    if (w->unk40 > 0) return 0;
    return (AdxInfo*)(p + 0xCFC);
}

#endif
