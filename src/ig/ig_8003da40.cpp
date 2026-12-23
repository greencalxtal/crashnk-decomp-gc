// Engine unit .text 0x8003DA40..0x8003DC10: Gamecube memory pool singleton and arena helpers.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_types.h"

extern "C" {
void OSInit();
void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaHi(void* hi);
void OSSetArenaLo(void* lo);
}

extern "C" {
extern void* lbl_80233B78;
extern char lbl_80233074[];
extern igU8 lbl_80233078;
extern igU32 lbl_801FCD60[];
void fn_8006EF64(void* self, igU32* info);
}

class Pool {
public:
    virtual void v08();
    virtual void release(); /* +0x0C */
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual igU32 getUsed(); /* +0x30 */
};

extern "C" void fn_8003DA40() {
    if (!lbl_80233078) {
        lbl_80233078 = 1;
        OSInit();
    }
    if (lbl_80233B78 == 0)
        lbl_80233B78 = lbl_80233074;
}

extern "C" void fn_8003DA98() {
    if (lbl_80233B78 != 0)
        ((Pool*)lbl_80233B78)->release();
}

extern "C" igS32 fn_8003DAD8() {
    return 6;
}

extern "C" void fn_8003DAE0(Pool* self, igU32* info) {
    igU32 hi = (igU32)OSGetArenaHi();
    fn_8006EF64(self, info);
    info[0] = hi - lbl_801FCD60[0];
    info[5] = hi - self->getUsed();
}

extern "C" igU32 fn_8003DB54(void* self, igU32 size) {
    igU32 lo = (igU32)OSGetArenaLo();
    if (lo & 0xFFF)
        lo = (lo & ~0xFFF) + 0x1000;
    igS32 end = lo + size;
    if (end > (igS32)OSGetArenaHi())
        return -1;
    OSSetArenaLo((void*)end);
    return lo;
}

extern "C" igS32 fn_8003DBC0(void* self, igS32 size) {
    igS32 hi = (igS32)OSGetArenaHi() - size;
    if (hi < (igS32)OSGetArenaLo())
        return -1;
    OSSetArenaHi((void*)hi);
    return hi;
}
