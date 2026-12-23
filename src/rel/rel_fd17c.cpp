// REL unit .text 0xFD17C..0xFDB74: HUD icon column layout (FD17C), racer
// marker update (FD54C) and three small HUD element helpers.
#include "rel/hud_icons.h"

extern "C" void* lbl_1_bss_12C5C;
extern "C" u8 lbl_1_data_150A0[]; // HUD element vtable

extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_E81C0(void* mgr, s32 idx);
extern "C" void fn_1_ED0E8(void* obj, void* vec);
extern "C" void fn_1_EF910(void* obj, f32* pair);
extern "C" void fn_1_EF64C(void* obj, void* texture);
extern "C" void fn_1_EF790(void* obj, void* text);
extern "C" void fn_1_EFA58(HudWidget* icon, s32 arg);
extern "C" void fn_1_FE9F8(void* obj, void* pos, f32 a, f32 b);
extern "C" void fn_1_EEA84(void* obj, s32 arg);
extern "C" void fn_80006E00(void* p);

// Column layout: the horizontal flag (0x34) picks which axis the icons run
// along. Trailing icons (index numEntries-1 onwards) get `extraPos`.
extern "C" void fn_1_FD17C(HudIcons* self) {
    s32 i;
    if (self->horizontal) {
        for (i = 0; i < self->numEntries; i++) {
            self->iconPos[i].x = self->pos.x + self->iconInterval * (f32)i;
            self->iconPos[i].y = self->pos.y + 0.0f;
            self->iconPos[i].z = self->pos.z - 0.0001f;
            self->text[i]->setVisible(0);
        }
        {
            f32 t = (f32)(i - 1);
            self->extraPos.x = self->pos.x + (self->iconInterval * t + self->iconSize[1]);
            self->extraPos.y = self->pos.y + 0.0f;
            self->extraPos.z = self->pos.z - 0.0001f;
        }
        fn_1_EF910(self->icon, self->iconSize);
        {
            f32 tmp[3];
            tmp[0] = self->extraPos.x + 0.0f;
            tmp[1] = self->extraPos.y + 0.0f;
            tmp[2] = self->extraPos.z + 0.0001f;
            fn_1_ED0E8(self->icon, tmp);
        }
    } else {
        for (i = 0; i < self->numEntries; i++) {
            self->iconPos[i].x = self->pos.x + 0.0f;
            self->iconPos[i].y = self->pos.y + self->iconInterval * (f32)i;
            self->iconPos[i].z = self->pos.z - 0.0001f;
            {
                f32 tmp[3];
                tmp[0] = self->iconPos[i].x + self->numberOffset.x;
                tmp[1] = self->iconPos[i].y + self->numberOffset.y;
                tmp[2] = self->iconPos[i].z + self->numberOffset.z;
                fn_1_ED0E8(self->text[i], tmp);
            }
            self->text[i]->setVisible(1);
        }
        self->extraPos.x = self->pos.x + 0.0f;
        self->extraPos.y = self->pos.y + self->iconInterval * (f32)i;
        self->extraPos.z = self->pos.z - 0.0001f;
        {
            f32 pair[2];
            pair[0] = 3.0f * self->iconSize[0];
            pair[1] = self->iconSize[1];
            fn_1_EF910(self->icon, pair);
        }
        {
            f32 tmp[3];
            tmp[0] = self->extraPos.x - self->iconSize[0];
            tmp[1] = self->extraPos.y + 0.0f;
            tmp[2] = self->extraPos.z + 0.0001f;
            fn_1_ED0E8(self->icon, tmp);
        }
    }
    for (i = 0; i < 8; i++) {
        fn_1_EF910(self->movingIcon[i], self->iconSize);
        fn_1_ED0E8(self->movingIcon[i], &self->extraPos);
    }
    fn_1_EF64C(self->icon, *(void**)((char*)lbl_1_bss_3AEC0 + 0x494));
}

// Racer markers: entries whose slot (mgr+0x4A8) is live are matched to the
// icons; the horizontal path returns early after placing them.
extern "C" void fn_1_FD54C(HudIcons* self) {
    char* mgr = (char*)lbl_1_bss_3AEC0;
    s32* ids = (s32*)(mgr + 0x4A8);
    void** ents = (void**)(mgr + 0x4C8);
    s32 order[8];
    s32 n = 0;
    s32 i, k, j;

    if (self->horizontal) {
        for (i = 0; i < 8; i++) {
            if (ids[i] != -1 && (*(u32*)((char*)ents[i] + 0x10) & 2)) {
                order[n++] = i;
            }
        }
        for (i = 0; i < 8; i++) {
            if (ids[i] != -1 && !(*(u32*)((char*)ents[i] + 0x10) & 2)) {
                order[n++] = i;
            }
        }
        for (k = 0; k < n; k++) {
            char* e = (char*)ents[order[k]];
            char* obj = *(char**)(e + 8);
            f32 t = 0.02f + *(f32*)(obj + 0x94);
            f32 tmp[3];
            if (t > 1.0f) {
                t -= 1.0f;
            }
            tmp[0] = self->pos.x + self->length * t;
            tmp[1] = self->pos.y + 0.0f;
            tmp[2] = self->pos.z + 0.0f;
            fn_1_ED0E8(self->movingIcon[k], tmp);
            fn_1_EF790(self->movingIcon[k], fn_1_E81C0(mgr, (s32)((u8*)e)[0xC] - 1));
            self->movingIcon[k]->setVisible(1);
        }
        for (; k < 8; k++) {
            self->movingIcon[k]->setVisible(0);
        }
        return;
    }

    for (i = 0; i < 8; i++) {
        if (!(*(f32*)((char*)self->movingIcon[i] + 0xAC) >= 1.0f)) {
            return;
        }
    }

    if (self->unk6C) {
        self->unk6C = 0;
        for (i = 0; i < 8; i++) {
            Vec3* p = (i < self->numEntries) ? &self->iconPos[i] : &self->extraPos;
            fn_1_ED0E8(self->movingIcon[i], p);
            if (self->state[i] != 0) {
                fn_1_EF790(self->movingIcon[i], self->state[i]);
            }
            if (self->state[i] != 0 && i < self->numEntries) {
                self->movingIcon[i]->setVisible(1);
                fn_1_EFA58(self->movingIcon[i], 0);
            } else {
                self->movingIcon[i]->setVisible(0);
                fn_1_EFA58(self->movingIcon[i], 1);
            }
        }
    }

    for (k = 0; k < 8; k++) {
        s32 id = ids[k];
        Vec3* p;
        if (id == -1) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (self->entry[j] == id) {
                break;
            }
        }
        if (j >= 8) {
            self->unk6C = 1;
            continue;
        }
        if (k == j) {
            continue;
        }
        self->unk6C = 1;
        if (k >= self->numEntries) {
            fn_1_EFA58(self->movingIcon[j], 1);
            if (j >= self->numEntries) {
                continue;
            }
        }
        p = (k < self->numEntries) ? &self->iconPos[k] : &self->extraPos;
        fn_1_FE9F8(self->movingIcon[j], p, self->iconMoveTime, self->iconArcHeight);
        self->movingIcon[j]->setVisible(1);
    }

    for (k = 0; k < 8; k++) {
        self->entry[k] = ids[k];
        if (ids[k] == -1) {
            self->state[k] = 0;
            self->text[k]->setVisible(0);
        } else {
            self->state[k] = fn_1_E81C0(mgr, (s32)((u8*)ents[k])[0xC] - 1);
            self->text[k]->setVisible(k < self->numEntries);
        }
    }
}

// Element at +0x8C holds the selected index (-1 = none); the element's
// kart record at +0xC0/+0xC4 supplies visibility and the new index.
extern "C" void fn_1_FDA28(void* self) {
    *(s32*)((char*)self + 0x8C) = -1;
}

extern "C" void fn_1_FDA34(void* self) {
    s32* sel = (s32*)((char*)self + 0x8C);
    void* kart = fn_1_4EDC8(lbl_1_bss_12C5C, *(s32*)((char*)self + 0x1C));
    if (kart == 0) {
        return;
    }
    {
        char* obj = *(char**)((char*)kart + 8);
        if (((u8*)obj)[0xC0] == 0) {
            if (*sel != -1) {
                ((HudWidget*)self)->setVisible(0);
            }
        } else if (*sel != *(s32*)(obj + 0xC4)) {
            *sel = *(s32*)(obj + 0xC4);
            ((HudWidget*)self)->setVisible(1);
            fn_1_EF790(self, fn_1_E81C0(lbl_1_bss_3AEC0, *sel - 1));
        }
    }
}

// Constructor-style helper: installs the element vtable, runs its
// virtual +0x1C, then the base teardown; frees the block when arg > 0.
extern "C" void* fn_1_FDB00(HudWidget* self, s32 arg) {
    if (self != 0) {
        void** vt;
        *(void**)((char*)self + 4) = (void*)lbl_1_data_150A0;
        vt = *(void***)((char*)self + 4);
        ((void (*)(void*))vt[0x1C / 4])(self);
        fn_1_EEA84(self, 0);
        if ((short)arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
