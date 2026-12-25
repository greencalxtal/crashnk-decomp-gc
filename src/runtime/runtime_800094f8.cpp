// MetroTRK mainloop.c: TRKNubMainLoop, .text 0x800094F8..0x800095F0.

#include "types.h"

typedef struct TRKEvent {
    u8 eventType;
    u32 eventID;
    s32 msgBufID;
} TRKEvent;

enum {
    kNullEvent = 0,
    kShutdownEvent = 1,
    kRequestEvent = 2,
    kBreakpointEvent = 3,
    kExceptionEvent = 4,
    kSupportEvent = 5
};

extern "C" {
extern void* gTRKInputPendingPtr;
int TRKGetNextEvent(TRKEvent* event);
void TRKDestructEvent(TRKEvent* event);
void* TRKGetBuffer(int index);
int TRKDispatchMessage(void* buffer);
void TRKGetInput(void);
int TRKTargetContinue(void);
int TRKTargetInterrupt(TRKEvent* event);
int TRKTargetStopped(void);
int TRKTargetSupportRequest(void);
void TRKNubMainLoop(void);
}

extern "C" void TRKNubMainLoop(void) {
    TRKEvent event;
    int isShutdownRequested = 0;
    int isNewInput = 0;

    while (!isShutdownRequested) {
        if (TRKGetNextEvent(&event)) {
            isNewInput = 0;
            switch (event.eventType) {
            case kNullEvent:
                break;
            case kRequestEvent:
                TRKDispatchMessage(TRKGetBuffer(event.msgBufID));
                break;
            case kShutdownEvent:
                isShutdownRequested = 1;
                break;
            case kBreakpointEvent:
            case kExceptionEvent:
                TRKTargetInterrupt(&event);
                break;
            case kSupportEvent:
                TRKTargetSupportRequest();
                break;
            }
            TRKDestructEvent(&event);
        } else if (!isNewInput || *(u8*)gTRKInputPendingPtr != 0) {
            isNewInput = 1;
            TRKGetInput();
        } else {
            if (!TRKTargetStopped()) {
                TRKTargetContinue();
            }
            isNewInput = 0;
        }
    }
}
