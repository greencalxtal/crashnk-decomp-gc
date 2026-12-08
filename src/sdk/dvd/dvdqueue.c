// Dolphin SDK: dvdqueue.
// Source: doldecomp/mkdd libs/dolphin/dvd/dvdqueue.c (CC0).
//
// Adapted for Crash Nitro Kart (GCNE7D): PopWaitingQueuePrio is `inline`;
//     __DVDIsBlockInWaitingQueue is removed.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: every function byte-identical, .text 0x801718E0..0x80171AD8.
// Data: .bss 0x80244358..0x80244378
//
#include "dolphin/dvd.h"

#define MAX_QUEUES 4
typedef struct
{
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
} DVDQueue;

static DVDQueue WaitingQueue[MAX_QUEUES];

void __DVDClearWaitingQueue(void)
{
    u32 i;

    for (i = 0; i < MAX_QUEUES; i++)
    {
        DVDCommandBlock *q;

        q = (DVDCommandBlock *)&(WaitingQueue[i]);
        q->next = q;
        q->prev = q;
    }
}

BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block)
{
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();

    q = (DVDCommandBlock *)&(WaitingQueue[prio]);

    q->prev->next = block;
    block->prev = q->prev;
    block->next = q;
    q->prev = block;

    OSRestoreInterrupts(enabled);

    return TRUE;
}

static inline DVDCommandBlock *PopWaitingQueuePrio(s32 prio)
{
    DVDCommandBlock *tmp;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();

    q = (DVDCommandBlock *)&(WaitingQueue[prio]);

    tmp = q->next;
    q->next = tmp->next;
    tmp->next->prev = q;

    OSRestoreInterrupts(enabled);

    tmp->next = (DVDCommandBlock *)NULL;
    tmp->prev = (DVDCommandBlock *)NULL;

    return tmp;
}

DVDCommandBlock *__DVDPopWaitingQueue(void)
{
    u32 i;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();

    for (i = 0; i < MAX_QUEUES; i++)
    {
        q = (DVDCommandBlock *)&(WaitingQueue[i]);
        if (q->next != q)
        {
            OSRestoreInterrupts(enabled);
            return PopWaitingQueuePrio((s32)i);
        }
    }

    OSRestoreInterrupts(enabled);

    return (DVDCommandBlock *)NULL;
}

BOOL __DVDCheckWaitingQueue(void)
{
    u32 i;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();

    for (i = 0; i < MAX_QUEUES; i++)
    {
        q = (DVDCommandBlock *)&(WaitingQueue[i]);
        if (q->next != q)
        {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }

    OSRestoreInterrupts(enabled);

    return FALSE;
}

BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block)
{
    BOOL enabled;
    DVDCommandBlock *prev;
    DVDCommandBlock *next;

    enabled = OSDisableInterrupts();

    prev = block->prev;
    next = block->next;

    if ((prev == (DVDCommandBlock *)NULL) || (next == (DVDCommandBlock *)NULL))
    {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    prev->next = next;
    next->prev = prev;

    OSRestoreInterrupts(enabled);

    return TRUE;
}
