// REL unit .text 0xE9578..0xE9D88: HUD helper destructor, text lookup and
// show/hide of the named screen.
// Names are local placeholders: only offsets and call targets come from retail.

#include "rel/hud_screen.h"

struct HudHelper {
    void* owner;        // 0x00
    HudObj* a;          // 0x04
    HudObj* b;          // 0x08
    u8 c;               // 0x0C
    u8 pad0D[3];
    HudObj* refs[8];    // 0x10
};

struct HudEntry : HudObj {
    const char* name;   // 0x08
    char pad0C[0x10];
    HudList* list;      // 0x1C
};

struct HudScreen {
    char pad[0x1C];     // 0x00
    HudList* list;      // 0x1C
};

struct HudOwner {
    char pad[4];        // 0x00
    HudList* list;      // 0x04, used by fn_1_E96E8
    HudScreen* screen;  // 0x08
};

struct HudText {
    char pad[0x58];     // 0x00
    const char* name;   // 0x58
};

// Virtual methods are placed by vtable offset only.
struct HudFont {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual bool has(const char* name);     // 0x78
    int refs;
};

struct HudNode {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70();
    virtual void set74(int v);              // 0x74
    virtual void set78(int v);              // 0x78
    virtual void set7C(int v);              // 0x7C
    virtual void set80(int v);              // 0x80
};

// The vtable pointer of this argument sits at +4.
struct HudSink {
    int pad;
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void use(HudObj* o);            // 0x34
};

struct HudNodeData {
    int vtable;         // 0x00
    int refs;           // 0x04
    char pad[0x24];
    int word2C;         // 0x2C
    char pad30[0xC];
    int word3C;         // 0x3C
};

struct HudGlobal {
    char pad[0x54];     // 0x00
    void* heap;         // 0x54
    char pad58[0x18];
    void* pool;         // 0x70
};

extern "C" HudGlobal* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_802408D8;

extern "C" u8 fn_8005A5AC(void* obj, void* type);
extern "C" int fn_8003D81C(const char* a, const char* b);
extern "C" void fn_1_11974(void* p);
extern "C" void fn_80006FAC(void* array, void (*dtor)(void*), u32 size, u32 count);
extern "C" void fn_80006E00(void* p);
extern "C" HudText* fn_8009768C(void* obj, int index);
extern "C" HudFont* fn_800CC6E4(void* pool);
extern "C" HudNode* fn_80097A64(void* pool);
extern "C" void fn_80097578(HudNode* node, HudFont* font, int index);
extern "C" void fn_8005B9F8(HudList* list, HudNode* node);
extern "C" void fn_1_EA268(HudHelper* self, const char* name, HudSink* sink);
extern "C" HudObj* fn_801134F8(void* pool);
extern "C" void fn_80057B94(HudObj* o, const char* name);
extern "C" void fn_80112E94(HudScreen* parent, HudObj* child);
extern "C" void* fn_1_136A10(void* heap, int flag);
extern "C" void fn_1_E9E4C();
extern "C" void fn_1_6DD8(void* mgr, const char* name, void* alloc, void* pool0, void* pool1,
                          void (*callback)(), HudObj* obj, int a7, int a8);

// The type global is read after the null test, as in retail.
#define HUD_CAST(dst, obj, type) \
    if ((obj) != 0 && fn_8005A5AC(obj, type) != 0) { \
        dst = obj; \
    } else { \
        dst = 0; \
    }

static inline int hudCount(HudScreen* s) {
    return s->list != 0 ? s->list->count : 0;
}

// Takes over a reference returned by a retail call, drops it on scope exit.
template <class T>
struct HudOwned {
    T* p;
    HudOwned(T* o) : p(o) {}
    ~HudOwned() { hudRelease((HudObj*)p); }
};

// Returned by value: adds its own reference.
struct HudRef {
    HudObj* p;
    HudRef(HudObj* o) : p(o) { hudAddRef(p); }
};

extern "C" HudHelper* fn_1_E9578(HudHelper* self, s16 flag) {
    if (self != 0) {
        hudRelease(self->a);
        self->a = 0;
        hudRelease(self->b);
        self->b = 0;
        self->c = 0;
        for (int i = 0; i < 8; i++) {
            hudRelease(self->refs[i]);
            self->refs[i] = 0;
        }
        fn_80006FAC(self->refs, fn_1_11974, 4, 8);
        // member destructors: both pointers are already null
        if (&self->b != 0) {
            hudRelease(self->b);
        }
        if (&self->a != 0) {
            hudRelease(self->a);
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

// Returns (through `out`) a new reference to the text node called `name`,
// creating it when the font has that name.
extern "C" HudRef fn_1_E96E8(HudOwner* self, const char* name) {
    for (int i = 0; i < self->list->count; i++) {
        HudText* text = fn_8009768C(self->list->items[i], 0);
        if (fn_8003D81C(text->name, name) == 0) {
            return HudRef(self->list->items[i]);
        }
    }

    HudOwned<HudFont> font(fn_800CC6E4(lbl_1_bss_730->pool));
    if (!font.p->has(name)) {
        return HudRef(0);
    }

    HudOwned<HudNode> node(fn_80097A64(lbl_1_bss_730->pool));
    node.p->set74(0);
    node.p->set78(2);
    node.p->set7C(0);
    node.p->set80(0);
    ((HudNodeData*)node.p)->word2C = 0;
    ((HudNodeData*)node.p)->word3C = 1;
    fn_80097578(node.p, font.p, 0);
    fn_8005B9F8(self->list, node.p);
    return HudRef((HudObj*)node.p);
}

static inline void hudLoad(HudHelper* self, const char* name) {
    HudOwned<HudObj> obj(fn_801134F8(lbl_1_bss_730->pool));
    fn_80057B94(obj.p, name);
    fn_80112E94(((HudOwner*)self)->screen, obj.p);
    void* pool = lbl_1_bss_730->pool;
    void* alloc = fn_1_136A10(lbl_1_bss_730->heap, 1);
    fn_1_6DD8(lbl_1_bss_E78, name, alloc, pool, pool, fn_1_E9E4C, obj.p, 0, 0);
}

extern "C" void fn_1_E9924(HudHelper* self, const char* name, HudSink* sink) {
    for (int i = 0; i < hudCount(((HudOwner*)self)->screen); i++) {
        HudEntry* e = (HudEntry*)((HudOwner*)self)->screen->list->items[i];
        if (fn_8003D81C(e->name, name) == 0) {
            HudEntry* s;
            HUD_CAST(s, e, lbl_802408D8);
            if (hudCount((HudScreen*)s) != 0) {
                sink->use(s->list->items[0]);
            } else {
                fn_1_EA268(self, name, sink);
            }
            return;
        }
    }
    fn_1_EA268(self, name, sink);
    hudLoad(self, name);
}

extern "C" void fn_1_E9AF0(HudHelper* self, const char* name) {
    for (int i = 0; i < hudCount(((HudOwner*)self)->screen); i++) {
        HudEntry* e = (HudEntry*)((HudOwner*)self)->screen->list->items[i];
        if (fn_8003D81C(e->name, name) == 0) {
            HudEntry* s;
            HUD_CAST(s, e, lbl_802408D8);
            if (hudCount((HudScreen*)s) == 0) {
                fn_1_EA268(self, name, 0);
            }
            return;
        }
    }
    fn_1_EA268(self, name, 0);
    hudLoad(self, name);
}

extern "C" HudObj* fn_1_E9C98(HudHelper* self, const char* name) {
    for (int i = 0; i < hudCount(((HudOwner*)self)->screen); i++) {
        HudEntry* e = (HudEntry*)((HudOwner*)self)->screen->list->items[i];
        if (fn_8003D81C(e->name, name) == 0) {
            HudEntry* s;
            HUD_CAST(s, e, lbl_802408D8);
            if (hudCount((HudScreen*)s) != 0) {
                return s->list->items[0];
            }
            return 0;
        }
    }
    return 0;
}
