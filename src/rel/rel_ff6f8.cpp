// REL .text 0xFF6F8..0x10023C (HUD): wumpa fruit counter. One flying fruit
// animates from the pickup point to the counter before the number goes up.
#include "dolphin/types.h"
#include "ig/ig_object.h"
#include "string.h"

struct Vec2 { f32 x, y; };
struct Vec3 { f32 x, y, z; };

static inline void Copy(Vec3& d, const Vec3& s) {
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
}

static inline bool Equal(const Vec2& a, const Vec2& b) {
    return a.x == b.x && a.y == b.y;
}

extern "C" {
void fn_80112E94(void* parent, void* child); /* add child */
void fn_8011318C(void* parent, void* child); /* remove child */
}

struct Fly { /* 0x38 */
    u8 visible;
    void* parent;    /* 0x04 */
    igObject* node;  /* 0x08 */
    Vec3 pos;        /* 0x0C */
    Vec3 from;       /* 0x18 */
    Vec3 to;         /* 0x24 */
    f32 speed;       /* 0x30 */
    f32 t;           /* 0x34 */

    void Attach() {
        if (visible)
            fn_80112E94(parent, node);
        else
            fn_8011318C(parent, node);
    }
    void SetVisible(u8 v) {
        if (visible != v) {
            visible = v;
            if (parent)
                Attach();
        }
    }
};

struct HudWumpa {
    u8 _00[4];
    void* vtable;    /* 0x04 */
    u8 _08[0x14];
    s32 player;      /* 0x1C */
    u8 _20[0x88];
    char format[0xC];/* 0xA8 */
    s32 shown;       /* 0xB4 */
    s32 incoming;    /* 0xB8 */
    s32 outgoing;    /* 0xBC */
    f32 time;        /* 0xC0 */
    f32 delayTime;   /* 0xC4 */
    f32 delay;       /* 0xC8 */
    f32 zOffset;     /* 0xCC */
    s32 scaleTime;   /* 0xD0 */
    s32 scaleTimer;  /* 0xD4 */
    Vec2 bigScale;   /* 0xD8 */
    Vec2 scale;      /* 0xE0 */
    s32 state[1];    /* 0xE8 */
    void* icon;      /* 0xEC */
    void* graph;     /* 0xF0 */
    igObject* root;  /* 0xF4 */
    Fly fly[1];      /* 0xF8 */
    u8 hidden;       /* 0x130 */
};

struct Race {
    u8 _00[0x10];
    u32 flags;       /* 0x10 */
    u8 _14[0xC5C];
    s32 wumpaShown;  /* 0xC70 */
};

extern "C" {
extern char* lbl_1_bss_730;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_3B46C;
extern void* lbl_1_bss_12C5C;
extern char* lbl_1_bss_84C0;
extern void* lbl_1_bss_43CDC;
extern Vec2 lbl_80239ACC;
extern char lbl_1_data_15478[];
extern char lbl_1_data_155D4[];
extern const f32 lbl_1_rodata_15DA0[]; /* 1.0f */
extern const f32 lbl_1_rodata_15DA4[]; /* 0.0f */
extern const f32 lbl_1_rodata_15DA8; /* 0.001f */

void fn_800590E4(igObject* object);
void fn_80006E00(void* p);
void fn_80007024(void* array, void* ctor, void* dtor, int size, int count);
igObject* fn_80134B3C(void* pool);
igObject* fn_801134F8(void* pool);
s32 fn_8003D81C(const char* a, const char* b);
void fn_800A6EE0(void* matrixRow, Vec3* pos);
void fn_800AD840(Vec3* out, const Vec3* a, const Vec3* b, f32 t);
void fn_1_ED4FC(void* self, void* mgr);
void fn_1_ED9DC(void* self, const char* name, const char* value);
void* fn_1_E56D0(void* mgr, const char* name);
void fn_1_ED0E8(void* widget, Vec3* pos);
void fn_1_ED1D4(void* widget, Vec2* scale);
void fn_1_EDD8C(void* self, const char* text);
void fn_1_E9AF0(void* mgr, const char* path);
void* fn_1_E9C98(void* mgr, const char* path);
void* fn_1_E8238(void* mgr, const char* name, s32 player);
void fn_1_EA394(const char* value, s32* out);
void fn_1_EA3EC(const char* value, f32* out);
void fn_1_EA444(const char* value, Vec2* out);
void* fn_1_4EDC8(void* list, s32 player);
void* fn_1_4EDD8(void* list, s32 player);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void fn_1_1031B8(void* mgr, const char* name, void* pos, int a, int b, f32 f1, f32 f2);
void fn_1_10023C(HudWumpa* self, Vec3* out);
void fn_1_1002C8(HudWumpa* self, Vec3* out);
}

#define STR(off) (strings + (off))
#define VSLOT(obj, off) (*(char**)((char*)(obj) + 4) + (off))
#define POOL (*(void**)(lbl_1_bss_730 + 0x70))
/* frame time in ms */
#define FRAME_MS (*(u32*)(*(char**)(lbl_1_bss_84C0 + 4) + 8))

extern "C" Fly* fn_1_FF960(Fly* self, short flag);

extern "C" void fn_1_FF6F8(Fly* self) {
    self->node = 0;
    void* pool = POOL;
    if (self->node)
        self->node->release();
    self->node = fn_80134B3C(pool);
    self->t = lbl_1_rodata_15DA0[0];
    self->parent = 0;
    self->visible = 1;
}

extern "C" HudWumpa* fn_1_FF798(HudWumpa* self, void* mgr) {
    char* strings = lbl_1_data_15478;
    fn_1_ED4FC(self, mgr);
    self->vtable = lbl_1_data_155D4;
    self->shown = 0;
    self->time = lbl_1_rodata_15DA0[0];
    self->delay = lbl_1_rodata_15DA4[0];
    self->zOffset = lbl_1_rodata_15DA0[0];
    self->scaleTime = 150;
    self->scaleTimer = 0;
    self->icon = 0;
    self->root = 0;
    fn_80007024(self->fly, (void*)fn_1_FF6F8, (void*)fn_1_FF960, sizeof(Fly), 1);
    self->hidden = 0;

    void* hud = lbl_1_bss_3AEC0;
    strncpy(self->format, STR(0xC0), 10);
    self->graph = fn_1_E56D0(hud, STR(0xC4));
    (*(void (**)(void*, void*))VSLOT(self->graph, 0x10))(self->graph, hud);
    Vec3 origin;
    origin.x = lbl_1_rodata_15DA4[0];
    origin.y = lbl_1_rodata_15DA4[0];
    origin.z = lbl_1_rodata_15DA4[0];
    fn_1_ED0E8(self->graph, &origin);

    void* pool = POOL;
    if (self->root)
        self->root->release();
    self->root = fn_801134F8(pool);
    (*(void (**)(void*, void*))VSLOT(self->graph, 0x34))(self->graph, self->root);
    self->fly[0].parent = self->root;
    self->fly[0].Attach();
    fn_1_E9AF0(lbl_1_bss_3B46C, STR(0xCC));
    self->bigScale.x = lbl_1_rodata_15DA4[0];
    self->bigScale.y = lbl_1_rodata_15DA4[0];
    return self;
}

extern "C" Fly* fn_1_FF960(Fly* self, short flag) {
    if (self != 0) {
        if (self->node)
            self->node->release();
        self->node = 0;
        if (&self->node != 0) { /* member destructor */
            if (self->node)
                self->node->release();
        }
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_FFA0C(HudWumpa* self, const char* name, const char* value) {
    char* strings = lbl_1_data_15478;
    fn_1_ED9DC(self, name, value);
    if (!fn_8003D81C(name, STR(0xE0))) {
        if (*value)
            strncpy(self->format, value + 1, 10);
    } else if (!strcmp(name, STR(0xE8))) {
        fn_1_EA3EC(value, &self->time);
    } else if (!strcmp(name, STR(0xF0))) {
        fn_1_EA3EC(value, &self->zOffset);
    } else if (!strcmp(name, STR(0xF8))) {
        fn_1_EA444(value, &self->bigScale);
    } else if (!strcmp(name, STR(0x104))) {
        fn_1_EA394(value, &self->scaleTime);
    }
}

extern "C" void fn_1_FFB10(HudWumpa* self) {
    char* strings = lbl_1_data_15478;
    self->incoming = 0;
    self->outgoing = 0;
    self->delayTime = self->time;
    self->icon = fn_1_E8238(lbl_1_bss_3AEC0, STR(0x118), self->player);
    self->scale.x = *(f32*)((char*)self->icon + 0x3C);
    self->scale.y = *(f32*)((char*)self->icon + 0x40);
    if (Equal(self->bigScale, lbl_80239ACC)) {
        f32 k = *(f32*)STR(0x114);
        f32 x = self->scale.x * k;
        f32 y = self->scale.y * k;
        self->bigScale.x = x;
        self->bigScale.y = y;
    }
    void* model = fn_1_E9C98(lbl_1_bss_3B46C, STR(0xCC));
    if (model)
        fn_80112E94(self->fly[0].node, model);
}

extern "C" void fn_1_FFC00(HudWumpa* self) {
    self->incoming = 0;
    self->outgoing = 0;
    self->fly[0].t = lbl_1_rodata_15DA0[0];
    self->fly[0].SetVisible(0);
    self->state[0] = 0;
    self->delay = lbl_1_rodata_15DA4[0];
    self->shown = *(s32*)((char*)fn_1_4EDD8(lbl_1_bss_12C5C, self->player) + 0x14);
    self->scaleTimer = 0;
    if (self->icon)
        fn_1_ED1D4(self->icon, &self->scale);
}

extern "C" void fn_1_FFCCC(HudWumpa* self) {
    char* strings = lbl_1_data_15478;
    Vec3 cur;
    Fly* fly = &self->fly[0];
    if (fly->t < lbl_1_rodata_15DA0[0]) {
        fly->t += fly->speed * (lbl_1_rodata_15DA8 * (f32)FRAME_MS);
        if (fly->t > lbl_1_rodata_15DA0[0])
            fly->t = lbl_1_rodata_15DA0[0];
        fn_800AD840(&cur, &fly->from, &fly->to, fly->t);
        Copy(fly->pos, cur);
        fn_800A6EE0((char*)fly->node + 0x20, &fly->pos);
    }

    if (self->hidden) {
        Race* race = (Race*)fn_1_4EDC8(lbl_1_bss_12C5C, self->player);
        if (!race || !(race->flags & 2))
            return;
        self->hidden = 0;
        (*(void (**)(void*))VSLOT(self, 0x1C))(self);
        (*(void (**)(void*, int))VSLOT(self, 0x2C))(self, 1);
    }

    if (self->scaleTimer > 0) {
        self->scaleTimer -= FRAME_MS;
        if (self->scaleTimer <= 0 && self->icon)
            fn_1_ED1D4(self->icon, &self->scale);
    }

    if (self->state[0] != 0 && self->fly[0].t >= lbl_1_rodata_15DA0[0]) {
        if (self->state[0] == 1) {
            self->incoming--;
            self->shown++;
            if (*(u32*)(*(char**)(lbl_1_bss_84C0 + 0x10) + 0xC))
                fn_1_1031B8(lbl_1_bss_43CDC, self->shown == 10 ? STR(0x120) : STR(0x134), 0, 0, 0,
                            lbl_1_rodata_15DA4[0], lbl_1_rodata_15DA0[0]);
            if (self->scaleTimer > 0) {
                self->scaleTimer += self->scaleTime;
            } else {
                self->scaleTimer = self->scaleTime;
                if (self->icon)
                    fn_1_ED1D4(self->icon, &self->bigScale);
            }
        } else {
            self->outgoing--;
        }
        self->fly[0].SetVisible(0);
        self->state[0] = 0;
    }

    f32 delay = self->delay - lbl_1_rodata_15DA8 * (f32)FRAME_MS;
    self->delay = delay > lbl_1_rodata_15DA4[0] ? delay : lbl_1_rodata_15DA4[0];
    if (lbl_1_rodata_15DA4[0] == self->delay) {
        s32 count = *(s32*)((char*)fn_1_4EDD8(lbl_1_bss_12C5C, self->player) + 0x14);
        if (count != self->shown + self->incoming) {
            s32 i;
            for (i = 0; i < 1; i++)
                if (self->state[i] == 0)
                    break;
            if (i < 1) {
                Vec3 to;
                fn_1_1002C8(self, &to);
                if (count > self->shown + self->incoming) {
                    Vec3 from;
                    fn_1_10023C(self, &from);
                    Copy(self->fly[i].pos, from);
                    fn_800A6EE0((char*)self->fly[i].node + 0x20, &self->fly[i].pos);
                    Copy(self->fly[i].from, self->fly[i].pos);
                    Copy(self->fly[i].to, to);
                    self->fly[i].speed = lbl_1_rodata_15DA0[0] / self->time;
                    self->fly[i].t = lbl_1_rodata_15DA4[0];
                    self->state[i] = 1;
                    self->incoming++;
                    self->fly[i].SetVisible(1);
                } else {
                    self->shown--;
                    fn_1_1031B8(lbl_1_bss_43CDC, STR(0x148), 0, 0, 0, lbl_1_rodata_15DA4[0],
                                lbl_1_rodata_15DA0[0]);
                }
                self->delay = self->delayTime;
            }
        }
    }

    char text[12];
    fn_1_13A2DC(text, 10, self->format, self->shown);
    fn_1_EDD8C(self, text);
    Race* race = (Race*)fn_1_4EDC8(lbl_1_bss_12C5C, self->player);
    if (race) {
        race->wumpaShown = self->shown;
        if (!(race->flags & 2)) {
            self->hidden = 1;
            (*(void (**)(void*))VSLOT(self, 0x1C))(self);
            (*(void (**)(void*, int))VSLOT(self, 0x2C))(self, 0);
        }
    }
}
