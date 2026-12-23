#ifndef REL_VV_EXP_GROUP_H
#define REL_VV_EXP_GROUP_H

// Explosion effect group (REL .text 0x200B2C..0x2017F4) and the state its
// functions share. Names are placeholders: only offsets, slots and call
// targets are verified from the retail code.

#include "ig/ig_object.h"

// Scene node: vtable slots after the 18 of igObject.
class VvNode : public igObject {
public:
    virtual igS32 childCount();            // 0x50
    virtual VvNode* child(igS32 index);    // 0x54
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64(igS32 mask, igS32 on);
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80(void* params);
    virtual void v84();
    virtual void v88();
    virtual void v8C(void* params);
    virtual void v90();
    virtual void v94(void* arg);
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
};

extern "C" {
void fn_800282F4(void* list, igS32 count, igS32 elementSize);
void fn_800288A4(void* list, igS32 index);
void* fn_8005A8B4(void* object);
void fn_8011CDF8(void* self);
void fn_80112E94(void* parent, void* child);
VvNode* fn_1_1FA96C(void* pool);
VvNode* fn_1_2031C4(void* pool);
}

class ExpList : public igContainer {
public:
    igS32 find(VvNode* value) {
        for (igS32 i = 0; i < _08; i++) {
            if (value == items[i])
                return i;
        }
        return -1;
    }
    void append(VvNode* value) {
        igS32 n = _08;
        if (n < _0C)
            _08++;
        else
            fn_800282F4(this, n + 1, 4);
        items[n] = value;
    }
    void remove(const void* key) {
        igS32 i = find(*(VvNode* const*)key);
        if (i >= 0)
            fn_800288A4(this, i);
    }
    VvNode** items;    // 0x10
};

// Random generator: slot 0x2C returns 0..2^31-1.
class ExpRandom {
public:
#ifdef PORT
    virtual void _portHeader0();
    virtual void _portHeader1();
#endif
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual igS32 next();
    igU32 _04;
    igU32 _08;
};

extern "C" {
extern ExpRandom lbl_1_bss_5B5FC;
extern ExpList* lbl_1_bss_5B608;    // every live group
}

struct ExpParamsA {
    void* parent;    // 0x00
    igU8 _04[0x48 - 4];
};
struct ExpParams {
    igU8 hasA;            // 0x00
    igU8 hasB;            // 0x01
    ExpParamsA a;         // 0x04
    igU8 b[0x118 - 0x4C]; // 0x4C
    igU8 hasSparks;       // 0x118
    igU8 sparksOn;        // 0x119
    igU32 sparks[1];      // 0x11C, size unknown
};

class ExpGroup : public VvNode {
public:
    igU8 _08[0x1C - 8];
    VvNode* _1C;
    VvNode* _20;
    igU8 active;       // 0x24
    igU8 _25[0x2C - 0x25];
    float interval;    // 0x2C
    float elapsed;     // 0x30
    bool on;           // 0x34
    VvNode* sparks;    // 0x38
    igU8 sparksOn;     // 0x3C

    void stop() {
        lbl_1_bss_5B5FC._04 = 0xFFFF;
        lbl_1_bss_5B5FC._08 = 0xFFFF;
        if (_1C) _1C->release();
        _1C = 0;
        if (_20) _20->release();
        _20 = 0;
        active = 0;
        fn_8011CDF8(this);
        VvNode* key = this;
        lbl_1_bss_5B608->remove(&key);
        if (lbl_1_bss_5B608->_08 == 0) {
            lbl_1_bss_5B608->release();
            lbl_1_bss_5B608 = 0;
        }
    }

    igS32 start(ExpParams* params) {
        if (params->hasA) {
            void* pool = fn_8005A8B4(this);
            if (_1C) _1C->release();
            _1C = fn_1_1FA96C(pool);
            _1C->v80(&params->a);
        }
        if (params->hasB) {
            void* pool = fn_8005A8B4(this);
            if (_20) _20->release();
            _20 = fn_1_2031C4(pool);
            _20->v8C(params->b);
            _20->vB0();
        }
        fn_80112E94(params->a.parent, this);
        active = 1;
        return 1;
    }
};

#endif
