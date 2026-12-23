// main unit .text 0x8017A42C-0x8017A664
// Dolphin SDK AXVPB: __AXSetPBDefault and the VPB/PB table init (fn_8017A468,
// __AXVPBInit in the SDK). Equivalent: written from the retail asm; the init
// loops are not byte-matched. The tables are the globals defined in
// sdk/ax/AXVPB.c (__AXPB, __AXITD, __AXUpdates, __AXVPB and the counters).
#include "dolphin/os.h"
#include "dolphin/ax.h"
#include "dolphin/__ax.h"

extern "C" {

extern AXPB __AXPB[AX_MAX_VOICES];
extern AXPBITDBUFFER __AXITD[AX_MAX_VOICES];
extern AXPBU __AXUpdates[AX_MAX_VOICES];
extern AXVPB __AXVPB[AX_MAX_VOICES];
extern u32 __AXMaxDspCycles;
extern u32 __AXRecDspCycles;

void __AXSetPBDefault(AXVPB* p)
{
    p->pb.state = 0;
    p->pb.itd.flag = 0;
    p->sync = 0xA4;
    p->updateMS = 0;
    p->updateCounter = 0;
    p->updateWrite = p->updateData;
    p->pb.update.updNum[0] = 0;
    p->pb.update.updNum[1] = 0;
    p->pb.update.updNum[2] = 0;
    p->pb.update.updNum[3] = 0;
    p->pb.update.updNum[4] = 0;
}

// Zeroes the PB, ITD and VPB tables, then links each voice's PB and VPB to
// its neighbours and to its ITD and update buffers, and pushes it on the free
// stack. The zeroing is written as u32 stores like the retail loops.
void fn_8017A468(void)
{
    u32 i;
    u32* p;
    AXPB* ppb;
    AXPBITDBUFFER* ppbi;
    AXPBU* ppbu;
    AXVPB* pvpb;

    __AXMaxDspCycles = OS_BUS_CLOCK / 400;
    __AXRecDspCycles = 0;

    p = (u32*)__AXPB;
    for (i = 0; i < 0x3B00 / 4; i++) {
        *p++ = 0;
    }
    p = (u32*)__AXITD;
    for (i = 0; i < 0x1000 / 4; i++) {
        *p++ = 0;
    }
    p = (u32*)__AXVPB;
    for (i = 0; i < 0x8C80 / 4; i++) {
        *p++ = 0;
    }

    for (i = 0; i < AX_MAX_VOICES; i++) {
        ppb = &__AXPB[i];
        ppbi = &__AXITD[i];
        ppbu = &__AXUpdates[i];
        pvpb = &__AXVPB[i];

        pvpb->index = i;
        pvpb->updateWrite = pvpb->updateData;
        pvpb->itdBuffer = ppbi;
        __AXSetPBDefault(pvpb);

        if (i == AX_MAX_VOICES - 1) {
            pvpb->pb.nextHi = 0;
            pvpb->pb.nextLo = 0;
            ppb->nextHi = 0;
            ppb->nextLo = 0;
        } else {
            u32 next = (u32)ppb + sizeof(AXPB);
            pvpb->pb.nextHi = (u16)(next >> 16);
            pvpb->pb.nextLo = (u16)next;
            ppb->nextHi = (u16)(next >> 16);
            ppb->nextLo = (u16)next;
        }

        pvpb->pb.currHi = (u16)((u32)ppb >> 16);
        pvpb->pb.currLo = (u16)(u32)ppb;
        ppb->currHi = (u16)((u32)ppb >> 16);
        ppb->currLo = (u16)(u32)ppb;
        pvpb->pb.itd.bufferHi = (u16)((u32)ppbi >> 16);
        pvpb->pb.itd.bufferLo = (u16)(u32)ppbi;
        ppb->itd.bufferHi = (u16)((u32)ppbi >> 16);
        ppb->itd.bufferLo = (u16)(u32)ppbi;
        pvpb->pb.update.dataHi = (u16)((u32)ppbu >> 16);
        pvpb->pb.update.dataLo = (u16)(u32)ppbu;
        ppb->update.dataHi = (u16)((u32)ppbu >> 16);
        ppb->update.dataLo = (u16)(u32)ppbu;

        pvpb->priority = 1;
        __AXPushFreeStack(pvpb);
    }

    DCFlushRange(__AXPB, 0x3B00);
}

} // extern "C"
