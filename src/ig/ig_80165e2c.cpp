// Engine unit .text 0x80165E2C..0x80166BCC: window/context creation from a
// settings object and the child list of the object that owns them.
#include "ig/ig_meta_object.h"

// Virtual slot at byte offset OFF of the object's vtable, as a function type.
#define VFN(obj, off, type) (*(type*)(*(char**)(obj) + (off)))

// Counted reference held in a local: released when it goes out of scope.
struct Ref {
    igObject* _p;
    Ref(void* p) : _p((igObject*)p) {}
    ~Ref() {
        if (_p)
            _p->release();
    }
};

struct Named {
    void* _00;   // vptr
    igU32 _04;   // refcount
    char* _08;   // igString
};

struct List {
    igU8 _00[8];
    igS32 count;     // 0x08
    igU32 _0C;
    void** items;    // 0x10
};

struct Owner {
    igU8 _00[8];
    Owner* _08;      // 0x08: holds the list at its own +0x08 / an object at +0x28
    igU8 _0C[0x0C];
    void* _18;       // 0x18
    void* _1C;       // 0x1C
    igU8 _20[8];
    void* _28;       // 0x28
    igU8 _2C[0x3C];
    List* _68;       // 0x68
};

struct Child {
    void* _00;   // vptr
    igU32 _04;
    igU32 _08;
    void* _0C;   // owner
};

// The 0xF0-byte settings singleton. It has two igString members, at +0 and
// +0xEC, and its own reference count at +0xE8.
struct Settings {
    char* _00;
    igU8 _04[0x90];
    igU8 _94[0x21];
    igU8 _B5;
    igU8 _B6;
    igS32 width;     // 0xB8
    igS32 height;    // 0xBC
    igS32 _C0;
    igS32 v[4];      // 0xC4
    igU8 _D4;        // verbose
    igU8 _D5[0x13];
    igS32 refs;      // 0xE8
    char* _EC;
};

struct Visual {
    igS32 count;
    igS32 width;
    igS32 height;
    igS32 v[4];
    float depth;
};

struct Params {
    igU8 a;
    igU8 b;
    igS32 x;
    igS32 y;
    float z;
    igS32 w;
    igS32 multi;
};

struct RectObj {
    igU32 _00;
    igU32 _refCount;
    float x, y, w, h;
};

extern "C" {
extern void* lbl_802333A8;
extern char lbl_80224510[];
extern const char* lbl_801FC674;
extern igObject* lbl_802429E0;
extern igU8 lbl_802428F0;
extern const float lbl_801E8688;
extern const float lbl_801E868C;
extern const float lbl_801E8690;
extern const float lbl_801E8694;
extern float lbl_80239ACC[];
extern igMetaObject* lbl_80242960;
extern char __files[];

void* fn_8004E1C0();
Named* fn_8003A77C(void*);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
char* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* block, void* header);
void fn_8003A554(void* obj, const char* name);
void fn_8005E598(void* self, const char* a, const char* b, int c);
void* fn_8006AF4C(void* pool);
void fn_800795F4(const char* fmt, ...);
void fn_8006A5D0(void* handle, const char* name);
void fn_8006A950(void* handle, igS32 value, const char* name);
void* fn_80006E4C(igU32 size);
void* fn_8016A864(void* mem);
void fn_80006E00(void* p);
void* fn_800A1190(void* g);
void* fn_800E0B34(igS32 arg);
int fn_80064468(const char* fmt, ...);
void exit(int);
int fflush(void*);
void* fn_8005A8B4(void* self);
RectObj* fn_801673B8(void* pool);
void fn_80169D30(void* self, void* obj);
void fn_80028DC8(void* self, void* key, igU32 flag);
void fn_8002943C(void* out, void* obj, void* a);
void fn_8016830C();
igS32 fn_80056A68(void* self);
igS32 fn_800569BC(void* self, igS32 index);
void fn_80055FB0(igObject** out, igS32 val, void* pool);
void fn_8005B9F8(void* list, void* value);
void fn_8005BC74(void* out, void* list, void* child, igS32 start);
void fn_8014FFB0(void* a, void* b);
}

static inline void strRelease(char* s) {
    if (s) {
        igStringHeader* h = (igStringHeader*)(s - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" void fn_80165E2C() {
    char* str = lbl_80224510;
    Ref app(fn_8003A77C(fn_8004E1C0()));
    Named* named = (Named*)app._p;
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    char* title = fn_800468DC(lbl_802333A8, str);
    strRelease(named->_08);
    named->_08 = title;
    fn_8003A554(app._p, str + 8);
    fn_8005E598(*(void**)((char*)lbl_802329D0 + 0x4C), str + 0x10, ((Named*)app._p)->_08, 1);
}

static inline void addAttribute(void* handle, igS32 value, const char* str) {
    if (value < 0)
        fn_8006A5D0(handle, str + 0x2C);
    else
        fn_8006A950(handle, value, str + 0x34);
}

static inline const char* nameOf(void* handle) {
    const char* s = ((Named*)handle)->_08;
    return s ? s : lbl_801FC674;
}

// Builds the visual description (returned through `out`) from the settings.
extern "C" void fn_80165F3C(Visual* out, Settings* s) {
    char* str = lbl_80224510;
    Ref handle(fn_8006AF4C(0));
    Visual d;
    d.count = 1;
    d.width = s->width;
    d.height = s->height;
    if (s->_D4)
        fn_800795F4(str + 0x18);
    addAttribute(handle._p, s->v[0], str);
    if (s->_D4)
        fn_800795F4(str + 0x38, nameOf(handle._p));
    addAttribute(handle._p, s->v[1], str);
    if (s->_D4)
        fn_800795F4(str + 0x44, nameOf(handle._p));
    addAttribute(handle._p, s->v[2], str);
    if (s->_D4)
        fn_800795F4(str + 0x50, nameOf(handle._p));
    addAttribute(handle._p, s->v[3], str);
    if (s->_D4)
        fn_800795F4(str + 0x5C, nameOf(handle._p));
    d.v[0] = s->v[0];
    d.v[1] = s->v[1];
    d.v[2] = s->v[2];
    d.v[3] = s->v[3];
    d.depth = lbl_801E8688;
    *out = d;
}

typedef void (*CreateFn)(igResult*, void*, Params*);
typedef int (*OpenFn)(void*, Visual);
typedef void (*AttachFn)(void*, void*);
typedef igU8 (*SetupFn)(void*, const char*, igS32, igS32);
typedef int (*QueryFn)(void*, int);

// Creates the window and graphics context; returns the context through `out`.
extern "C" void fn_8016618C(igObject** out) {
    char* str = lbl_80224510;
    if (!lbl_802429E0) {
        void* p = fn_80006E4C(0xF0);
        if (p)
            p = fn_8016A864(p);
        lbl_802429E0 = (igObject*)p;
    }
    ((Settings*)lbl_802429E0)->refs++;
    Settings* cfg = (Settings*)lbl_802429E0;
    Ref context(fn_800A1190(0));
    if (!context._p) {
        if (!lbl_802428F0) {
            switch (fn_80064468(str + 0x68)) {
            case 1:
                break;
            case 2:
                lbl_802428F0 = 1;
                break;
            }
        }
        exit(1);
    }
    Ref window(fn_800E0B34(0));
    Params params;
    params.a = 1;
    params.b = 1;
    params.x = 2;
    params.y = 1;
    params.z = lbl_801E8690;
    params.w = cfg->_C0;
    params.multi = 0;
    if (cfg->_B6) {
        params.multi = 1;
        params.z = lbl_801E8694;
    }
    if (cfg->_B5)
        params.y = 0;
    igResult result;
    VFN(window._p, 0x3E4, CreateFn)(&result, window._p, &params);
    Visual d;
    fn_80165F3C(&d, cfg);
    int id = VFN(window._p, 0xAC, OpenFn)(window._p, d);
    VFN(context._p, 0x90, AttachFn)(context._p, window._p);
    if (!VFN(context._p, 0x54, SetupFn)(context._p, str + 0x8C, cfg->width, cfg->height)) {
        *out = 0;
        if (*out)
            (*out)->addRef();
        return;
    }
    if (cfg->_D4) {
        int a = VFN(window._p, 0xD8, QueryFn)(window._p, id);
        int b = VFN(window._p, 0xD4, QueryFn)(window._p, id);
        int c = VFN(window._p, 0xD0, QueryFn)(window._p, id);
        int e = VFN(window._p, 0xCC, QueryFn)(window._p, id);
        fn_800795F4(str + 0x90, e, c, b, a);
    }
    fflush(__files + 0x50);
    VFN(window._p, 0x2B4, AttachFn)(window._p, cfg->_94);
    VFN(window._p, 0x394, QueryFn)(window._p, 1);
    if (lbl_802429E0 && --((Settings*)lbl_802429E0)->refs <= 0) {
        Settings* p = (Settings*)lbl_802429E0;
        if (p) {
            strRelease(p->_EC);
            strRelease(p->_00);
            fn_80006E00(p);
        }
        lbl_802429E0 = 0;
    }
    *out = context._p;
    if (*out)
        (*out)->addRef();
}

extern "C" int fn_80166604(Owner* self, int x, int y) {
    RectObj* r = fn_801673B8(fn_8005A8B4(self));
    r->x = lbl_80239ACC[0];
    r->y = lbl_80239ACC[1];
    r->w = (float)x;
    r->h = (float)y;
    Ref rect(r);
    fn_80169D30(self->_08->_28, rect._p);
    return 0;
}

typedef void (*NotifyFn)(void*);
typedef void (*SetOwnerFn)(void*, void*);
typedef igU8 (*TestFn)(void*);

extern "C" bool fn_801667B0(Owner* self, void* key);

extern "C" void fn_801666DC(Owner* self, Child* child) {
    if (!fn_801667B0(self, child)) {
        fn_80028DC8(self->_08, child, 0);
        child->_0C = self;
        VFN(child, 0x50, NotifyFn)(child);
    }
}

extern "C" void fn_80166744(Owner* self, Child* child) {
    if (fn_801667B0(self, child)) {
        VFN(child, 0x54, NotifyFn)(child);
        child->_0C = 0;
        igU32 removed[2];
        fn_8002943C(removed, self->_08, child);
    }
}

static inline int indexOf(List* list, void* const& key) {
    for (int i = 0; i < list->count; i++) {
        if (key == list->items[i])
            return i;
    }
    return -1;
}

extern "C" bool fn_801667B0(Owner* self, void* key) {
    return indexOf((List*)self->_08->_08, key) >= 0;
}

extern "C" void fn_8016680C(Child* self, void* arg) {
    if (!VFN(self->_0C, 0x5C, TestFn)(self->_0C))
        VFN(self->_0C, 0x54, SetOwnerFn)(self->_0C, arg);
}

extern "C" void fn_80166874(Child* self, void* arg) {
    if (VFN(self->_0C, 0x5C, TestFn)(self->_0C))
        VFN(self->_0C, 0x58, SetOwnerFn)(self->_0C, arg);
}

extern "C" void fn_80166A08(Owner* self, void* child);

extern "C" void fn_801668DC(Owner* self) {
    if (!lbl_80242960 || !(lbl_80242960->_flags & 4))
        fn_8016830C();
    igMetaObject* meta = lbl_80242960;
    igS32 n = fn_80056A68(meta);
    for (igS32 i = 0; i < n; i++) {
        igS32 cls = fn_800569BC(meta, i);
        Ref child(0);
        {
            igObject* made;
            fn_80055FB0(&made, cls, fn_8005A8B4(self));
            child._p = made;
            if (made) {
                made->addRef();
                made->release();
            }
        }
        if (child._p)
            fn_80166A08(self, child._p);
    }
}

extern "C" void fn_80166A08(Owner* self, void* child) {
    fn_8005B9F8(self->_68, child);
    VFN(child, 0x50, SetOwnerFn)(child, self);
}

extern "C" void fn_80166A5C(Owner* self, void* child) {
    VFN(child, 0x54, SetOwnerFn)(child, self);
    igU32 removed[2];
    fn_8005BC74(removed, self->_68, child, 0);
}

#pragma dont_inline on
extern "C" void fn_80166ABC(Owner* self) {
    for (int i = self->_68->count - 1; i >= 0; i--)
        fn_80166A5C(self, self->_68->items[i]);
}

#pragma dont_inline reset

extern "C" void fn_80166B24(Owner* self, void* obj) {
    fn_8014FFB0(obj, self->_18);
    fn_80028DC8(self->_1C, obj, 0);
}

extern "C" void fn_80166B74(Owner* self, void* obj) {
    igU32 removed[2];
    fn_8002943C(removed, self->_1C, obj);
    if (removed[0] == lbl_802339D8.value)
        fn_8014FFB0(obj, 0);
}
