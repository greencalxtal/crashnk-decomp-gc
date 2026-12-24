// main_rel unit .text 0x117010-0x118AB4
// Post-race results screen: per-frame update of the leaderboard widgets.
#include "global.h"
#include "stddef.h"

struct Vec3f {
    f32 x, y, z;
    Vec3f() {}
    Vec3f(const Vec3f& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3f& operator=(const Vec3f& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Pool {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void Free(void* p); // 0x2C
};

struct Scene {
#define D(n) virtual void n();
    D(v08) D(v0C) D(v10) D(v14) D(v18) D(v1C) D(v20) D(v24) D(v28) D(v2C)
    D(v30) D(v34) D(v38) D(v3C) D(v40) D(v44) D(v48) D(v4C) D(v50) D(v54)
    D(v58) D(v5C) D(v60) D(v64) D(v68) D(v6C) D(v70) D(v74) D(v78) D(v7C)
    virtual void Insert(s32 index, void* node); // 0x80
};

struct Record {
    D(v08) D(v0C) D(v10) D(v14) D(v18) D(v1C) D(v20) D(v24) D(v28) D(v2C)
    D(v30)
#undef D
    virtual u64 Get(s32 key); // 0x34, the result's first word is in the high half
};

struct Widget {
    Pool* pool; // 0x00, vtable at 0x04
    virtual void Destroy(s32 mode);                          // 0x08
    virtual void SetPos(const Vec3f* pos);                   // 0x0C
    virtual const Vec3f* GetPos();                           // 0x10
    virtual void* GetNode();                                 // 0x14
    virtual void Update(s32 dt);                             // 0x18
    virtual void MoveTo(s32 time, const void* pos, f32 spd); // 0x1C
    s32 unk8;
    u8 unkC[4];
    u8 unk10;
    u8 unk11[3];
    Vec3f unk14;

    void Reset() {
        if (unk10 != 0 || unk8 > 0) {
            SetPos(&unk14);
            unk10 = 0;
            unk8 = 0;
        }
    }
    bool Idle() const { return unk10 == 0 && unk8 <= 0; }
};

#define AT(type, base, off) (*(type*)((char*)(base) + (off)))

struct Screen {
    void* unk0;
    Scene* scene;          // 0x04
    u8 unk8[8];
    u8 unk10;
    u8 unk11[3];
    Widget* rows[8];       // 0x14
    Widget* unk34;
    Widget* unk38;
    Widget* unk3C;
    Widget* unk40;
    Widget* unk44;
    Widget* unk48;
    Widget* unk4C;
    Widget* unk50;
    Widget* unk54;
    Widget* unk58;
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_84C0;
extern u8 lbl_1_bss_482F8;
extern s8 lbl_1_bss_482F9;

void fn_1_125814(Screen* self, void* parent, s32 state);
void fn_1_1217D8(Screen* self, void* parent, s32 state);
void fn_80112E94(void* parent, void* node);
void fn_8011318C(void* parent, void* node);
void fn_8014E7E4(void* obj, const f32* size);
Widget* fn_1_121334(void* owner, void* desc, void* arg);
Widget* fn_1_11FBF0(void* owner, void* desc, void* arg);
Widget* fn_1_11F26C(void* owner, s32 a, s32 b, u8 c, void* arg);
Widget* fn_1_118B84(void* owner);
void fn_1_121024(Widget* w);
u8 fn_1_4B5BC(const char* name, s32 arg);
s32 fn_1_12FE18(s32 arg);
Record* fn_1_20900(void* mgr, s32 arg);
void fn_1_1A2EDC(s32 a, s32 b, s32 c);
}

static inline bool IsMode(s32 mode, s32 sub) {
    return AT(s32, lbl_1_bss_28B0, 0x180) == mode && AT(s32, lbl_1_bss_28B0, 0x184) == sub;
}

static inline void Popup(Screen* self, f32 x) {
    self->unk54->Reset();
    AT(u8, self->unk54, 0x48) = 0;
    Vec3f pos;
    pos.x = x;
    pos.y = 400.0f;
    pos.z = 0.0f;
    self->unk54->MoveTo(1, &pos, 1000.0f);
}

// Slide to (x, y) taken from a layout record: {time, speed, x, y} at the given offsets.
static inline void Show(Widget* w, const void* layout, s32 xy, s32 time, s32 speed) {
    Vec3f pos;
    pos.x = AT(f32, layout, xy);
    pos.y = AT(f32, layout, xy + 4);
    pos.z = 0.0f;
    w->MoveTo(AT(s32, layout, time), &pos, AT(f32, layout, speed));
}

static inline void ShowTitle(Screen* self) {
    Widget* w = self->unk34;
    if (w != NULL) {
        w->Reset();
        Show(w, AT(void*, w, 0xAC), 0x3C, 0x34, 0x38);
    }
}

static inline void ShowSubtitle(Screen* self) {
    Widget* w = self->unk38;
    if (w != NULL && AT(void*, w, 0x38) != NULL) {
        w->Reset();
        Show(w, AT(void*, w, 0x38), 0x108, 0x100, 0x104);
    }
}

static inline void ShowIcons(Widget* menu) {
    for (s32 i = 0; i < 3; i++) {
        Widget** icons = (Widget**)((char*)menu + 0x3C);
        if (icons[i] != NULL) {
            AT(s32, icons[i], 0x6C) = 0;
            icons[i]->Reset();
            icons[i]->MoveTo(1, AT(char*, menu, 0x38) + 0x4C0 + i * 0xC, 1000.0f);
        }
    }
}

static inline void Park(Screen* self, s32 off, bool stop, s32 dest) {
    Widget* menu = self->unk40;
    Widget*& w = AT(Widget*, menu, off);
    if (stop && w != NULL) {
        AT(s32, w, 0x6C) = 0;
    }
    if (w != NULL) {
        w->MoveTo(0xC8, AT(char*, menu, 0x38) + dest, 1000.0f);
    }
}

static inline void Step(Screen* self, s32 time, s32 next) {
    if (self->unk54->Idle()) {
        AT(u8, self->unk54, 0x48) = 1;
        Vec3f pos;
        pos.x = 700.0f;
        pos.y = 400.0f;
        pos.z = 0.0f;
        self->unk54->MoveTo(time, &pos, 1000.0f);
        AT(s32, self, 0xB94) = next;
    }
}

extern "C" void fn_1_117010(Screen* self, void* parent, s32 state) {
    if (AT(s32, lbl_1_bss_28B0, 0x4C) > 1 || AT(u8, lbl_1_bss_950, 0x369) != 0 ||
        AT(s32, lbl_1_bss_28B0, 0x180) == 3 || AT(s32, lbl_1_bss_28B0, 0x180) == 4) {
        fn_1_125814(self, parent, state);
        return;
    }

    if (self->unk10 != 0) {
        self->unk10 = 0;
        fn_1_1217D8(self, parent, state);
    }

    if (AT(u8, self, 0x5A0) != 0) {
        if (state == 2) {
            AT(u8, self, 0x5A0) = 0;
            AT(u8, self, 0x5A1) = 1;
            for (s32 i = 0; i < 8; i++) {
                if (self->rows[i] != NULL) {
                    self->rows[i]->Reset();
                    Widget* row = self->rows[i];
                    s32 column;
                    char* entry; // {s32 time; f32 speed; Vec3f offset}
                    if (i < 4) {
                        column = i;
                        entry = AT(char*, row, 0x4C) + 0x390;
                    } else {
                        column = i - 4;
                        entry = AT(char*, row, 0x4C) + 0x3A4;
                    }
                    Vec3f pos = *row->GetPos();
                    pos.x += AT(f32, entry, 0x8);
                    pos.y += AT(f32, entry, 0xC);
                    pos.z += AT(f32, entry, 0x10);
                    pos.x = column * AT(f32, AT(char*, row, 0x4C), 0x3D0) + pos.x;
                    row->MoveTo(AT(s32, entry, 0), &pos, AT(f32, entry, 4));
                    AT(u8, row, 0x5C) = 1;
                }
            }
            if (self->unk34 != NULL) {
                self->unk34->Reset();
            }
            ShowTitle(self);
            if (self->unk38 != NULL) {
                self->unk38->Reset();
            }
            ShowSubtitle(self);
            self->unk48 = fn_1_121334(self->unk0, (char*)self + 0x61C, (char*)self + 0x5C);
            fn_80112E94(self->scene, self->unk48->GetNode());
            if (self->unk54 != NULL) {
                Popup(self, -640.0f);
                AT(s32, self, 0xB94) = 1;
            }
        } else if (state != 0) {
            AT(u8, self, 0x5A0) = 0;
            for (s32 i = 0; i < 8; i++) {
                if (self->rows[i] != NULL) {
                    self->rows[i]->Reset();
                    Vec3f pos;
                    pos.x = AT(f32, self, 0x88);
                    pos.y = AT(f32, self, 0x8C);
                    pos.z = 0.0f;
                    self->rows[i]->MoveTo(AT(s32, self, 0x7C) + AT(s32, self, 0x80) * i, &pos,
                                          AT(f32, self, 0x84));
                }
            }
            ShowTitle(self);
            ShowSubtitle(self);
            Widget* w = self->unk3C;
            if (w != NULL) {
                w->Reset();
                if (!fn_1_4B5BC("race_complete", 0)) {
                    Show(w, AT(void*, w, 0x44), 0x128, 0x130, 0x134);
                } else {
                    Show(w, AT(void*, w, 0x44), 0x138, 0x140, 0x144);
                    AT(u8, w, 0x48) = 1;
                    AT(f32, w, 0x4C) = 40.0f;
                }
            }
            if (self->unk50 != NULL) {
                ShowIcons(self->unk50);
            }
            if (IsMode(0, 2) && fn_1_4B5BC("race_complete", 0)) {
                if (self->unk54 != NULL) {
                    Popup(self, -640.0f);
                    AT(s32, self, 0xB94) = 1;
                }
            } else if (self->unk54 != NULL) {
                if (IsMode(0, 6)) {
                    AT(s32, self, 0xB94) = 0x14;
                }
                Popup(self, -640.0f);
            }
        }
    } else if (AT(u8, self, 0x5A1) != 0 && state == 3) {
        AT(u8, self, 0x5A0) = 0;
        AT(u8, self, 0x5A1) = 0;
        for (s32 i = 0; i < 8; i++) {
            Widget* row = self->rows[i];
            if (row != NULL) {
                AT(Vec3f, row, 0x64) = *row->GetPos();
                Vec3f pos = *row->GetPos();
                pos.x = i < 4 ? -100.0f : 700.0f;
                row->MoveTo(0x64, &pos, 500.0f);
                AT(u8, row, 0x5D) = 1;
            }
        }
        if (self->unk48 != NULL) {
            fn_1_121024(self->unk48);
        }
        if (self->unk54 != NULL) {
            Popup(self, 700.0f);
            AT(s32, self, 0xB94) = 3;
        }
    } else if (state == 4 && self->unk4C == NULL) {
        AT(s32, self, 0x670) = 0;
        AT(s32, self, 0x674) = AT(s32, lbl_1_bss_28B0, 0x17C);
        self->unk4C = fn_1_11FBF0(self->unk0, (char*)self + 0x670, (char*)self + 0x5C);
        self->unk4C->SetPos((Vec3f*)((char*)self + 0x468));
        self->unk4C->MoveTo(AT(s32, self, 0x474), (char*)self + 0x47C, AT(f32, self, 0x478));
        fn_80112E94(self->scene, self->unk4C->GetNode());
        if (self->unk40 != NULL) {
            Park(self, 0x40, true, 0x16C);
            Park(self, 0x44, true, 0x18C);
            Park(self, 0x48, true, 0x1B8);
            Park(self, 0x4C, true, 0x1B8);
            Park(self, 0x5C, true, 0x1B8);
            Park(self, 0x50, true, 0x1D8);
            Park(self, 0x54, false, 0x1F8);
            Park(self, 0x58, false, 0x218);
        }
    } else if (state == 1 && self->unk4C != NULL) {
        if (self->unk4C->Idle()) {
            Vec3f pos = *self->unk4C->GetPos();
            if (pos.y < -100.0f) {
                fn_8011318C(self->scene, self->unk4C->GetNode());
                Widget* w = self->unk4C;
                w->Destroy(-1);
                w->pool->Free(w);
                self->unk4C = 0;
            } else {
                pos.y = -470.0f;
                self->unk4C->MoveTo(1, &pos, 800.0f);
                if (self->unk54 != NULL) {
                    Popup(self, 700.0f);
                    AT(s32, self, 0xB94) = 0xC;
                }
            }
        }
    } else if (state == 5) {
        if (self->unk50 == NULL) {
            self->unk50 = fn_1_11F26C(self->unk0, AT(s32, self, 0x67C) != -1,
                                      AT(s32, self, 0x678) != -1, AT(u8, self, 0x690),
                                      (char*)self + 0x5C);
            AT(u8, self, 0x690) = 0;
            self->scene->Insert(0, self->unk50->GetNode());
        }
    } else if (state == 6) {
        if (self->unk4C == NULL) {
            if (self->unk50 != NULL) {
                ShowIcons(self->unk50);
            }
            if (self->unk34 != NULL) {
                self->unk34->MoveTo(AT(s32, self, 0x4E8), (char*)self + 0x4F0,
                                    AT(f32, self, 0x4EC));
            }
            if (IsMode(1, 8)) {
                AT(s32, self, 0x670) = 2;
            } else {
                AT(s32, self, 0x670) = 1;
            }
            AT(s32, self, 0x674) = AT(s32, lbl_1_bss_28B0, 0x17C);
            self->unk4C = fn_1_11FBF0(self->unk0, (char*)self + 0x670, (char*)self + 0x5C);
            if (IsMode(1, 8)) {
                self->unk4C->SetPos((Vec3f*)((char*)self + 0x468));
                self->unk4C->MoveTo(AT(s32, self, 0x474), (char*)self + 0x47C,
                                    AT(f32, self, 0x478));
            } else {
                self->unk4C->SetPos((Vec3f*)((char*)self + 0x4FC));
                self->unk4C->MoveTo(AT(s32, self, 0x508), (char*)self + 0x510,
                                    AT(f32, self, 0x50C));
            }
            fn_80112E94(self->scene, self->unk4C->GetNode());
            AT(u8, self, 0x5A2) = 1;
            if (self->unk54 != NULL) {
                Popup(self, 700.0f);
                AT(s32, self, 0xB94) = 0xA;
            }
        }
    } else if (AT(u8, self, 0x5A2) != 0) {
        self->unk4C->MoveTo(1, (char*)self + 0x4FC, 1000.0f);
        Vec3f pos = AT(Vec3f, self, 0x4F0);
        pos.x = 700.0f;
        if (self->unk34 != NULL) {
            self->unk34->MoveTo(1, &pos, 1000.0f);
        }
        if (self->unk54 != NULL) {
            Popup(self, 700.0f);
            AT(s32, self, 0xB94) = 0xC;
        }
        AT(u8, self, 0x5A2) = 0;
    }

    if (IsMode(0, 6) && state == 0) {
        if (self->unk54 != NULL && self->unk54->Idle()) {
            u64 result = fn_1_20900(lbl_1_bss_7178, 0)->Get(0xF);
            if ((s32)(result >> 32) > 0) {
                fn_1_1A2EDC(0, 1, 1);
            }
        }
    }

    s32 dt = AT(s32, AT(void*, lbl_1_bss_84C0, 4), 8);
    for (s32 i = 0; i < 8; i++) {
        if (self->rows[i] != NULL) {
            self->rows[i]->Update(dt);
        }
    }
    if (self->unk34 != NULL) {
        self->unk34->Update(dt);
    }
    if (self->unk38 != NULL) {
        self->unk38->Update(dt);
    }
    if (self->unk3C != NULL) {
        self->unk3C->Update(dt);
    }
    if (self->unk40 != NULL) {
        self->unk40->Update(dt);
    }
    if (self->unk44 != NULL) {
        self->unk44->Update(dt);
    }
    if (self->unk48 != NULL) {
        self->unk48->Update(dt);
    }
    if (self->unk4C != NULL) {
        self->unk4C->Update(dt);
    }
    if (self->unk50 != NULL) {
        self->unk50->Update(dt);
    }
    if (self->unk58 != NULL) {
        self->unk58->Update(dt);
    }
    if (self->unk54 != NULL) {
        s32 popupDt = AT(s32, AT(void*, lbl_1_bss_84C0, 4), 8);
        s32 step = AT(s32, self, 0xB94);
        if (step == 1) {
            Step(self, 0x7D0, 2);
        } else if (step == 3) {
            Step(self, 0xFA0, 4);
        } else if (step == 0xA) {
            Step(self, 0x3E8, 0xB);
        } else if (step == 0x14) {
            Step(self, 0x3E8, 0x15);
        }
        self->unk54->Update(popupDt);
    }

    if (!IsMode(1, 8) && fn_1_12FE18(0) == 0 && self->unk58 == NULL) {
        self->unk58 = fn_1_118B84(self->unk0);
        Vec3f zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        self->unk58->SetPos(&zero);
        f32 size[2];
        size[0] = 640.0f;
        size[1] = 480.0f;
        Widget* w = self->unk58;
        AT(f32, w, 0x40) = size[0];
        AT(f32, w, 0x44) = size[1];
        fn_8014E7E4(AT(void*, w, 0x28), size);
        Vec3f old = AT(Vec3f, w, 0x30);
        AT(f32, w, 0x30) = 0.0f;
        AT(f32, w, 0x34) = 0.0f;
        AT(f32, w, 0x38) = 0.0f;
        w->SetPos(&old);
        fn_80112E94(self->scene, self->unk58->GetNode());
    }

    // function-local static "true" in the original
    if (lbl_1_bss_482F9 == 0) {
        lbl_1_bss_482F9 = 1;
        lbl_1_bss_482F8 = 1;
    }
    if (lbl_1_bss_482F8 != 0) {
        fn_80112E94(parent, self->scene);
    }
}
