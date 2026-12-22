// REL unit .text 0xE9448..0xE956C: constructor of the HUD helper object.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

extern "C" void* memset(void* p, int c, unsigned long n);

struct HudSlot {
    u8 flag;            // 0x00
    u8 pad[0x23];
};

struct HudHelper {
    void* owner;        // 0x00
    HudObj* a;          // 0x04
    HudObj* b;          // 0x08
    u8 c;               // 0x0C
    u8 pad0D[3];
    HudObj* refs[8];    // 0x10
    HudSlot slots[30];  // 0x30
};

struct HudGlobal {
    char pad[0x70];     // 0x00
    void* pool;         // 0x70
};

extern "C" HudGlobal* lbl_1_bss_730;
extern "C" void fn_1_E956C(void* p);
extern "C" void fn_1_11974(void* p);
extern "C" void fn_80007024(void* array, void (*ctor)(void*), void (*dtor)(void*), int size, int count);
extern "C" HudObj* fn_80088C3C(void* pool);
extern "C" HudObj* fn_801134F8(void* pool);

extern "C" HudHelper* fn_1_E9448(HudHelper* self, void* owner) {
    self->owner = owner;
    self->a = 0;
    self->b = 0;
    fn_80007024(self->refs, fn_1_E956C, fn_1_11974, 4, 8);

    void* pool = lbl_1_bss_730->pool;
    hudRelease(self->a);
    self->a = fn_80088C3C(pool);

    pool = lbl_1_bss_730->pool;
    hudRelease(self->b);
    self->b = fn_801134F8(pool);

    self->c = 0;
    memset(self->refs, 0, sizeof(self->refs));
    for (int i = 0; i < 30; i++) {
        self->slots[i].flag = 1;
    }
    return self;
}
