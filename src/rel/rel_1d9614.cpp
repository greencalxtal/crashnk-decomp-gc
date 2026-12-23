// REL unit .text 0x1D9614..0x1D9718: per-object update. Loads the resource of
// the handle on first use and, unless keep is set, resets the list window when
// it no longer covers the list.

typedef unsigned char u8;

extern "C" void fn_800590E4(void* object);

struct RefObj {
    void* vt;   // 0x0
    int count;  // 0x4
    int unk8;   // 0x8
};

static inline void release(RefObj* p) {
    if (p != 0) {
        p->count--;
        if ((p->count & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Owning handle.
struct Ref {
    RefObj* p;
    Ref(RefObj* o) : p(o) { if (p != 0) p->count++; }
    Ref(const Ref& o) : p(o.p) { if (p != 0) p->count++; }
    ~Ref() { release(p); }
    Ref& operator=(RefObj* n) {
        if (n != 0) n->count++;
        release(p);
        p = n;
        return *this;
    }
    Ref& operator=(const Ref& o) { return *this = o.p; }
};

struct List {
    u8 pad0[8];
    int count;    // 0x8
    u8 padC[4];
    void** items; // 0x10
};

struct Obj {
    u8 pad00[0x1C];
    List* list;     // 0x1C
    int index;      // 0x20
    u8 pad24[8];
    int unk2C;      // 0x2C
    int unk30;      // 0x30
    int unk34;      // 0x34
    u8 pad38[4];
    void* loaded;   // 0x3C
    RefObj* handle; // 0x40
};

extern "C" {
void* fn_1_1D7844(Ref handle, int arg);
int fn_1_1DA200();
}

static inline int size(List* l) { return l ? l->count : 0; }

extern "C" void fn_80058A2C(void* self, u8 arg);

extern "C" void fn_1_1D9614(Obj* self, u8 keep) {
    fn_80058A2C(self, keep);
    if (self->handle != 0 && self->handle->unk8 > 1) {
        self->loaded = fn_1_1D7844(self->handle, 0);
    }
    if (!keep) {
        if (size(self->list) !=
            self->unk34 + (self->unk30 + self->unk2C)) {
            fn_1_1DA200();
            self->unk34 = 0;
            self->unk30 = 0;
            self->unk2C = size(self->list);
        }
    }
}
