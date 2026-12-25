// MetroTRK message buffer and serial state, shared by the runtime TRK units.
#ifndef RUNTIME_TRK_BUF_H
#define RUNTIME_TRK_BUF_H

#include "types.h"

struct TrkBuf {
    u8 mutex[4];
    s32 inUse;
    u32 length;
    u32 position;
    u8 data[0x880];
};

struct TrkEvent {
    int type;
    int unk4;
    int bufferID;
};

extern "C" {
extern TrkBuf lbl_8022E700[3];
extern struct TrkSerial {
    int bufferID;
    TrkBuf* buffer;
    u8 state;
    s32 isEscape;
    u8 fcs;
} lbl_802300B4;

void fn_80009614(TrkEvent*, int);
void fn_8000962C(TrkEvent*);
int fn_8000999C(TrkBuf*);
int fn_80009F68(TrkBuf*, u8*);
void fn_8000A518(TrkBuf*, u32);
void fn_8000A548(TrkBuf*, int);
void fn_8000A588(int);
void* TRKGetBuffer(int);
}

#endif
