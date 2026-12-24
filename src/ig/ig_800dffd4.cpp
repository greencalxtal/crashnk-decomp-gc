// ig unit .text 0x800DFFD4-0x800E024C: frame-rate statistics (fn_800DFFD4).
// Accumulates the frame and command times, rebuilds the "fps" text every
// 1.5 s, and prints it on the command line or draws it through slot 0x6C.
#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

class FrameStatsOwner {
public:
    IG_MWCC_VT_HEADER();
    virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01C(); virtual void v020(); virtual void v024();
    virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034();
    virtual void v038(); virtual void v03C(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054();
    virtual void v058(); virtual void v05C(); virtual void v060(); virtual void v064();
    virtual void v068();
    virtual void v06C(igS32 x, igS32 y, const char* text);
    igU8 _04[0x39 - 0x04];
    igU8 commandLineFrameRate;  // 0x39
};

// Function statics with their one-time guards, at lbl_8023ADC0 + 0x204.
struct FrameStats {
    igU8  _000[0x204];
    igF32 frameTime;    igS8 frameTimeInit;    // 0x204
    igF32 commandTime;  igS8 commandTimeInit;  // 0x20C
    igS32 frames;       igS8 framesInit;       // 0x214
    igF32 fps;          igS8 fpsInit;          // 0x21C
    igF32 msPerFrame;   igS8 msPerFrameInit;   // 0x224
    igF32 minTime;      igS8 minTimeInit;      // 0x22C
    igF32 maxTime;      igS8 maxTimeInit;      // 0x234
};

struct FrameStrings {
    igU8 _00[0x60];
    char text[0x64];      // 0x60
    char format[0x1C];    // 0xC4
    char printFormat[1];  // 0xE0
};

extern "C" {
extern igU8 lbl_8023ADC0[];
extern char lbl_80211D30[];
extern const igF32 lbl_801E7470;  // 0
extern const igF32 lbl_801E7488;  // 1
extern const igF32 lbl_801E748C;  // 1000
extern const igF32 lbl_801E7490;  // 1000000
extern const igF32 lbl_801E7494;  // 1.5
int sprintf(char* out, const char* format, ...);
void fn_8005E220(const char* format, ...);
void fn_8005E4F8();

void fn_800DFFD4(FrameStatsOwner* self, igF32 frameTime, igF32 commandTime) {
    FrameStrings* str = (FrameStrings*)lbl_80211D30;
    FrameStats* s = (FrameStats*)lbl_8023ADC0;

    if (!s->frameTimeInit) {
        s->frameTime = lbl_801E7470;
        s->frameTimeInit = 1;
    }
    if (!s->commandTimeInit) {
        s->commandTime = lbl_801E7470;
        s->commandTimeInit = 1;
    }
    if (!s->framesInit) {
        s->frames = 0;
        s->framesInit = 1;
    }
    if (!s->fpsInit) {
        s->fps = lbl_801E7470;
        s->fpsInit = 1;
    }
    if (!s->msPerFrameInit) {
        s->msPerFrame = lbl_801E7470;
        s->msPerFrameInit = 1;
    }
    if (!s->minTimeInit) {
        s->minTime = lbl_801E7490;
        s->minTimeInit = 1;
    }
    if (!s->maxTimeInit) {
        s->maxTime = lbl_801E7470;
        s->maxTimeInit = 1;
    }

    s->frameTime += frameTime;
    s->commandTime += commandTime;
    s->frames++;
    if (frameTime < s->minTime)
        s->minTime = frameTime;
    if (frameTime > s->maxTime)
        s->maxTime = frameTime;

    if (s->frameTime >= lbl_801E7494) {
        s->fps = (igF32)s->frames / s->frameTime;
        s->msPerFrame = lbl_801E748C * s->commandTime / (igF32)s->frames;
        sprintf(str->text, str->format, lbl_801E7488 / s->maxTime, lbl_801E7488 / s->minTime, s->fps, s->msPerFrame);
        s->frameTime = lbl_801E7470;
        s->commandTime = lbl_801E7470;
        s->frames = 0;
        s->minTime = lbl_801E7490;
        s->maxTime = lbl_801E7470;
    }

    if (self->commandLineFrameRate) {
        if (s->frames == 0) {
            fn_8005E220(str->printFormat, str->text);
            fn_8005E4F8();
        }
    } else {
        self->v06C(0, 0, str->text);
    }
}
}
