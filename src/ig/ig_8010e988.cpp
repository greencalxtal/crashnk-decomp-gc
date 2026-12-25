// ig unit .text 0x8010E988-0x801100C8: the environment map effect. Its shared
// and per-instance render states and the two attribute lists built from them.
// The base effect is in ig_80109fa8.cpp, the state swap in ig_801100c8.cpp.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct Owner;
struct EffectState;

/* The base class' EffectState and what the environment map adds to it. */
struct EnvMap {
    igU8 _00[0x20];
    void* _20;
    igObject* _24;
    igS32 _28;
    igF32 _2C;
    igU8 _30;
    igU8 _31[3];
    void* _34;
    igS32 _38;
    igU8 _3C;
    igU8 _3D[3];
    void* _40; // the two lists of attribute lists
    void* _44;
    igU8 _48;
    igU8 _49;
    igU8 _4A[2];
    igObject* _4C;
    igObject* _50;
    igObject* _54;
    igObject* _58;
    igObject* _5C;
    igObject* _60;
    igObject* _64;
    igObject* _68;
    igObject* _6C;
    igObject* _70;
    igU8 _74; // opacity, 0xFF = opaque
    igU8 _75[3];
    igObject* _78; // the 1x1 scale image and its states
    igObject* _7C;
    igObject* _80;
};

extern "C" {
extern igObject* lbl_80240304;
extern igObject* lbl_80240308;
extern igObject* lbl_80240828;
extern igObject* lbl_80240838;
extern igObject* lbl_80240848;
extern igObject* lbl_80240878;
extern char lbl_802403B0[];
extern char lbl_802183E8[]; // "envMapShaderScaleImage"
extern void* lbl_802333A8;  // string pool
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
igObject* fn_8008829C(void* pool);
igObject* fn_80089144(void* pool);
igObject* fn_800924F0(void* pool);
void fn_80097578(void* self, void* value, igS32 index);
void* fn_8009768C(void* self, igS32 index);
igObject* fn_80097A64(void* pool);
igObject* fn_80098284(void* pool);
igObject* fn_8009878C(void* pool);
void fn_80098BB4(void* self, int mode);
void fn_80099328(void* self, int which, igS32 value);
igObject* fn_800994A4(void* pool);
igObject* fn_8009A8B4(void* pool);
igObject* fn_8009ACD8(void* pool);
void fn_800C85F0(void* obj, char** name);
igObject* fn_800CC6E4(void* pool);
void fn_80109FA8(void* self, void* arg); // the second argument is unused
void fn_8010A0E8(void* self); // the argument is unused
void fn_8010A1D4(EffectState* self);
void fn_8010A8C0(void* self);
void fn_8010B12C(void* self);
void fn_801100C8(Owner* self, float value);
void fn_801100F4(Owner* self);
void fn_8010F4A0(EnvMap* self, void* arg);
void fn_8010F694(EnvMap* self, void* arg);
void fn_8010F94C(EnvMap* self, void* arg);
void fn_8010FCD0(EnvMap* self, void* arg);
}

/* The unit's static handles (constructed by fn_801108B4), addressed from the
 * start of its .bss as retail does. */
#define HANDLE(off) (*(igObject**)(bss + (off)))

// not a template: mwcc emits functions that instantiate one out of order
static inline igObject* load(igObject*& slot) { return slot; }
static inline void* load(void*& slot) { return slot; }

// virtual call through the slot at byte offset `off`, with one argument
#define call(obj, off, arg) ((igObjectVt*)(obj))->v##off((void*)(arg))

/* Owns the creation reference of a new object. */
struct New {
    New(igObject* p) : _p(p) {}
    ~New() { if (_p) _p->release(); }
    igObject* _p;
};

static inline void set(igObject*& slot, const New& value) {
    igObject* p = value._p;
    if (p)
        p->addRef();
    if (slot)
        slot->release();
    slot = p;
}

/* Drops the old object, then creates the new one in its place. */
static inline void create(igObject*& slot, igObject* (*make)(void*), void* pool) {
    if (slot)
        slot->release();
    slot = make(pool);
}

static inline void clear(igObject*& slot) {
    if (slot)
        slot->release();
    slot = 0;
}

static inline char* internName(const char* name) {
    if (!name)
        return 0;
    if (!lbl_802333A8) {
        void* p = (void*)fn_80046988(0x10);
        if (p)
            p = fn_8004679C(p);
        lbl_802333A8 = p;
    }
    return fn_800468DC(load(lbl_802333A8), name);
}

static inline void dropName(char* str) {
    if (str) {
        igStringHeader* h = (igStringHeader*)(str - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

static inline void setWord0C(igObject* o, igS32 value) {
    *(igS32*)((char*)o + 0xC) = value;
}

static inline void add(New& list, igObject* value) {
    fn_8005B9F8(list._p, value);
}

extern "C" void fn_8010E988(EnvMap* self) {
    if (self->_20 && !fn_8009768C(self->_20, 0))
        fn_8010B12C(self->_20);
}

extern "C" void fn_8010E9D4(EnvMap* self, igF32 value) {
    if (self->_3C && self->_74 != 0xFF) {
        fn_801100C8((Owner*)self, value);
        fn_801100F4((Owner*)self);
    } else {
        fn_801100C8((Owner*)self, value);
        self->_3C = 0;
    }
}

extern "C" void fn_8010EA34(EnvMap* self, void* arg) {
    char* const bss = lbl_802403B0;
    fn_80109FA8(self, arg);
    if (!HANDLE(0x478)) {
        create(HANDLE(0x478), fn_8009A8B4, fn_8005A8B4(self));
        call(HANDLE(0x478), 0x074, 0);
        call(HANDLE(0x478), 0x058, 0);
    }
    if (!HANDLE(0x488)) {
        create(HANDLE(0x488), fn_8009ACD8, fn_8005A8B4(self));
        call(HANDLE(0x488), 0x074, 1);
        call(HANDLE(0x488), 0x058, 1);
    }
    if (!HANDLE(0x498)) {
        create(HANDLE(0x498), fn_8009ACD8, fn_8005A8B4(self));
        call(HANDLE(0x498), 0x074, 1);
        call(HANDLE(0x498), 0x058, 2);
    }
    if (!HANDLE(0x4A8)) {
        create(HANDLE(0x4A8), fn_8009ACD8, fn_8005A8B4(self));
        call(HANDLE(0x4A8), 0x074, 1);
        call(HANDLE(0x4A8), 0x058, 5);
    }
    if (!HANDLE(0x4B8)) {
        create(HANDLE(0x4B8), fn_8009ACD8, fn_8005A8B4(self));
        call(HANDLE(0x4B8), 0x074, 1);
        call(HANDLE(0x4B8), 0x058, 6);
    }
    if (!HANDLE(0x4C8)) {
        create(HANDLE(0x4C8), fn_800924F0, fn_8005A8B4(self));
        call(HANDLE(0x4C8), 0x074, 0);
    }
}

extern "C" void fn_8010ED40(EnvMap* self) {
    char* const bss = lbl_802403B0;
    clear(HANDLE(0x478));
    clear(HANDLE(0x488));
    clear(HANDLE(0x498));
    clear(HANDLE(0x4A8));
    clear(HANDLE(0x4B8));
    clear(HANDLE(0x4C8));
    fn_8010A0E8(self);
}

extern "C" void fn_8010EEA0(EnvMap* self) {
    fn_8010A1D4((EffectState*)self);
    *(igS32*)((char*)self->_20 + 0x60) = 2;
    if (!fn_8009768C(self->_20, 0))
        fn_8010B12C(self->_20);
    if (self->_49)
        fn_80098BB4(self->_20, 1);
    call(self->_50, 0x074, 2);
    create(self->_70, fn_80089144, fn_8005A8B4(self));
    call(self->_70, 0x074, 1);
    call(self->_70, 0x078, 1);
    fn_801100C8((Owner*)self, self->_2C);
    if (self->_74 != 0xFF) {
        New image(fn_800CC6E4(fn_8005A8B4(self)));
        char* name = internName(lbl_802183E8);
        fn_800C85F0(image._p, &name);
        dropName(name);

        set(self->_78, New(fn_80097A64(fn_8005A8B4(self))));
        fn_80097578(self->_78, image._p, 0);
        call(self->_78, 0x074, 0);
        call(self->_78, 0x078, 0);
        call(self->_78, 0x07C, 0);
        call(self->_78, 0x080, 0);

        set(self->_7C, New(fn_80098284(fn_8005A8B4(self))));
        call(self->_7C, 0x078, self->_78);
        call(self->_7C, 0x058, 0);

        set(self->_80, New(fn_800994A4(fn_8005A8B4(self))));
        setWord0C(self->_80, 0);
        call(self->_80, 0x058, 0);
        fn_801100F4((Owner*)self);
    }
}

extern "C" void fn_8010F2B8(EnvMap* self) {
    fn_8010A8C0(self);
    clear(self->_70);
    self->_74 = 0xFF;
    clear(self->_78);
    clear(self->_7C);
    clear(self->_80);
}

extern "C" void fn_8010F3AC(EnvMap* self, void* arg) {
    call(self, 0x0C4, arg);
    self->_3C = 1;
    if (!self->_20)
        return;
    call(self, 0x0B8, arg);
    call(self, 0x0C0, arg);
    if (self->_34)
        fn_8010FCD0(self, arg);
    else if (self->_74 != 0xFF)
        fn_8010F94C(self, arg);
    else if (self->_30 || !self->_24)
        fn_8010F694(self, arg);
    else
        fn_8010F4A0(self, arg);
}

/* One pass: diffuse texture and environment map together. */
extern "C" void fn_8010F4A0(EnvMap* self, void*) {
    New a(fn_8008829C(fn_8005A8B4(self)));
    New b(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(self->_40, a._p);
    fn_8005B9F8(self->_44, b._p);
    self->_48 = 0;
    add(a, load(lbl_80240304));
    add(b, load(lbl_80240304));
    add(a, self->_24);
    add(b, self->_24);
    add(a, self->_5C);
    add(b, self->_5C);
    add(a, self->_60);
    add(b, self->_60);
    add(a, self->_58);
    add(b, self->_58);
    add(a, load(lbl_80240838));
    add(b, load(lbl_80240838));
    call(self->_4C, 0x058, 1);
    add(a, self->_4C);
    add(b, self->_4C);
    call(self->_54, 0x058, 1);
    add(a, self->_54);
    add(b, self->_54);
    call(self->_50, 0x058, 1);
    add(a, self->_50);
    add(b, self->_50);
}

/* Two passes: the diffuse texture (a, c), then the environment map (b, d). */
extern "C" void fn_8010F694(EnvMap* self, void*) {
    New a(fn_8008829C(fn_8005A8B4(self)));
    New b(fn_8008829C(fn_8005A8B4(self)));
    New c(fn_8008829C(fn_8005A8B4(self)));
    New d(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(self->_40, a._p);
    fn_8005B9F8(self->_44, c._p);
    fn_8005B9F8(self->_40, b._p);
    fn_8005B9F8(self->_44, d._p);
    self->_48 = 1;
    if (self->_24) {
        add(a, load(lbl_80240304));
        add(d, load(lbl_80240304));
        add(a, self->_24);
        add(c, self->_24);
        add(a, self->_5C);
        add(c, self->_5C);
        add(a, self->_60);
        add(c, self->_60);
        add(a, self->_58);
        add(c, self->_58);
    } else {
        add(b, load(lbl_80240304));
        add(d, load(lbl_80240304));
    }
    add(b, load(lbl_80240308));
    add(d, load(lbl_80240308));
    add(b, self->_70);
    add(d, self->_70);
    add(b, self->_50);
    add(d, self->_50);
    add(b, load(lbl_80240828));
    add(d, load(lbl_80240828));
    add(b, self->_4C);
    add(d, self->_4C);
    setWord0C(self->_54, 0);
    add(b, self->_54);
    add(d, self->_54);
}

/* Two passes with the environment map scaled by the 1x1 image. */
extern "C" void fn_8010F94C(EnvMap* self, void*) {
    self->_48 = 1;
    New a(fn_8008829C(fn_8005A8B4(self)));
    New b(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(self->_40, a._p);
    fn_8005B9F8(self->_44, b._p);
    if (self->_24) {
        add(a, load(lbl_80240304));
        add(a, self->_58);
        add(a, self->_24);
        add(b, self->_24);
        add(a, self->_5C);
        add(b, self->_5C);
        add(a, self->_60);
        add(b, self->_60);
    }
    create(a._p, fn_8008829C, fn_8005A8B4(self));
    create(b._p, fn_8008829C, fn_8005A8B4(self));
    fn_8005B9F8(self->_40, a._p);
    fn_8005B9F8(self->_44, b._p);
    if (self->_24) {
        add(b, load(lbl_80240304));
        add(b, self->_58);
    } else {
        add(a, load(lbl_80240304));
        add(b, load(lbl_80240304));
    }
    add(a, self->_70);
    add(b, self->_70);
    add(a, load(lbl_80240308));
    add(b, load(lbl_80240308));
    add(a, load(lbl_80240878));
    add(b, load(lbl_80240878));
    add(a, self->_7C);
    add(b, self->_7C);
    add(a, self->_80);
    add(b, self->_80);
    add(a, load(lbl_80240838));
    add(b, load(lbl_80240838));
    call(self->_4C, 0x058, 1);
    add(a, self->_4C);
    add(b, self->_4C);
    call(self->_54, 0x058, 1);
    setWord0C(self->_54, 1);
    add(a, self->_54);
    add(b, self->_54);
    call(self->_50, 0x058, 1);
    add(a, self->_50);
    add(b, self->_50);
}

/* One pass with the gloss map _34; needs a third texture unit. */
extern "C" void fn_8010FCD0(EnvMap* self, void* arg) {
    if ((long)call(arg, 0x050, 8) < 2) {
        fn_8010F694(self, arg);
        return;
    }
    self->_48 = 1;
    if (self->_68 == self->_58) {
        set(self->_68, New(fn_8009878C(fn_8005A8B4(self))));
        call(self->_68, 0x074, 0);
        call(self->_68, 0x078, self->_38);
    }
    New a(fn_8008829C(fn_8005A8B4(self)));
    New b(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(self->_40, a._p);
    fn_8005B9F8(self->_44, b._p);
    if (self->_24) {
        add(a, load(lbl_80240304));
        add(b, load(lbl_80240304));
        add(a, self->_58);
        add(b, self->_58);
        add(a, self->_24);
        add(b, self->_24);
        add(a, self->_5C);
        add(b, self->_5C);
        add(a, self->_60);
        add(b, self->_60);
    }
    call(self->_68, 0x058, 1);
    add(a, self->_68);
    add(b, self->_68);
    add(a, load(lbl_80240838));
    add(b, load(lbl_80240838));
    call(self->_64, 0x058, 1);
    add(a, self->_64);
    add(b, self->_64);
    call(self->_6C, 0x058, 1);
    setWord0C(self->_6C, 0x12);
    fn_80099328(self->_6C, 0, 3);
    add(a, self->_6C);
    add(b, self->_6C);
    add(a, load(lbl_80240848));
    add(b, load(lbl_80240848));
    call(self->_4C, 0x058, 2);
    add(a, self->_4C);
    add(b, self->_4C);
    call(self->_54, 0x058, 2);
    setWord0C(self->_54, 0x17);
    fn_80099328(self->_54, 0, 3);
    fn_80099328(self->_54, 1, 0);
    add(a, self->_54);
    add(b, self->_54);
    call(self->_50, 0x058, 2);
    add(a, self->_50);
    add(b, self->_50);
}
