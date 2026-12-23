// REL unit .text 0xE9D88..0xEA2C4: loads the eight position-number textures and
// hands them to the HUD scene. Names are placeholders: only offsets and call
// targets come from retail.

#include "rel/hud_screen.h"

struct HudScene {
    char pad[0x14];     // 0x00
    HudObj* root;       // 0x14 (not ref counted by the lookup itself)
};

class HudTargetData {
public:
    int pad0;           // 0x00
};

class HudTarget : public HudTargetData {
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
    virtual void setTexture(HudObj* tex); // 0x34
};

struct HudSlot {
    u8 free;            // 0x00
    char name[0x1F];    // 0x01
    HudTarget* target;  // 0x20
};

struct HudNumbers {
    char pad[0x10];     // 0x00
    HudObj* digits[8];  // 0x10
    HudSlot slots[30];  // 0x30
};

struct HudGame {
    char pad0[0x54];    // 0x00
    void* pools;        // 0x54
    char pad58[0x18];   // 0x58
    void* heap;         // 0x70
};

typedef void (*HudLoadFn)(const char* file, int arg);

extern "C" {
extern HudGame* lbl_1_bss_730;
extern void* lbl_1_bss_E78;
extern HudNumbers* lbl_1_bss_3B46C;
extern void* lbl_802336C4;
extern void* lbl_802413B0;
extern const char lbl_1_data_133D0[];
extern const char lbl_1_data_1348C[];
extern const char lbl_1_data_134AC[];
extern const char lbl_1_data_134B8[];

int sprintf(char* out, const char* format, ...);
int fn_8003D81C(const char* a, const char* b);
void fn_1_13A368(char* dst, const char* src, int size);
void* fn_1_136A10(void* pools, int index);
void fn_1_6DD8(void* mgr, const char* path, void* pool, void* heap, void* heap2,
               HudLoadFn done, int arg, int a, bool b);
HudObj* fn_1_6EE4(void* mgr, const char* path);
HudObj* fn_8005BF04(HudObj* file, void* type, const char* name);
u8 fn_8005A5AC(void* obj, void* type);
void fn_80112E94(int arg, HudObj* tex);
void fn_1_E8D88(void* obj, const char* name);
void fn_1_EA058(const char* path, int index);
}

// Retail drops the reader reference without a null test.
static inline void hudUnref(HudObj* o) {
    o->refs -= 1;
    if ((o->refs & 0x7FFFFF) == 0) {
        fn_800590E4(o);
    }
}

struct HudRef {
    HudObj* p;
    HudRef(HudObj* o) : p(o) { hudAddRef(p); }
    ~HudRef() { hudRelease(p); }
    void set(HudObj* o) {
        hudAddRef(o);
        hudRelease(p);
        p = o;
    }
};

static inline HudObj* hudLookup(HudObj* file, const char* name) {
    HudObj* o = fn_8005BF04(file, lbl_802336C4, name);
    if (o != 0 && fn_8005A5AC(o, lbl_802413B0) != 0) {
        return o;
    }
    return 0;
}

extern "C" void fn_1_E9D88(u8* self) {
    char path[0x30];
    if (self[0xC] == 0) {
        self[0xC] = 1;
        for (int i = 0; i < 8; i++) {
            sprintf(path, lbl_1_data_1348C, i + 1);
            void* heap = lbl_1_bss_730->heap;
            fn_1_6DD8(lbl_1_bss_E78, path, fn_1_136A10(lbl_1_bss_730->pools, 1), heap, heap,
                      fn_1_EA058, i, 0, 0);
        }
    }
}

// Applies the loaded texture to the HUD scene and to every waiting slot that
// asked for this file.
extern "C" void fn_1_E9E4C(const char* name, int arg) {
    HudObj* file = fn_1_6EE4(lbl_1_bss_E78, name);
    HudRef scene(hudLookup(file, lbl_1_data_134AC));
    if (scene.p == 0) {
        return;
    }
    HudRef tex(((HudScene*)scene.p)->root);
    hudUnref(file);
    fn_80112E94(arg, tex.p);
    fn_1_E8D88(tex.p, lbl_1_data_134B8);
    for (int i = 0; i < 30; i++) {
        if (lbl_1_bss_3B46C->slots[i].free == 0 &&
            fn_8003D81C(lbl_1_bss_3B46C->slots[i].name, name) == 0) {
            if (lbl_1_bss_3B46C->slots[i].target != 0) {
                lbl_1_bss_3B46C->slots[i].target->setTexture(tex.p);
            }
            lbl_1_bss_3B46C->slots[i].free = 1;
        }
    }
}

// Keeps the loaded scene's root as position digit `index`.
extern "C" void fn_1_EA058(const char* path, int index) {
    const char* strings = lbl_1_data_133D0; // retail addresses all three from here
    HudObj* file = fn_1_6EE4(lbl_1_bss_E78, path);
    HudRef scene(hudLookup(file, strings + 0xDC));
    if (scene.p == 0) {
        scene.set(hudLookup(file, strings + 0xF4));
    }
    if (scene.p == 0) {
        return;
    }
    HudObj* root = ((HudScene*)scene.p)->root;
    HudNumbers* numbers = lbl_1_bss_3B46C;
    hudAddRef(root);
    hudRelease(numbers->digits[index]);
    numbers->digits[index] = root;
    hudUnref(file);
    fn_1_E8D88(((HudScene*)scene.p)->root, strings + 0xE8);
}

// Queues `target` in the first free slot, to be given the texture `name`.
extern "C" void fn_1_EA268(HudNumbers* self, const char* name, HudTarget* target) {
    for (int i = 0; i < 30; i++) {
        if (self->slots[i].free != 0) {
            self->slots[i].free = 0;
            self->slots[i].target = target;
            fn_1_13A368(self->slots[i].name, name, 0x1E);
            return;
        }
    }
}
