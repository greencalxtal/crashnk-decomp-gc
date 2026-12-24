// ig unit .text 0x800E57F0-0x800E5CA8
// Per-frame renderer statistics and GX draw-sync bookkeeping.

#include "ig/ig_types.h"

typedef igS8 s8;
typedef igU8 u8;
typedef igU16 u16;
typedef igU32 u32;
typedef igS32 s32;
typedef igF32 f32;
typedef long long s64;

struct OSSemaphore {
    s32 count;
    void* head;
    void* tail;
};

struct FrameStats {
    f32 time, v1, v2, v3, v4, v5, v6, v7;
    s32 last;
};

struct StatState {
    FrameStats prev;   // +0x000 (0x8023B980)
    FrameStats cur;    // +0x024 (0x8023B9A4)
    s32 extra[2];      // +0x048
    s32 prevExtra[2];  // +0x050
    s32 needReset;     // +0x058
    s8 guard;          // +0x05C
};

struct SyncState {
    s32 counter;       // +0x00 (0x8023BBD8)
    s32 done;          // +0x04
    u16 token;         // +0x08
    u16 _0A;
    OSSemaphore sem;   // +0x0C
    s32 waits;         // +0x18
    s32 skips;         // +0x1C
};

extern "C" {
void* memset(void*, int, unsigned long);
void OSInitSemaphore(OSSemaphore* sem, s32 count);
s32 OSSignalSemaphore(OSSemaphore* sem);
s32 OSTryWaitSemaphore(OSSemaphore* sem);
s32 OSWaitSemaphore(OSSemaphore* sem);
void GXFlush(void);
u16 GXReadDrawSync(void);
void GXSetDrawSync(u16 token);
typedef void (*GXDrawSyncCallback)(u16 token);
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback cb);
f32 __cvt_sll_flt(s64 v);
extern u8 lbl_8023B790[];
extern FrameStats lbl_8023A278;
extern FrameStats lbl_8023B980;
extern FrameStats lbl_8023B9A4;
extern u8 lbl_8023B9E8[];
extern SyncState lbl_8023BBD8;
extern OSSemaphore lbl_8023BBE4;
extern s64 lbl_8023E168;
extern s64 lbl_8023ABD8;
extern s64 lbl_8023ABD0;
}

extern "C" void fn_800E57F0() {
    StatState* s = (StatState*)(lbl_8023B790 + 0x1F0);
    if (!s->guard) {
        s->needReset = 1;
        s->guard = 1;
    }
    if (s->needReset) {
        memset(&s->cur, 0, sizeof(FrameStats));
        s->extra[1] = 0;
        s->extra[0] = 0;
        s->needReset = 0;
    }
    s->prevExtra[1] = s->extra[1];
    s->prevExtra[0] = s->extra[0];
    s->prev = s->cur;
    s->cur = lbl_8023A278;
}

extern "C" f32 fn_800E592C(void* self, s32 metric) {
    FrameStats* prev = &lbl_8023B980;
    FrameStats* cur = &lbl_8023B9A4;
    f32 dt = cur->time - prev->time;
    f32 result = -1.0f;
    if (dt > 0.0f) {
        switch (metric) {
        case 4:
            result = dt;
            break;
        case 0:
            result = (cur->v2 - prev->v2) / dt;
            break;
        case 1:
            result = (cur->v3 - prev->v3) / dt;
            break;
        case 6:
            result = 1000.0f * ((cur->v4 - prev->v4) / 9216000.0f) / dt;
            break;
        case 7:
            result = 1000.0f * (cur->v5 / 9216000.0f);
            break;
        case 8:
            result = 1000.0f * (cur->v6 / 9216000.0f);
            break;
        case 2:
            result = (cur->v7 - prev->v7) / dt;
            break;
        case 3:
            result = __cvt_sll_flt(lbl_8023E168);
            break;
        case 0x3A:
            result = __cvt_sll_flt(lbl_8023ABD8) / dt;
            lbl_8023ABD8 = 0;
            break;
        case 0x3B:
            result = __cvt_sll_flt(lbl_8023ABD0) / dt;
            lbl_8023ABD0 = 0;
            break;
        }
    }
    return result;
}

// Draw-sync callback: widens the 15-bit token into the running frame number.
extern "C" void fn_800E5B0C(u16) {
    SyncState* s = (SyncState*)(lbl_8023B9E8 + 0x1F0);
    u16 t = GXReadDrawSync();
    if (t & 0x8000) {
        u32 low = t & 0x7FFF;
        u16 token = t & 0x7FFF;
        s32 value = (s->done & ~0x7FFF) + low;
        if (low < s->token) {
            value = (s->done & ~0x7FFF) + 0x10000 + token - 0x8000;
        }
        s->done = value;
        s->token = token;
        OSSignalSemaphore(&s->sem);
    }
}

extern "C" void fn_800E5B8C() {
    OSInitSemaphore(&lbl_8023BBE4, 0);
    GXSetDrawSyncCallback(fn_800E5B0C);
}

extern "C" s32 fn_800E5BC4() {
    s32 c = ++lbl_8023BBD8.counter;
    GXSetDrawSync((c & 0x7FFF) | 0x8000);
    return lbl_8023BBD8.counter;
}

// Block until the GPU has passed draw-sync frame `frame`.
extern "C" void fn_800E5C0C(s32 frame) {
    SyncState* s = (SyncState*)(lbl_8023B9E8 + 0x1F0);
    if (frame <= s->done) {
        s->skips++;
    } else {
        s->waits++;
        while (OSTryWaitSemaphore(&s->sem) > 0) {
        }
        while (frame > s->done) {
            GXSetDrawSync((s->counter & 0x7FFF) | 0x8000);
            GXFlush();
            OSWaitSemaphore(&s->sem);
        }
    }
}
