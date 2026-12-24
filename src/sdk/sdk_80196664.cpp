// sdk unit .text 0x80196664-0x80196850
// Dolphin SDK GBA link library: init and the status commands.

#include <dolphin/os.h>

extern "C" {

extern void DSPInit(void);

typedef struct {
    u8 output[5];
    u8 input[3];
    u8 pad8[0xC];
    u8* status;           // 0x14
    u8 pad18[4];
    void* callback;       // 0x1C
    s32 ret;              // 0x20
    OSThreadQueue queue;  // 0x24
    u8 pad2C[4];
    OSTime delay;         // 0x30
    u8 pad38[0xC0];
    void* param;          // 0xF8
    u8 padFC[4];
} GBAControl;

extern GBAControl lbl_8025EFA0[4];
extern u8 lbl_8025EEA0[4][0x40];
extern OSResetFunctionInfo lbl_8022CE18;
extern s32 lbl_80297A08;

void fn_80197D50(void);
s32 fn_80197D84(s32 chan);
s32 fn_80197F14(s32 chan, s32 outputBytes, s32 inputBytes, void (*callback)(s32 chan));

void fn_80196664(s32 chan) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->ret != 0) {
        return;
    }
    if (gba->input[0] != 0 || gba->input[1] != 4) {
        gba->ret = 1;
        return;
    }
    *gba->status = gba->input[2] & 0x3A;
}

void fn_801966B8(void) {
    GBAControl* gba;
    s32 chan;

    for (chan = 0, gba = lbl_8025EFA0; chan < 4; chan++, gba++) {
        gba->delay = OSMicrosecondsToTicks(60);
        OSInitThreadQueue(&gba->queue);
        gba->param = lbl_8025EEA0[chan];
    }
    OSInitAlarm();
    DSPInit();
    lbl_80297A08 = 0;
    OSRegisterResetFunction(&lbl_8022CE18);
}

s32 fn_8019675C(s32 chan, u8* status, void* callback) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0;
    gba->status = status;
    gba->callback = callback;
    return fn_80197F14(chan, 1, 3, fn_80196664);
}

s32 fn_801967C0(s32 chan, u8* status) {
    s32 ret = fn_8019675C(chan, status, (void*)fn_80197D50);

    if (ret != 0) {
        return ret;
    }
    return fn_80197D84(chan);
}
}
