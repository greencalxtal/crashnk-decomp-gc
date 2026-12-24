// ig unit .text 0x801464BC-0x801467DC
#include "ig/ig_event_dispatch.h"

extern "C" void fn_80028DC8(void* self, igU32 key, igU32 flag);

extern "C" const float lbl_801E7F88; // position scale
extern "C" const float lbl_801E7F8C; // position bias

// Slots are vtable offsets; the _10 object and `other` are assumed to share it.
struct IgLink {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50();
    virtual void v54(IgLink* other);
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68();
    virtual void v6C(IgLink* other, int width, int height);
    virtual void v70();
    virtual void v74(int* width, int* height);
    char _04[0xC];
    IgLink* _10;
};

extern "C" void fn_801464BC(IgLink* self, IgLink* other) {
    int width;
    int height;
    // r4 still holds `other` at this first call in retail
    self->_10->v54(other);
    self->v54(self->_10);
    self->v54(other);
    other->v74(&width, &height);
    self->v6C(other, width, height);
}

extern "C" void fn_80146570(void* self, igU32 key) {
    fn_80028DC8(*(void**)((char*)self + 0xC), key, 0);
}

// Pointer event: pixel position, turned into screen coordinates on first use.
struct IgPointerEvent {
    char _00[0xC];
    short px;      // +0x0C
    short py;      // +0x0E
    IgLink* view;  // +0x10
    igU8 valid;    // +0x14
    float x;       // +0x18
    float y;       // +0x1C

    void update() {
        int width;
        int height;
        view->v74(&width, &height);
        x = lbl_801E7F88 * ((float)px / (float)width - lbl_801E7F8C);
        y = lbl_801E7F88 * ((float)py / (float)height - lbl_801E7F8C);
        valid = 1;
    }
    float getX() {
        if (!valid)
            update();
        return x;
    }
    float getY() {
        if (!valid)
            update();
        return y;
    }
};

extern "C" void fn_80146598(IgDispatcher* self, void* unused, IgPointerEvent* ev) {
    int count = self->receivers->list->count;
    for (int i = 0; i < count; i++) {
        IgReceiver* r = self->receivers->list->data[i];
        float x = ev->getX();
        float y = ev->getY();
        if (r->v54(x, y))
            break;
    }
}
