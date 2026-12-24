// Engine unit .text 0x80166BF0..0x801672C8: per-frame and life-cycle broadcast
// over the component list, engine window/viewport setup.
#include "ig/ig_object.h"

// Virtual slot at byte offset OFF of the object's vtable, as a function type.
#define VFN(obj, off, type) (*(type*)(*(char**)(obj) + (off)))

typedef void (*NotifyFn)(void*);
typedef igU8 (*AcceptFn)(void*, void*);
typedef void* (*GetFn)(void*);

struct Ref {
    igObject* _p;
    Ref(void* p) : _p((igObject*)p) {}
    ~Ref() {
        if (_p)
            _p->release();
    }
};

struct List {
    igU8 _00[8];
    igS32 count;     // 0x08
    igU32 _0C;
    void** items;    // 0x10
};

struct Holder {
    igU8 _00[8];
    List* list;      // 0x08
};

struct App {
    igU8 _00[8];
    Holder* holder;      // 0x08
    igU8 _0C[4];
    List* pending;       // 0x10
    igObject* context;   // 0x14
    igObject* visual;    // 0x18
    Holder* group;       // 0x1C
    void* link;          // 0x20
    Holder* source;      // 0x24
    igU8 _28[4];
    void* node;          // 0x2C
    void* clock;         // 0x30
    igU8 _34[4];
    long long last;      // 0x38
    long long delta;     // 0x40
    igS32 scale;         // 0x48
};

struct StrRef {
    char* _p;
    StrRef(char* p) : _p(p) {}
    ~StrRef();
};

extern "C" {
extern void* lbl_802333A8;
extern char lbl_80224510[];

void fn_80029470(void* out, void* obj, void* a, void* b);
void fn_8005B9F8(void* list, void* value);
void fn_80058A54(void* self);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
char* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* block, void* header);
void fn_800295F0(void* obj, const char* name);
void fn_80028F0C(void* obj, const void* a, const void* b);
void fn_80028DC8(void* self, void* key, igU32 flag);
void fn_80146570(void* link, void* source);
void fn_801464BC(void* link, void* context);
void fn_8016618C(igObject** out);
void fn_8014FFB0(void* a, void* b);
}

StrRef::~StrRef() {
    if (_p) {
        igStringHeader* h = (igStringHeader*)(_p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

static inline char* makeString(const char* s) {
    if (!s)
        return 0;
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    return fn_800468DC(lbl_802333A8, s);
}

extern "C" void fn_80166BF0(App* self, void* a, void* b) {
    igU32 out[2];
    fn_80029470(out, self->group, a, b);
}

extern "C" void fn_80166C24(App* self, void* obj) {
    for (igU32 i = 0; i < (igU32)self->holder->list->count; i++) {
        void* child = self->holder->list->items[i];
        if (VFN(child, 0x60, AcceptFn)(child, obj))
            break;
    }
    fn_8005B9F8(self->pending, obj);
}

extern "C" void fn_80166CB4(App* self) {
    for (igU32 i = 0; i < (igU32)self->holder->list->count; i++) {
        void* child = self->holder->list->items[i];
        VFN(child, 0x64, NotifyFn)(child);
    }
    List* list = self->pending;
    igS32 n = list->count;
    for (igS32 j = 0; j < n; j++) {
        igObject* item = (igObject*)list->items[j];
        if (item)
            item->release();
    }
    for (igS32 k = 0; k < list->count; k++)
        list->items[k] = 0;
    list->count = 0;
}

extern "C" void fn_80166DA8(App* self) {
    self->delta = 0;
    self->last = 0;
    for (igU32 i = 0; i < (igU32)self->holder->list->count; i++) {
        void* child = self->holder->list->items[i];
        VFN(child, 0x58, NotifyFn)(child);
    }
    VFN(self->clock, 0x60, NotifyFn)(self->clock);
}

extern "C" void fn_80166E40(App* self) {
    VFN(self->clock, 0x64, NotifyFn)(self->clock);
    for (igU32 i = 0; i < (igU32)self->holder->list->count; i++) {
        void* child = self->holder->list->items[i];
        VFN(child, 0x5C, NotifyFn)(child);
    }
}

extern "C" void fn_80166EC8(App* self) {
    const char* str = lbl_80224510;
    fn_80058A54(self);
    StrRef a(makeString(str + 0xCC));
    StrRef b(makeString(str + 0xD8));
    StrRef c(makeString(str + 0xE4));
    fn_800295F0(self->group, a._p);
    fn_800295F0(self->group, b._p);
    fn_800295F0(self->group, c._p);
    fn_80028F0C(self->group, a._p, b._p);
    fn_80028F0C(self->group, b._p, c._p);
    fn_80028F0C(self->group, self->node, a._p);
    fn_80028DC8(self->group, self->node, 0);
    self->scale = 0x40000;
    self->source->list = (List*)self;
    fn_80146570(self->link, self->source);
}

extern "C" void fn_80167104(App* self) {
    if (!self->context) {
        Ref made(0);
        fn_8016618C(&made._p);
        if (made._p)
            made._p->addRef();
        if (self->context)
            self->context->release();
        self->context = made._p;
    }
    igObject* visual = (igObject*)VFN(self->context, 0x8C, GetFn)(self->context);
    if (visual)
        visual->addRef();
    if (self->visual)
        self->visual->release();
    self->visual = visual;
    fn_801464BC(self->link, self->context);
    igS32 n = self->group->list->count;
    for (igS32 i = 0; i < n; i++)
        fn_8014FFB0(self->group->list->items[i], self->visual);
}

extern "C" void fn_80167258(App* self) {
    igS32 n = self->group->list->count;
    for (igS32 i = 0; i < n; i++)
        fn_8014FFB0(self->group->list->items[i], 0);
}
