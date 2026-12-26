// REL unit .text 0x21334..0x21594: per-frame controller/input state update.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Reads the 27 raw input values through fn_1_21040, maps each into its
// configured range (interpolating when the span is wide enough, clamping
// otherwise), tracks a rising/falling edge per entry and raises a mode when
// the stick leaves its outer band. Names are local placeholders: only
// offsets, constants and call targets are verified from retail.

typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

struct CtrlEntry {
    f32 value;    // 0x00
    s32 mode;     // 0x04
    s32 prev;     // 0x08
};

struct CtrlLimit {
    f32 lo;       // 0x00
    f32 hi;       // 0x04
    f32 inner;    // 0x08
    f32 outer;    // 0x0C
    f32 pad;      // 0x10
};

struct Controller {
    u8 pad[8];
    CtrlEntry entry[0x1B];   // 0x08
    u8 active;              // 0x14C
    f32 timer;              // 0x150
    CtrlLimit* limit;       // 0x154
};

struct FrameClock {
    u8 pad[4];
    struct Ticks {
        u8 pad[8];
        s32 count;          // 0x08
    }* sub;                 // 0x04
};

extern "C" void fn_1_20F50(Controller* c);
extern "C" void fn_1_21040(Controller* c, f32* out);
extern "C" void fn_1_4C5A4(void* player, s32 mode);
extern "C" void fn_1_4CC74(void* player);
extern "C" u8* lbl_1_bss_11FC8;
extern "C" u8* lbl_1_bss_12464;
extern "C" FrameClock* lbl_1_bss_84C0;

extern "C" void fn_1_21334(Controller* c) {
    fn_1_20F50(c);
    if (c->active == 0) {
        return;
    }
    f32 raw[0x1B];
    fn_1_21040(c, raw);
    u8 triggered = 0;
    s32 mode = 0;
    for (s32 i = 0; i < 0x1B; i++) {
        f32 v = raw[i];
        CtrlEntry* e = &c->entry[i];
        CtrlLimit* l = &c->limit[i];
        f32 span = l->hi - l->lo;
        if (span >= 0.05f) {
            f32 top = v < l->hi ? v : l->hi;
            f32 clamped = top > l->lo ? top : l->lo;
            e->value = (clamped - l->lo) / span;
        } else {
            e->value = v < l->lo ? 0.0f : 1.0f;
        }
        f32 value = e->value;
        s32 state = e->prev;
        if (value < l->inner) {
            state = 0;
        } else if (value > l->outer) {
            state = 1;
            if (i >= 10 && i < 0x1B) {
                triggered = 1;
                if (mode < 2) {
                    mode = 2;
                }
            }
            if (i >= 0 && i < 8) {
                triggered = 1;
                if (mode < 1) {
                    mode = 1;
                }
            }
        }
        if (state != e->prev) {
            switch (state) {
            case 0:
                e->mode = 1;
                break;
            case 1:
                e->mode = 0;
                break;
            }
            e->prev = state;
        } else {
            e->mode = 2;
        }
    }
    if (triggered != 0) {
        fn_1_4C5A4(lbl_1_bss_11FC8, mode);
        fn_1_4CC74(lbl_1_bss_12464);
        c->timer = 0.0f;
    } else {
        c->timer = c->timer + 0.001f * (f32)(unsigned int)lbl_1_bss_84C0->sub->count;
    }
}
