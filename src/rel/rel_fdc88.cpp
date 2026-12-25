// REL unit .text 0xFDC88..0xFE08C: HUD element update (FDC88) and the
// element's rebind to the current racer's text/visual (FDD40).
#include "rel/hud_widget.h"

extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_802408A8;

extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_E82DC(void* mgr, s32 team, s32 id);
extern "C" void fn_1_EFE38(void* a, void* b);
extern "C" void fn_1_EFFB8(void* out, void* a, void* b, void* c);
extern "C" u8 fn_8005A5AC(void* p, void* meta);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void* fn_8008ABC0(void* pool);
extern "C" void* fn_8008CC54(void* pool);
extern "C" void fn_800AE3C0(void* out, s32 a, u32 b);
extern "C" void* fn_800F5AD0(void* pool);
extern "C" void fn_80112030(void);
extern "C" void fn_80112E94(void* a, void* b);

// Intrusive refcount at +4 (low 23 bits); the last release frees.
static void hudAddRef(void* p) {
    if (p != 0) {
        *(s32*)((char*)p + 4) += 1;
    }
}

static void hudRelease(void* p) {
    if (p != 0) {
        s32* rc = (s32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) {
            fn_800590E4((RefObj*)p);
        }
    }
}

// Virtual call through the object's vptr at +0 (slot = byte offset).
static void* hudVcall(void* obj, s32 slot) {
    void** vt = *(void***)obj;
    return ((void* (*)(void*))vt[slot / 4])(obj);
}

extern "C" void fn_1_FDC88(void* self) {
    void* kart = fn_1_4EDC8(lbl_1_bss_12C5C, *(s32*)((char*)self + 0x1C));
    char* obj;
    f32 tmp[4];
    void* target;
    void** vt;
    if (kart == 0) {
        return;
    }
    obj = *(char**)((char*)kart + 8);
    if (obj == 0) {
        return;
    }
    fn_800AE3C0(tmp, 1, *(u32*)(*(char**)((char*)self + 0x5C) + 0x1C));
    if (!(tmp[3] <= 0.0f)) {
        return;
    }
    target = fn_1_E82DC(lbl_1_bss_3AEC0, *(s32*)(obj + 0x24), *(unsigned short*)(obj + 8));
    {
        void* m = *(void**)((char*)self + 0x5C);
        vt = *(void***)m;
        ((void (*)(void*, void*))vt[0x74 / 4])(m, target);
    }
}

// Rebinds the element to the racer list in lbl_802408A8: builds a fresh
// per-racer block, then walks the list and asks each entry for its flags.
extern "C" void fn_1_FDD40(void* self, void* arg) {
    char* g = (char*)lbl_1_bss_730;
    char* node = (char*)fn_800F5AD0(*(void**)(g + 0x70));
    void* pool;
    void* newobj;
    void* r2;
    void* sp8 = 0;
    void* sp10;
    void* spC = 0;
    void* lst;
    f32 zero[4];
    s32 i;

    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    zero[3] = 0.0f;

    fn_1_EFE38(self, node);
    hudRelease(*(void**)((char*)self + 0x5C));
    pool = *(void**)(g + 0x70);
    newobj = fn_8008ABC0(pool);
    *(void**)((char*)self + 0x5C) = newobj;
    {
        void** vt = *(void***)newobj;
        ((void (*)(void*, f32*))vt[0x74 / 4])(newobj, zero);
    }
    fn_8005B9F8(*(void**)(node + 0x20), newobj);

    r2 = fn_8008CC54(*(void**)(g + 0x70));
    {
        void** vt = *(void***)r2;
        ((void (*)(void*, void*))vt[0x74 / 4])(r2, 0);
    }
    fn_8005B9F8(*(void**)(node + 0x20), r2);
    fn_80112E94(node, arg);

    sp10 = *(void**)((char*)self + 0x24);
    hudAddRef(sp10);

    if (lbl_802408A8 == 0 || !(*(u32*)((char*)lbl_802408A8 + 0x24) & 4)) {
        fn_80112030();
    }
    fn_1_EFFB8(&sp8, &sp10, &spC, lbl_802408A8);

    lst = sp8;
    if (lst != 0) {
        if (fn_8005A5AC(lst, lbl_802408A8) == 0) {
            lst = 0;
        }
    }

    hudRelease(sp8);
    if (spC != 0) {
        s32* cnt = (s32*)((char*)spC - 4);
        *cnt -= 1;
        if (*cnt == 0) {
            fn_8006BD54(*(void**)((char*)spC - 8), (char*)spC - 8);
        }
    }
    hudRelease(sp10);

    // shortcut: retail walks lst unguarded (it would fault on NULL); here an
    // empty result simply skips the walk.
    for (i = 0; lst != 0 && i < *(s32*)(*(char**)((char*)lst + 0x20) + 8); i++) {
        char** items = *(char***)(*(char**)((char*)lst + 0x20) + 0x10);
        char* elem = items[i];
        char* o2;
        u32 flags;
        o2 = *(char**)(elem + 0xC);
        hudAddRef(o2);
        flags = *(u32*)hudVcall(o2, 0x58);
        if (flags & 4) {
            flags &= ~4u;
            {
                void** vt = *(void***)o2;
                ((void (*)(void*, u32*, void*, s32, s32))vt[0xDC / 4])(
                    o2, &flags, *(void**)(o2 + 0xC), 0, 0);
            }
        }
        hudRelease(o2);
    }

    hudRelease(r2);
    hudRelease(node);
}
