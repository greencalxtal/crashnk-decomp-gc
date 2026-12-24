// ig unit .text 0x80109FA8-0x8010A8C0
// Shared render-state objects of an effect (create/release) and the per
// instance state setup.
#include "ig/ig_object.h"

extern "C" {
extern igObject* lbl_80240304;
extern igObject* lbl_80240308;
extern igObject* lbl_8024030C;
extern igObject* lbl_8024031C;
extern char lbl_80217D50[];
void* fn_8005A8B4(void* self);
igObject* fn_8009ACD8(void* pool);
igObject* fn_80089F80(void* pool);
igObject* fn_80086BA8(void* pool);
igObject* fn_80098284(void* pool);
igObject* fn_8009878C(void* pool);
igObject* fn_800994A4(void* pool);
void fn_8013FF58(void* meta, igS32 idx, char* name, void* addr, igU8 value, igS32 flag);
}

struct EffectState {
    igU8 _00[0x20];
    igS32 _20;
    void* _24;
    igS32 _28;
    igU8 _2C[4];
    igU8 _30;
    igU8 _31[3];
    igS32 _34;
    igS32 _38;
    igU8 _3C[0x49 - 0x3C];
    igU8 _49;
    igU8 _4A[2];
    igObject* _4C;
    igObject* _50;
    igObject* _54;
    igObject* _58;
    igObject* _5C;
    igObject* _60;
    igObject* _64;
    igObject* _68;
    igObject* _6C;
};

// virtual call through the retail vtable with one integer argument
static inline void call(void* obj, int off, igS32 arg) {
    ((void (*)(void*, igS32))(*(void***)obj)[off / 4])(obj, arg);
}

// share an existing object
static inline void setRef(igObject*& slot, igObject* value) {
    if (value)
        value->addRef();
    if (slot)
        slot->release();
    slot = value;
}

// store a freshly created object, whose creation reference the slot keeps
static inline void setNew(igObject*& slot, igObject* value) {
    if (value)
        value->addRef();
    if (slot)
        slot->release();
    slot = value;
    if (value)
        value->release();
}

static inline void clearRef(igObject*& slot) {
    if (slot) {
        slot->release();
        slot = 0;
    }
}

extern "C" void fn_80109FA8(void* self) {
    if (!lbl_80240304) {
        lbl_80240304 = fn_8009ACD8(fn_8005A8B4(self));
        call(lbl_80240304, 0x74, 1);
        call(lbl_80240304, 0x58, 0);
    }
    if (!lbl_80240308) {
        lbl_80240308 = fn_80089F80(fn_8005A8B4(self));
        call(lbl_80240308, 0x74, 1);
    }
    if (!lbl_8024030C) {
        lbl_8024030C = fn_80089F80(fn_8005A8B4(self));
        call(lbl_8024030C, 0x74, 0);
    }
    if (!lbl_8024031C) {
        void* pool = fn_8005A8B4(self);
        if (lbl_8024031C)
            lbl_8024031C->release();
        lbl_8024031C = fn_80086BA8(pool);
        call(lbl_8024031C, 0x74, 0);
    }
}

extern "C" void fn_8010A0E8() {
    clearRef(lbl_80240304);
    clearRef(lbl_80240308);
    clearRef(lbl_8024030C);
    clearRef(lbl_8024031C);
}

extern "C" void fn_8010A1D4(EffectState* self) {
    igU8 flag = self->_49;
    flag = 1;
    fn_8013FF58(lbl_802329D0->_38, 7, lbl_80217D50, &flag, 1, 1);
    self->_49 = flag;

    setNew(self->_4C, fn_80098284(fn_8005A8B4(self)));
    call(self->_4C, 0x78, self->_20);
    call(self->_4C, 0x58, 0);
    setNew(self->_50, fn_8009878C(fn_8005A8B4(self)));
    call(self->_50, 0x74, 2);
    call(self->_50, 0x58, 0);
    setNew(self->_54, fn_800994A4(fn_8005A8B4(self)));
    *(igS32*)((char*)self->_54 + 0xC) = 2;
    call(self->_54, 0x58, 0);

    if (self->_24) {
        call(self->_24, 0x58, 0);
        setNew(self->_58, fn_8009878C(fn_8005A8B4(self)));
        call(self->_58, 0x74, 0);
        call(self->_58, 0x58, 0);
        call(self->_58, 0x78, self->_28);
        setNew(self->_5C, fn_800994A4(fn_8005A8B4(self)));
        *(igS32*)((char*)self->_5C + 0xC) = 1;
        call(self->_5C, 0x58, 0);
        if (self->_30)
            setRef(self->_60, lbl_80240308);
        else
            setRef(self->_60, lbl_8024030C);
    }

    if (self->_34) {
        setNew(self->_64, fn_80098284(fn_8005A8B4(self)));
        call(self->_64, 0x78, self->_34);
        call(self->_64, 0x58, 0);
        igObject* shared = self->_58;
        if (shared && self->_38 == self->_28) {
            setRef(self->_68, shared);
        } else {
            setNew(self->_68, fn_8009878C(fn_8005A8B4(self)));
            call(self->_68, 0x74, 0);
            call(self->_68, 0x58, 0);
            call(self->_68, 0x78, self->_38);
        }
        setNew(self->_6C, fn_800994A4(fn_8005A8B4(self)));
        *(igS32*)((char*)self->_6C + 0xC) = 0;
        call(self->_6C, 0x58, 0);
    }
}
