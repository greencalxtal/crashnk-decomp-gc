// REL unit .text 0x216B88..0x216DDC: mutex-guarded ring buffer of
// 0x40C-byte commands at arg0 (read index +0, write index +4, mutex
// at +0x40C8). fn_1_216C1C pushes (returns false when full),
// fn_1_216D08 pops (returns false when empty); indices advance with
// the retail modulo-16 arithmetic.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void OSLockMutex(void* mutex);
void OSUnlockMutex(void* mutex);
void* memcpy(void* dst, const void* src, u32 n);
}

static inline u32 nextIdx(u32 cur) {
    u32 n = cur + 1;
    u32 s = n >> 31;
    u32 t = (n << 28) - s;
    return ((t << 4) | (t >> 28)) + s;
}

extern "C" void fn_1_216B88(void* arg0) {
    char* p = (char*)arg0;
    OSLockMutex(p + 0x40C8);
    *(u32*)p = 0;
    *(u32*)(p + 4) = 0;
    OSUnlockMutex(p + 0x40C8);
}

extern "C" s32 fn_1_216BCC(void* arg0) {
    char* p = (char*)arg0;
    OSLockMutex(p + 0x40C8);
    s32 result = *(s32*)p == *(s32*)(p + 4);
    OSUnlockMutex(p + 0x40C8);
    return result;
}

extern "C" s32 fn_1_216C1C(void* arg0, void* arg1) {
    char* p = (char*)arg0;
    char* src = (char*)arg1;
    OSLockMutex(p + 0x40C8);
    u32 writeIdx = *(u32*)(p + 4);
    u32 readIdx = *(u32*)p;
    u32 next = nextIdx(writeIdx);
    u8 stored = (u8)(next == readIdx) == 0;
    if (stored) {
        char* slot = p + writeIdx * 0x40C + 8;
        *(u32*)slot = *(u32*)src;
        *(u32*)(slot + 4) = *(u32*)(src + 4);
        memcpy(slot + 8, src + 8, 0x400);
        *(u32*)(slot + 0x408) = *(u32*)(src + 0x408);
        *(u32*)(p + 4) = nextIdx(*(u32*)(p + 4));
    }
    OSUnlockMutex(p + 0x40C8);
    return stored;
}

extern "C" s32 fn_1_216D08(void* arg0, void* arg1) {
    char* p = (char*)arg0;
    char* dst = (char*)arg1;
    OSLockMutex(p + 0x40C8);
    u32 writeIdx = *(u32*)(p + 4);
    u32 readIdx = *(u32*)p;
    u8 popped = (u8)(writeIdx == readIdx) == 0;
    if (popped) {
        char* slot = p + readIdx * 0x40C + 8;
        *(u32*)dst = *(u32*)slot;
        *(u32*)(dst + 4) = *(u32*)(slot + 4);
        memcpy(dst + 8, slot + 8, 0x400);
        *(u32*)(dst + 0x408) = *(u32*)(slot + 0x408);
        *(u32*)p = nextIdx(*(u32*)p);
    }
    OSUnlockMutex(p + 0x40C8);
    return popped;
}
