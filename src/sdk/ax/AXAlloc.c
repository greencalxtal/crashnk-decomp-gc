// Dolphin SDK: AXAlloc (partial: .text 0x80177E98-0x801780BC).
// Source: doldecomp/dolsdk2004 src/ax/AXAlloc.c (CC0).
// fn_80177F24 / fn_80177FD8 are __AXAllocInit / __AXAllocQuit.
// The stacks stay in the auto data units: the rest of AXAlloc is in sdk_801780bc.cpp.
#include <dolphin/os.h>
#include <dolphin/ax.h>

#include <dolphin/__ax.h>

extern AXVPB* lbl_80244580[AX_PRIORITY_STACKS]; // __AXStackHead
extern AXVPB* lbl_80244600[AX_PRIORITY_STACKS]; // __AXStackTail
extern AXVPB* lbl_802977A8;                    // __AXCallbackStack

AXVPB* __AXGetStackHead(u32 priority) {
    return lbl_80244580[priority];
}

void __AXServiceCallbackStack(void) {
    AXVPB* p;

    for (p = __AXPopCallbackStack(); p; p = __AXPopCallbackStack()) {
        if (p->priority != 0) {
            if (p->callback != 0) {
                p->callback(p);
            }
            __AXRemoveFromStack(p);
            __AXPushFreeStack(p);
        }
    }
}

void fn_80177F24(void) {
    u32 i;

    lbl_802977A8 = 0;
    for (i = 0; i < AX_PRIORITY_STACKS; i++) {
        lbl_80244580[i] = lbl_80244600[i] = 0;
    }
}

void fn_80177FD8(void) {
    u32 i;

    lbl_802977A8 = 0;
    for (i = 0; i < AX_PRIORITY_STACKS; i++) {
        lbl_80244580[i] = lbl_80244600[i] = 0;
    }
}

void __AXPushFreeStack(AXVPB* p) {
    p->next = lbl_80244580[0];
    lbl_80244580[0] = p;
    p->priority = 0;
}

void __AXPushCallbackStack(AXVPB* p) {
    p->next1 = lbl_802977A8;
    lbl_802977A8 = p;
}
