// MetroTRK nubevent.c (plus TRKNubWelcome), .text 0x80009614..0x80009840.
// Functions are listed last-to-first (-inline auto,deferred reverses them).
// Retail names: fn_80009614 TRKConstructEvent, fn_8000962C TRKPostEvent.

#include "types.h"

typedef struct TRKEvent {
    u8 eventType;
    u32 eventID;
    s32 msgBufID;
} TRKEvent;

typedef struct TRKEventQueue {
    u8 mutex[4];
    int count;
    int next;
    TRKEvent events[2];
    u32 eventID;
} TRKEventQueue;

extern "C" {
extern TRKEventQueue lbl_8022E6D0;
void* fn_80003268(void* dst, const void* src, u32 n); // TRK_memcpy
int fn_8000DD68(void* mutex);                          // TRKReleaseMutex
int fn_8000DD70(void* mutex);                          // TRKAcquireMutex
int fn_8000DD78(void* mutex);                          // TRKInitializeMutex
void TRK_board_display(const char* version);
void TRKNubWelcome(void);
int TRKInitializeEventQueue(void);
int TRKGetNextEvent(TRKEvent* event);
int fn_8000962C(const TRKEvent* event);
void fn_80009614(TRKEvent* event, u8 eventType);
}

extern "C" void TRKNubWelcome(void) {
    TRK_board_display("MetroTRK for GAMECUBE v2.0");
}

extern "C" int TRKInitializeEventQueue(void) {
    fn_8000DD78(&lbl_8022E6D0);
    fn_8000DD70(&lbl_8022E6D0);
    lbl_8022E6D0.count = 0;
    lbl_8022E6D0.next = 0;
    lbl_8022E6D0.eventID = 0x100;
    fn_8000DD68(&lbl_8022E6D0);
    return 0;
}

extern "C" int TRKGetNextEvent(TRKEvent* event) {
    int status = 0;

    fn_8000DD70(&lbl_8022E6D0);
    if (lbl_8022E6D0.count > 0) {
        fn_80003268(event, &lbl_8022E6D0.events[lbl_8022E6D0.next], sizeof(TRKEvent));
        lbl_8022E6D0.next++;
        lbl_8022E6D0.count--;
        if (lbl_8022E6D0.next == 2) {
            lbl_8022E6D0.next = 0;
        }
        status = 1;
    }
    fn_8000DD68(&lbl_8022E6D0);
    return status;
}

extern "C" int fn_8000962C(const TRKEvent* event) {
    int ret = 0;

    fn_8000DD70(&lbl_8022E6D0);
    if (lbl_8022E6D0.count == 2) {
        ret = 0x100;
    } else {
        int slot = (lbl_8022E6D0.next + lbl_8022E6D0.count) % 2;
        fn_80003268(&lbl_8022E6D0.events[slot], event, sizeof(TRKEvent));
        lbl_8022E6D0.events[slot].eventID = lbl_8022E6D0.eventID;
        lbl_8022E6D0.eventID++;
        if (lbl_8022E6D0.eventID < 0x100) {
            lbl_8022E6D0.eventID = 0x100;
        }
        lbl_8022E6D0.count++;
    }
    fn_8000DD68(&lbl_8022E6D0);
    return ret;
}

extern "C" void fn_80009614(TRKEvent* event, u8 eventType) {
    event->eventType = eventType;
    event->eventID = 0;
    event->msgBufID = -1;
}
