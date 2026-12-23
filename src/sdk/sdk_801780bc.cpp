// Dolphin SDK: AX voice stacks (.text 0x801780BC-0x80178360).
// Source: doldecomp/dolsdk2004 src/ax/AXAlloc.c and src/ax/AXVPB.c (CC0), adapted.
// The stack heads/tails are the AXAlloc.c globals lbl_80244580 / lbl_80244600
// (one AXVPB* per priority) and lbl_802977A8 (the callback stack).
#include <dolphin/os.h>
#include <dolphin/ax.h>

#include <dolphin/__ax.h>

extern AXVPB* lbl_80244580[AX_PRIORITY_STACKS]; // __AXStackHead
extern AXVPB* lbl_80244600[AX_PRIORITY_STACKS]; // __AXStackTail
extern AXVPB* lbl_802977A8;                    // __AXCallbackStack

AXVPB* __AXPopCallbackStack(void) {
    AXVPB* p = lbl_802977A8;

    if (p != 0) {
        lbl_802977A8 = (AXVPB*)p->next1;
    }
    return p;
}

void __AXRemoveFromStack(AXVPB* p) {
    AXVPB** head = &lbl_80244580[p->priority];
    AXVPB** tail = &lbl_80244600[p->priority];

    if (*head == *tail) {
        *tail = 0;
        *head = 0;
        return;
    }
    if (p == *head) {
        *head = (AXVPB*)p->next;
        (*head)->prev = 0;
        return;
    }
    if (p == *tail) {
        *tail = (AXVPB*)p->prev;
        (*tail)->next = 0;
        return;
    }
    {
        AXVPB* prev = (AXVPB*)p->prev;
        AXVPB* next = (AXVPB*)p->next;

        prev->next = next;
        next->prev = prev;
    }
}

void AXFreeVoice(AXVPB* p) {
    BOOL level = OSDisableInterrupts();

    __AXRemoveFromStack(p);
    if (p->pb.state == 1) {
        p->depop = 1;
    }
    __AXSetPBDefault(p);
    p->next = lbl_80244580[0];
    lbl_80244580[0] = p;
    p->priority = 0;
    OSRestoreInterrupts(level);
}

AXVPB* AXAcquireVoice(u32 priority, void (*callback)(void*), u32 userContext) {
    BOOL level;
    AXVPB* p;
    AXVPB** head;
    AXVPB** tail;
    u32 i;

    level = OSDisableInterrupts();
    p = lbl_80244580[0];
    if (p != 0) {
        lbl_80244580[0] = (AXVPB*)p->next;
    }

    // No free voice on the bottom stack: steal one from the lowest-priority
    // stack that has one, and run its callback.
    if (p == 0) {
        head = &lbl_80244580[1];
        tail = &lbl_80244600[1];
        for (i = 1; i < priority; i++, head++, tail++) {
            p = 0;
            if (*head != 0) {
                if (*head == *tail) {
                    p = *head;
                    *tail = 0;
                    *head = 0;
                } else if (*tail != 0) {
                    p = *tail;
                    *tail = (AXVPB*)p->prev;
                    (*tail)->next = 0;
                }
            }
            if (p != 0) {
                if (p->pb.state == 1) {
                    p->depop = 1;
                }
                if (p->callback != 0) {
                    p->callback(p);
                }
                break;
            }
        }
    }

    if (p != 0) {
        AXVPB** slot = &lbl_80244580[priority];

        p->next = *slot;
        p->prev = 0;
        if (p->next != 0) {
            ((AXVPB*)p->next)->prev = p;
        } else {
            lbl_80244600[priority] = p;
        }
        *slot = p;
        p->priority = priority;
        p->callback = callback;
        p->userContext = userContext;
        __AXSetPBDefault(p);
    }

    OSRestoreInterrupts(level);
    return p;
}
