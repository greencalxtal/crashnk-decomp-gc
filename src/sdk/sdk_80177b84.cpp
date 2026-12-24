// Dolphin SDK: ARQ interrupt, ARQInit/ARQReset, ARQPostRequest, plus the two AX
// init/quit wrappers at the end of the range. Retail .text 0x80177B84..0x80177E98.
// Written from the retail asm. The queue state is defined in sdk_80177a80.cpp.
// Data: .sdata 0x80297430..0x80297440 (__ARQVersion, __AXVersion).

#include <dolphin/ar/arq.h>
#include <dolphin/ar/ar.h>
#include <dolphin/os.h>

#ifdef __cplusplus
extern "C" {
#endif

const char* __ARQVersion = "<< Dolphin SDK - ARQ\trelease build: Sep  5 2002 05:34:29 (0x2301) >>";
const char* __AXVersion = "<< Dolphin SDK - AX\trelease build: Sep  5 2002 05:34:31 (0x2301) >>";

extern ARQRequest* __ARQ_hi_head;
extern ARQRequest* __ARQ_hi_tail;
extern ARQRequest* __ARQ_lo_head;
extern ARQRequest* __ARQ_lo_tail;
extern ARQRequest* __ARQ_hi_cur;
extern ARQRequest* __ARQ_lo_cur;
extern ARQCallback __ARQ_hi_cb;
extern ARQCallback __ARQ_lo_cb;
extern u32 __ARQ_chunk;
extern BOOL __ARQ_init_flag;

void __ARQServiceQueueLo(void);
void fn_80177B80(void);
void fn_80177F24(void);
void fn_8017A468(void);
void __AXSPBInit(void);
void __AXAuxInit(void);
void __AXClInit(void);
void __AXOutInit(void);
void fn_80177FD8(void);
void fn_8017A664(void);
void __AXSPBQuit(void);
void __AXAuxQuit(void);
void __AXClQuit(void);
void __AXOutQuit(void);

// Starts the whole hi request at the head of its queue (no chunking) and makes it current.
static void __ARQStartHi(void) {
    ARQRequest* req;

    req = __ARQ_hi_head;
    if (req == NULL) {
        return;
    }
    if (req->type == ARQ_TYPE_MRAM_TO_ARAM) {
        ARStartDMA(req->type, req->source, req->dest, req->length);
    } else {
        ARStartDMA(req->type, req->dest, req->source, req->length);
    }
    __ARQ_hi_cb = req->callback;
    __ARQ_hi_cur = req;
    __ARQ_hi_head = req->next;
}

void __ARQInterruptServiceRoutine(void) {
    if (__ARQ_hi_cb != NULL) {
        __ARQ_hi_cb((u32)__ARQ_hi_cur);
        __ARQ_hi_cur = NULL;
        __ARQ_hi_cb = NULL;
    } else if (__ARQ_lo_cb != NULL) {
        __ARQ_lo_cb((u32)__ARQ_lo_cur);
        __ARQ_lo_cur = NULL;
        __ARQ_lo_cb = NULL;
    }
    if (__ARQ_hi_head != NULL) {
        __ARQStartHi();
    }
    if (__ARQ_hi_cur == NULL) {
        __ARQServiceQueueLo();
    }
}

void ARQInit(void) {
    if (__ARQ_init_flag == TRUE) {
        return;
    }
    OSRegisterVersion(__ARQVersion);
    __ARQ_lo_head = NULL;
    __ARQ_hi_head = NULL;
    __ARQ_chunk = 0x1000;
    ARRegisterDMACallback(__ARQInterruptServiceRoutine);
    __ARQ_hi_cur = NULL;
    __ARQ_lo_cur = NULL;
    __ARQ_hi_cb = NULL;
    __ARQ_lo_cb = NULL;
    __ARQ_init_flag = TRUE;
}

void ARQPostRequest(ARQRequest* task, u32 owner, u32 type, u32 priority, u32 source, u32 dest,
                    u32 length, ARQCallback callback) {
    BOOL enabled;

    task->next = NULL;
    task->owner = owner;
    task->type = type;
    task->source = source;
    task->dest = dest;
    task->length = length;
    task->callback = callback ? callback : (ARQCallback)fn_80177B80;

    enabled = OSDisableInterrupts();
    if (priority == 1) {
        if (__ARQ_hi_head != NULL) {
            __ARQ_hi_tail->next = task;
        } else {
            __ARQ_hi_head = task;
        }
        __ARQ_hi_tail = task;
    } else if (priority == 0) {
        if (__ARQ_lo_head != NULL) {
            __ARQ_lo_tail->next = task;
        } else {
            __ARQ_lo_head = task;
        }
        __ARQ_lo_tail = task;
    }
    if (__ARQ_hi_cur == NULL && __ARQ_lo_cur == NULL) {
        if (__ARQ_hi_head != NULL) {
            __ARQStartHi();
        }
        if (__ARQ_hi_cur == NULL) {
            __ARQServiceQueueLo();
        }
    }
    OSRestoreInterrupts(enabled);
}

void fn_80177CC0(void) {
    __ARQ_init_flag = FALSE;
}

void fn_80177E28(void) {
    OSRegisterVersion(__AXVersion);
    fn_80177F24();
    fn_8017A468();
    __AXSPBInit();
    __AXAuxInit();
    __AXClInit();
    __AXOutInit();
}

void fn_80177E64(void) {
    fn_80177FD8();
    fn_8017A664();
    __AXSPBQuit();
    __AXAuxQuit();
    __AXClQuit();
    __AXOutQuit();
}
#ifdef __cplusplus
}
#endif
