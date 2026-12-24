// main_rel unit .text 0x797C4-0x7990C
// Loads the difficulty tuning table.
#include "dolphin/types.h"

extern "C" void* lbl_1_bss_E78;

extern "C" char* fn_1_7A27C(void* self);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);

struct Factory {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);  // 0x2C
};

struct Reader {
    Factory* factory;
};

struct Difficulty {
    u8 pad0[0x10];
    u8 loaded;       // 0x10
    u8 pad11[3];
    u32 nextTime;    // 0x14
    u32 startTime;   // 0x18
    u32 step;        // 0x1C
    u8 pad20[0xC];
    f32 weights[17]; // 0x2C, by place difference to the leader + 8
    f32 base;        // 0x70
    f32 scale;       // 0x74
    f32 lastLap;     // 0x78
};

extern "C" void fn_1_797C4(Difficulty* self) {
    Reader* reader = (Reader*)fn_1_6EE4(lbl_1_bss_E78, fn_1_7A27C(self));
    self->lastLap = fn_1_1798B0(reader, 2, 0);
    self->nextTime = 1000.0f * fn_1_1798B0(reader, 3, 0);
    self->startTime = self->nextTime;
    self->step = 1000.0f * fn_1_1798B0(reader, 4, 0);
    for (s32 i = 0; i < 17; i++) {
        self->weights[i] = fn_1_1798B0(reader, i + 7, 0);
    }
    f32 lo = fn_1_1798B0(reader, 31, 2);
    f32 hi = fn_1_1798B0(reader, 32, 2);
    self->base = lo;
    self->scale = hi - lo;
    fn_1_179630(reader, -1);
    reader->factory->release(reader);
    self->loaded = 1;
}
