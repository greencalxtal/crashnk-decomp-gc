// Dolphin SDK: ARQ (ARAM request queue), retail .text 0x80177A80..0x80177B80
// (__ARQServiceQueueLo). The queue state (.sbss 0x80297780..0x802977A8) is defined
// here; sdk_80177b84.cpp (ARQ interrupt, ARQInit, ARQPostRequest) uses it.
// Written from the retail asm.

#include <dolphin/ar/arq.h>
#include <dolphin/ar/ar.h>

#ifdef __cplusplus
extern "C" {
#endif

ARQRequest* __ARQ_hi_head;   // 0x80297780
ARQRequest* __ARQ_hi_tail;   // 0x80297784
ARQRequest* __ARQ_lo_head;   // 0x80297788
ARQRequest* __ARQ_lo_tail;   // 0x8029778C
ARQRequest* __ARQ_hi_cur;    // 0x80297790: hi request in flight
ARQRequest* __ARQ_lo_cur;    // 0x80297794: lo request in flight
ARQCallback __ARQ_hi_cb;     // 0x80297798
ARQCallback __ARQ_lo_cb;     // 0x8029779C
u32 __ARQ_chunk;             // 0x802977A0: chunk size (4096 by default)
BOOL __ARQ_init_flag;        // 0x802977A4

// Starts the next chunk of the lo request in flight and advances it; the request
// stays current until the DMA interrupt clears it.
void __ARQServiceQueueLo(void) {
    ARQRequest* cur;

    if (__ARQ_lo_cur == NULL && __ARQ_lo_head != NULL) {
        __ARQ_lo_cur = __ARQ_lo_head;
        __ARQ_lo_head = __ARQ_lo_head->next;
    }
    cur = __ARQ_lo_cur;
    if (cur == NULL) {
        return;
    }
    if (cur->length > __ARQ_chunk) {
        if (cur->type == ARQ_TYPE_MRAM_TO_ARAM) {
            ARStartDMA(cur->type, cur->source, cur->dest, __ARQ_chunk);
        } else {
            ARStartDMA(cur->type, cur->dest, cur->source, __ARQ_chunk);
        }
    } else {
        if (cur->type == ARQ_TYPE_MRAM_TO_ARAM) {
            ARStartDMA(cur->type, cur->source, cur->dest, cur->length);
        } else {
            ARStartDMA(cur->type, cur->dest, cur->source, cur->length);
        }
        __ARQ_lo_cb = cur->callback;
    }
    cur->length -= __ARQ_chunk;
    cur->source += __ARQ_chunk;
    cur->dest += __ARQ_chunk;
}
#ifdef __cplusplus
}
#endif
