// REL unit .text 0xE8D88..0xE9180: removes every entry whose text contains `name`,
// recursing into sub-groups.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

extern "C" char* strstr(const char* a, const char* b);

struct HudNode {
    char pad[0x58];     // 0x00
    const char* text;   // 0x58
};

struct HudEntry {
    char pad[0xC];      // 0x00
    void* handle;       // 0x0C
};

struct HudListObj {
    char pad[0x20];     // 0x00
    HudList* list;      // 0x20
};

struct HudGroup {
    char pad[0x1C];     // 0x00
    HudList* list;      // 0x1C
};

extern "C" void* lbl_8023EBE8;
extern "C" void* lbl_802396C8;
extern "C" void* lbl_802408D8;

extern "C" u8 fn_8005A5AC(void* obj, void* type);
extern "C" HudNode* fn_8009768C(void* handle, int index);
extern "C" void* fn_1_E91AC(void* obj);
extern "C" int fn_1_E91FC(void* o);
extern "C" void fn_1_E9208(void* o, int i);
extern "C" const char* fn_1_E928C(void* node);
extern "C" void* fn_1_E9294(void* e);
extern "C" void* fn_1_E929C(void* obj);
extern "C" void* fn_1_E92EC(void* o, int i);
extern "C" void* fn_1_E9300(void* obj);
extern "C" void* fn_1_E9350(void* g, int i);
extern "C" void* fn_1_E9364();
extern "C" int fn_1_E9374(void* list);
extern "C" void fn_1_E937C(void* list, int i);
extern "C" void* fn_1_E9180(void* p);
extern "C" void* fn_1_E9188(void* p);
extern "C" int fn_1_E9190(void* g);
extern "C" void* fn_1_E9400(void* p);
extern "C" const char* fn_1_E9408(void* p);
extern "C" void* fn_1_E9410(void* p);
extern "C" void* fn_1_E9418();
extern "C" void* fn_1_E9428(void* list, int i);
extern "C" void* fn_1_E9438();

// The type global is read after the null test, as in retail.
#define HUD_CAST(dst, obj, type) \
    if ((obj) != 0 && fn_8005A5AC(obj, type) != 0) { \
        dst = obj; \
    } else { \
        dst = 0; \
    }

extern "C" void fn_1_E8D88(void* obj, const char* name) {
    void* found;
    HUD_CAST(found, obj, lbl_8023EBE8);
    HudListObj* lo = (HudListObj*)found;
    if (lo != 0) {
        for (int i = 0; i < lo->list->count;) {
            void* item = lo->list->items[i];
            HUD_CAST(item, item, lbl_802396C8);
            HudEntry* e = (HudEntry*)item;
            if (e != 0 && e->handle != 0) {
                HudNode* node = fn_8009768C(e->handle, 0);
                if (node != 0 && node->text != 0 && strstr(node->text, name) != 0) {
                    HudList* list = lo->list;
                    hudRemove(list, i);
                    continue;
                }
            }
            i++;
        }
    }

    HUD_CAST(found, obj, lbl_802408D8);
    HudGroup* group = (HudGroup*)found;
    if (group == 0) {
        return;
    }
    for (int i = 0; i < (group->list != 0 ? group->list->count : 0); i++) {
        void* child = group->list->items[i];

        void* cast;
        HUD_CAST(cast, child, fn_1_E9438());
        HudListObj* sub = (HudListObj*)cast;
        if (sub != 0) {
            for (int j = 0; j < fn_1_E9374(fn_1_E9400(&sub->list));) {
                void* e = fn_1_E9428(sub->list, j);
                HUD_CAST(e, e, fn_1_E9418());
                if (e != 0) {
                    void* handle = fn_1_E9410(&((HudEntry*)e)->handle);
                    if (handle != 0) {
                        HudNode* node = fn_8009768C(handle, 0);
                        if (node != 0 && fn_1_E9408(&node->text) != 0
                            && strstr(fn_1_E9408(&node->text), name) != 0) {
                            fn_1_E937C(fn_1_E9400(&sub->list), j);
                            continue;
                        }
                    }
                }
                j++;
            }
        }

        HUD_CAST(child, child, fn_1_E9364());
        HudGroup* g = (HudGroup*)child;
        if (g != 0) {
            for (int k = 0; k < (fn_1_E9188(&g->list) != 0 ? fn_1_E9374(fn_1_E9180(&g->list)) : 0); k++) {
                void* c = fn_1_E9350(g, k);
                void* texts = fn_1_E9300(c);
                if (texts != 0) {
                    for (int m = 0; m < fn_1_E91FC(texts);) {
                        void* e = fn_1_E929C(fn_1_E92EC(texts, m));
                        if (e != 0) {
                            void* handle = fn_1_E9294(e);
                            if (handle != 0) {
                                HudNode* node = fn_8009768C(handle, 0);
                                if (node != 0 && fn_1_E928C(node) != 0
                                    && strstr(fn_1_E928C(node), name) != 0) {
                                    fn_1_E9208(texts, m);
                                    continue;
                                }
                            }
                        }
                        m++;
                    }
                }
                void* nested = fn_1_E91AC(c);
                if (nested != 0) {
                    for (int n = 0; n < fn_1_E9190(nested); n++) {
                        fn_1_E8D88(fn_1_E9350(nested, n), name);
                    }
                }
            }
        }
    }
}
