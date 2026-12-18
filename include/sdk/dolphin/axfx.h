#ifndef _DOLPHIN_AXFX_H_
#define _DOLPHIN_AXFX_H_

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void* (*AXFXAllocFn)(u32 size);
typedef void (*AXFXFreeFn)(void* ptr);

void AXFXSetHooks(AXFXAllocFn alloc, AXFXFreeFn free);

#ifdef __cplusplus
}
#endif

#endif // _DOLPHIN_AXFX_H_
