// Dolphin SDK: OSReset (reset functions and reset-switch interrupt), retail .text 0x80180038..0x80180510.
// Source: doldecomp/mkdd libs/dolphin/os (CC0), adapted to the Crash Nitro Kart image.
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// __OSResetSWInterruptHandler follows doldecomp/dolsdk2004 src/os/OSResetSW.c.
#include <dolphin/os.h>
#include <dolphin/os/OSPriv.h>
#include <dolphin/OSRtcPriv.h>
#include <dolphin/hw_regs.h>

// VI registers, addressed from 0xCC002000 as retail does.
typedef struct VIHead {
  u16 vtr;
  u16 dcr; // display configuration
} VIHead;
volatile VIHead viRegs : 0xCC002000;

typedef struct OSResetQueue {
  OSResetFunctionInfo* first;
  OSResetFunctionInfo* last;
} OSResetQueue;

// Compiled as C (configure.py). Defined by sdk/os/OSReset.c.
extern void* ResetFunctionQueue_802978F0[2];
extern OSResetCallback lbl_802978F8;
extern BOOL lbl_802978FC;
extern u32 lbl_80297900[2];
extern u32 lbl_80297910; // reset switch stamp (OSTime), first word
extern u32 lbl_80297914; // second word of the stamp
BOOL __PADDisableRecalibration(BOOL disable);
void __OSReboot(u32 resetCode, u32 bootDol);
void __OSStopAudioSystem(void);
void ICFlashInvalidate(void);
OSTime __OSGetSystemTime(void);
void* memset(void*, int, unsigned long);

// The two words are one OSTime, high word first (big-endian, as retail stores it).
#define HoldDown (*(OSTime*)&lbl_80297910)
#define ResetFunctionQueue (*(OSResetQueue*)ResetFunctionQueue_802978F0)

OSThreadQueue __OSActiveThreadQueue : (OS_BASE_CACHED | 0x00DC);

void OSRegisterResetFunction(OSResetFunctionInfo* func) {
  OSResetFunctionInfo* tmp;
  OSResetFunctionInfo* iter;

  for (iter = ResetFunctionQueue.first; iter && iter->priority <= func->priority; iter = iter->next)
    ;

  if (iter == NULL) {
    tmp = ResetFunctionQueue.last;
    if (tmp == NULL) {
      ResetFunctionQueue.first = func;
    } else {
      tmp->next = func;
    }
    func->prev = tmp;
    func->next = NULL;
    ResetFunctionQueue.last = func;
    return;
  }

  func->next = iter;
  tmp = iter->prev;
  iter->prev = func;
  func->prev = tmp;
  if (tmp == NULL) {
    ResetFunctionQueue.first = func;
    return;
  }
  tmp->next = func;
}

static asm void Reset(register s32 resetCode) {
  // clang-format off
    nofralloc
    b lbl_8018315C
lbl_80183140:
    mfspr r8, HID0
    ori r8, r8, 8
    mtspr HID0, r8
    isync 
    sync
    nop 
    b lbl_80183160
lbl_8018315C:
    b lbl_8018317C
lbl_80183160:
    mftb r5, 268
lbl_80183164:
    mftb r6, 268
    subf r7, r5, r6
    cmplwi r7, 0x1124
    blt lbl_80183164
    nop 
    b lbl_80183180
lbl_8018317C:
    b lbl_8018319C
lbl_80183180:
    lis r8, 0xCC00
    ori r8, r8, 0x3000
    li r4, 3
    stw r4, 0x24(r8)
    stw r3, 0x24(r8)
    nop 
    b lbl_801831A0
lbl_8018319C:
    b lbl_801831A8
lbl_801831A0:
    nop 
    b lbl_801831A0
lbl_801831A8:
    b lbl_80183140
  // clang-format on
}

static inline BOOL CallResetFunctions(BOOL final) {
  OSResetFunctionInfo* info;
  BOOL err = FALSE;

  for (info = ResetFunctionQueue.first; info != NULL; info = info->next) {
    err |= (BOOL)!info->func(final);
  }
  err |= (BOOL)!__OSSyncSram();
  if (err) {
    return FALSE;
  }
  return TRUE;
}

static inline void KillThreads(void) {
  OSThread* thread;
  OSThread* next;

  for (thread = __OSActiveThreadQueue.head; thread; thread = next) {
    next = thread->linkActive.next;
    switch (thread->state) {
    case 1:
    case 4:
      OSCancelThread(thread);
      break;
    default:
      break;
    }
  }
}

void __OSDoHotReset(int resetCode) {
  OSDisableInterrupts();
  viRegs.dcr = 0;
  ICFlashInvalidate();
  Reset(resetCode * 8);
}

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu) {
  u32 padding[4];
  BOOL disableRecalibration; // as in retail: only set for OS_RESET_SHUTDOWN

  OSDisableScheduler();
  __OSStopAudioSystem();

  if (reset == OS_RESET_SHUTDOWN) {
    disableRecalibration = __PADDisableRecalibration(TRUE);
  }

  while (!CallResetFunctions(FALSE)) {
  }

  if (reset == OS_RESET_HOTRESET && forceMenu) {
    OSSram* sram;

    sram = __OSLockSram();
    sram->flags |= 0x40;
    __OSUnlockSram(TRUE);

    while (!__OSSyncSram()) {
    }
  }

  OSDisableInterrupts();
  CallResetFunctions(TRUE);
  LCDisable();
  if (reset == OS_RESET_HOTRESET) {
    __OSDoHotReset(resetCode);
  } else if (reset == OS_RESET_RESTART) {
    KillThreads();
    OSEnableScheduler();
    __OSReboot(resetCode, forceMenu);
  }

  KillThreads();
  memset((void*)0x80000040, 0, 0xCC - 0x40);
  memset((void*)0x800000D4, 0, 0xE8 - 0xD4);
  memset((void*)0x800000F4, 0, 0xF8 - 0xF4);
  memset((void*)0x80003000, 0, 0xC0);
  memset((void*)0x800030C8, 0, 0xD4 - 0xC8);
  memset((void*)0x800030E2, 0, 1);

  __PADDisableRecalibration(disableRecalibration);
}

u32 OSGetResetCode(void) {
  if (*(volatile u8*)0x800030E2 != 0) {
    return 0x80000000;
  }
  return (__PIRegs[9] & ~7) >> 3;
}

// mwcc turns peephole off after an asm function, as in retail OSReset.c; the
// handler below (retail OSResetSW.c) was built with it on.
#pragma peephole on

// Reset switch: debounce for 100 us, then latch and call the user callback once.
void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext* context) {
  HoldDown = __OSGetSystemTime();
  while (__OSGetSystemTime() - HoldDown < OSMicrosecondsToTicks(100) && !(__PIRegs[0] & 0x10000)) {
  }
  if (!(__PIRegs[0] & 0x10000)) {
    lbl_802978FC = lbl_80297900[0] = TRUE;
    __OSMaskInterrupts(0x200);
    if (lbl_802978F8) {
      OSResetCallback callback = lbl_802978F8;
      lbl_802978F8 = NULL;
      callback();
    }
  }
  __PIRegs[0] = 2;
}
