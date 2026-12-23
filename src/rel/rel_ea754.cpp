// REL unit .text 0xEA754..0xEA984: a HUD element that owns a sound resource at
// 0x5C. Names are placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

struct HudSoundElem {
    char pad0[4];       // 0x00
    void** vtable;      // 0x04
    char pad8[0x54];    // 0x08
    HudObj* sound;      // 0x5C
    int* voice;         // 0x60
    char actor[4];      // 0x64 (opaque, passed by address)
};

struct HudGameHeap {
    char pad[0x70];     // 0x00
    void* heap;         // 0x70
};

// Same object seen through its vtable (stored by hand at 0x04 above).
class HudElemHead {
public:
    int pad0;           // 0x00
};

class HudElemVirtual : public HudElemHead {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void setSound(HudObj* sound); // 0x34
};

extern "C" {
extern HudGameHeap* lbl_1_bss_730;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_data_138F8[];
extern const char lbl_1_data_135E8[];

void fn_1_EFBC4(void* self, void* mgr);
void fn_1_EFC8C(void* self, int flag);
void fn_1_EFDCC(void* self, const char* name, const char* value);
void fn_1_EC91C(void* self, void* snd);
HudObj* fn_801134F8(void* heap);
void fn_8011318C(HudObj* sound, int voice);
void fn_1_69010(void* pool, void* p);
void fn_80006E00(void* p);
int fn_8003D81C(const char* a, const char* b);
void fn_1_13A3B0(void* dst, const char* src, int w, int h);
}

extern "C" HudSoundElem* fn_1_EA754(HudSoundElem* self, void* mgr) {
    fn_1_EFBC4(self, mgr);
    self->vtable = lbl_1_data_138F8;
    self->sound = 0;
    self->voice = 0;
    void* heap = lbl_1_bss_730->heap;
    hudRelease(self->sound);
    self->sound = fn_801134F8(heap);
    return self;
}

struct HudSoundRef {
    HudObj* p;
    ~HudSoundRef() { hudRelease(p); }
};

// Destructor; `flag` > 0 also frees the object.
extern "C" HudSoundElem* fn_1_EA7E8(HudSoundElem* self, short flag) {
    if (self != 0) {
        self->vtable = lbl_1_data_138F8;
        if (self->voice != 0) {
            fn_8011318C(self->sound, *self->voice);
            fn_1_69010(lbl_1_bss_16CB0, self->voice);
        }
        hudRelease(self->sound);
        self->sound = 0;
        ((HudSoundRef*)&self->sound)->~HudSoundRef();
        fn_1_EFC8C(self, 0);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_EA8D8(HudSoundElem* self, const char* name, const char* value) {
    fn_1_EFDCC(self, name, value);
    if (fn_8003D81C(name, lbl_1_data_135E8) == 0) {
        fn_1_13A3B0(self->actor, value, 0x80, 0x80);
    }
}

extern "C" void fn_1_EA940(HudSoundElem* self, void* snd) {
    fn_1_EC91C(self, snd);
    ((HudElemVirtual*)self)->setSound(self->sound);
}
