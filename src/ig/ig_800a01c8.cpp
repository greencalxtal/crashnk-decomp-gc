// ig unit .text 0x800A01C8-0x800A0704: visual context window (open, close,
// set context, set title). The title is a pooled, reference-counted string.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

struct StringHeader {
    void* pool;
    igS32 refCount;
};

struct Window : igObject {
    igS32 _08;       // width
    igS32 _0C;       // height
    igU32 _10;
    igU32 _14;
    igObject* _18;   // visual context
    igU32 _1C;
    igU32 _20;
    void* _24;       // _24 is the title (char*, header 8 bytes before)
    igS32 _28;       // context id
    igU8 _2C;        // open
};

struct ContextDesc {
    igS32 _00;
    igS32 width;
    igS32 height;
    igS32 _0C;
    igS32 _10;
    igS32 _14;
    igS32 _18;
    igF32 _1C;
};

/* Slots of the context's vtable: 0x74, 0xAC, 0xBC, 0xC8 (slot n at 8 + 4n). */
class VtContext {
    IG_MWCC_VT_HEADER();
public:
#define D(n) virtual void d##n();
    D(0) D(1) D(2) D(3) D(4) D(5) D(6) D(7) D(8) D(9) D(10) D(11) D(12) D(13) D(14)
    D(15) D(16) D(17) D(18) D(19) D(20) D(21) D(22) D(23) D(24) D(25) D(26)
    virtual igResult m74();
    D(28) D(29) D(30) D(31) D(32) D(33) D(34) D(35) D(36) D(37) D(38) D(39) D(40)
    virtual igS32 mAC(ContextDesc* desc);
    D(42) D(43) D(44)
    virtual igS32 mBC();
    D(46) D(47)
    virtual void mC8(igS32 id, igS32* width, igS32* height);
#undef D
};

extern "C" {
extern void* lbl_802333A8; // string pool, created on first use
extern char lbl_80205978[];
extern char lbl_80205980[];
extern const igF32 lbl_801E6FC0;

void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* block, void* header);
void fn_800795F4(const char* fmt, ...);
void* fn_8005A8B4(void* self);
void* fn_800E0B34(void* arg);
}

static inline void setString(void** slot, const char* text) {
    if (!lbl_802333A8) {
        void* pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    void* string = fn_800468DC(lbl_802333A8, text);
    char* old = (char*)*slot;
    if (old) {
        StringHeader* header = (StringHeader*)(old - 8);
        if (--header->refCount == 0)
            fn_8006BD54(header->pool, header);
    }
    *slot = string;
}

extern "C" void fn_800A01C8(Window* self) {
    self->_28 = -1;
    if (self->_18)
        self->_18->release();
    self->_18 = 0;
    setString(&self->_24, 0);
    self->_2C = 0;
}

extern "C" igS32 fn_800A02AC(Window* self, igObject* context) {
    if (context) {
        if (context)
            context->addRef();
        if (self->_18)
            self->_18->release();
        self->_18 = context;
        return 1;
    }
    return 0;
}

/* Slot 0x54 of the window's vtable: 19 dummies, then the method (slot n at 8 + 4n). */
class VtWindow54 {
    IG_MWCC_VT_HEADER();
public:
#define D(n) virtual void d##n();
    D(0) D(1) D(2) D(3) D(4) D(5) D(6) D(7) D(8) D(9) D(10) D(11) D(12) D(13) D(14)
    D(15) D(16) D(17) D(18)
#undef D
    virtual void* m54(void* a, igS32 b, igS32 c);
};

extern "C" void* fn_800A032C(Window* self) {
    return ((VtWindow54*)self)->m54(self->_24, self->_08, self->_0C);
}

extern "C" igS32 fn_800A0364(Window* self, const char* title) {
    if (!title)
        setString(&self->_24, lbl_80205978);
    else
        setString(&self->_24, title);
    if (self->_18) {
        self->_28 = ((VtContext*)self->_18)->mBC();
        if (self->_28 == -1) {
            ContextDesc desc;
            desc._00 = 1;
            desc.width = 0x280;
            desc.height = 0x1C0;
            desc._0C = -1;
            desc._10 = -1;
            desc._14 = -1;
            desc._18 = -1;
            desc._1C = lbl_801E6FC0;
            self->_28 = ((VtContext*)self->_18)->mAC(&desc);
        }
        igS32 width;
        igS32 height;
        ((VtContext*)self->_18)->mC8(self->_28, &width, &height);
        self->_08 = width;
        self->_0C = height;
    } else {
        igObject* context = (igObject*)fn_800E0B34(fn_8005A8B4(self));
        if (context)
            context->addRef();
        if (self->_18)
            self->_18->release();
        self->_18 = context;
        if (!self->_18) {
            fn_800795F4(lbl_80205980);
            return 0;
        }
        self->_18->release();
        ContextDesc desc;
        desc._00 = 1;
        desc.width = 0x280;
        desc.height = 0x1C0;
        desc._0C = 0x18;
        desc._10 = 0;
        desc._14 = 0x20;
        desc._18 = 0;
        desc._1C = lbl_801E6FC0;
        self->_28 = ((VtContext*)self->_18)->mAC(&desc);
    }
    ((VtContext*)self->_18)->m74();
    self->_2C = 1;
    return 1;
}

extern "C" void fn_800A064C(Window* self, const char* title) {
    if (title && title[0])
        setString(&self->_24, title);
}
