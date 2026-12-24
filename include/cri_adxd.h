// Decode handle of the CRI ADX server (16 slots of 0x9C bytes at lbl_8025FFB8)
// and the stream joint interface it reads from and writes to.
#ifndef CRI_ADXD_H
#define CRI_ADXD_H

#include "include/cri_adxb.h"

struct SjChunk {
    char* data;
    int len;
};

// vtable offsets: get 0x18, unget 0x1C, put 0x20, numData 0x24
class Sj {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void get(int line, int max, SjChunk* ck);
    virtual void unget(int line, SjChunk* ck);
    virtual void put(int line, SjChunk* ck);
    virtual int numData(int line);
};

struct Adxd {
    signed char used;                            // 0x00
    signed char stat;                            // 0x01: 1 header, 2 decoding, 3 end, 4 error
    signed char maxch;                           // 0x02
    signed char aiff;                            // 0x03 set when the format is 4
    Adxb* adx;                                   // 0x04
    Sj* sji;                                     // 0x08
    Sj* sjo[2];                                  // 0x0C
    SjChunk ckIn;                                // 0x14
    SjChunk ckOut[2];                            // 0x1C
    int nsmpl;                                   // 0x2C
    int nbyte;                                   // 0x30
    int pos;                                     // 0x34
    int limit;                                   // 0x38
    int trapPos;                                 // 0x3C
    int trapCnt;                                 // 0x40
    int trapByte;                                // 0x44
    void (*trap)(void*);                         // 0x48
    void* trapCtx;                               // 0x4C
    void (*filter)(void*, int, char*, int);      // 0x50
    void* filterCtx;                             // 0x54
    char hdr[0x40];                              // 0x58
    int hdrLen;                                  // 0x98
};

#endif
