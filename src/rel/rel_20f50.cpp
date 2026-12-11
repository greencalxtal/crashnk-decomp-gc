// REL unit .text 0x20F50..0x2128C: controller poll and the 27-entry raw
// input snapshot.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_1_20F50 asks the global input interface for the device state, keeps the
// previous value to flag a change, notifies the interface on a change and
// stores the new repeat byte. fn_1_21040 fills 27 floats: analog axes from
// slot 0x14 (four values per pair of sticks, negatives clamped to zero),
// the button byte pair from slot 0x18, and 17 single values from slot 0x18.
// Names are local placeholders: only offsets, constants, vtable slots and
// call targets are verified from retail.

typedef unsigned char u8;
typedef float f32;

struct InputInterface {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual int v10(void* dev);                                  // +0x10
    virtual void v14(void* dev, int idx, f32* a, f32* b);        // +0x14
    virtual f32 v18(void* dev, int idx);                         // +0x18
    virtual void v1C();
    virtual void v20(void* dev, int v);                          // +0x20
    virtual void v24(void* dev, int v);                          // +0x24
    virtual int v28(void* dev);                                  // +0x28
};

struct InputObject {
    int pad;                // 0x00
    InputInterface base;    // 0x04
};

struct Controller {
    void* dev;      // 0x00
    u8 byte4;       // 0x04
    u8 byte5;       // 0x05
    u8 byte6;       // 0x06
    u8 pad[5];
};

extern "C" InputObject* lbl_1_bss_7178;

extern "C" u8 fn_1_20F50(Controller* c) {
    u8 old = c->byte4;
    c->byte4 = (u8)lbl_1_bss_7178->base.v10(c->dev);
    c->byte5 = c->byte4 != old;
    if (c->byte4 != 0) {
        if (c->byte5 != 0) {
            lbl_1_bss_7178->base.v20(c->dev, 0);
            lbl_1_bss_7178->base.v24(c->dev, c->byte6);
        }
        c->byte6 = (u8)lbl_1_bss_7178->base.v28(c->dev);
    }
    return c->byte6;
}

extern "C" void fn_1_21040(Controller* c, f32* out) {
    InputInterface* base = &lbl_1_bss_7178->base;
    int i = 0;
    while (i < 0x1B) {
        if (i >= 0 && i < 8) {
            f32 a;
            f32 b;
            base->v14(c->dev, i / 4, &a, &b);
            out[i + 0] = a > 0.0f ? a : 0.0f;
            out[i + 1] = -a > 0.0f ? -a : 0.0f;
            out[i + 2] = b > 0.0f ? b : 0.0f;
            out[i + 3] = -b > 0.0f ? -b : 0.0f;
            i += 4;
        } else if (i >= 8 && i < 10) {
            if (c->byte5 != 0) {
                out[i + 0] = (f32)(unsigned int)(c->byte4 != 0);
                out[i + 1] = (f32)(unsigned int)c->byte4;
            } else {
                out[i + 0] = 0.0f;
                out[i + 1] = 0.0f;
            }
            i += 2;
        } else {
            out[i] = base->v18(c->dev, i - 10);
            i += 1;
        }
    }
}
