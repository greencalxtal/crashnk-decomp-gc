// Engine unit .text 0x8006B524..0x8006BB68: the engine's string-keyed table
// (10 functions). fn_8006B524 builds a table over an owner object, fn_8006B588
// releases it, fn_8006B5DC creates/destroys the global instance, fn_8006B684 /
// fn_8006B730 / fn_8006B7F8 are the locked wrappers, fn_8006B8A4 unlinks a
// node, fn_8006B980 is the binary search, fn_8006BA3C erases and fn_8006BAAC
// inserts one entry. Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern igObject* lbl_80233B08;

void* fn_8004B1D4(void* p, igU32 size);
void fn_8004B2E0(void* p);
void* fn_8004E1C0();
void* fn_8006666C(void* arg);
void fn_8006BBA0(void* self);
void fn_8006BC20(void* node, igS32 n);
void* memmove(void* dst, const void* src, igU32 n);
igS32 strcmp(const char* a, const char* b);
}

struct Node {
    void* _0;    // 0
    Node* p4;    // 4
    Node* p8;    // 8
};

struct Entry {
    igU32 _0;      // 0
    igS32 refs;    // 4
    char key[];    // 8, the key text is stored inline
};

struct Owner {
    void* _0;
    Node* head;    // 4
    void* _8;
    void* vt;      // 0xC
};

struct Map {
    Owner* owner;   // 0
    igU32 count;    // 4
    igU32 step;     // 8
    igU32 cap;      // 0xC
    Entry** items;  // 0x10
    igU32 locked;   // 0x14
};

extern "C" igS32 fn_8006B980(Map* self, void* key, void** out1, igU32* out2);
extern "C" void fn_8006BAAC(Map* self, void* value, igU32 idx);
extern "C" void fn_8006BA3C(Map* self, igU32 idx);

static inline void lockOut(void* out, void* obj) {
    void* vt = *(void**)obj;
    ((void (*)(void*, void*, igS32))((void**)vt)[30])(out, obj, 1);
}

static inline void unlockOut(void* out, void* obj) {
    void* vt = *(void**)obj;
    ((void (*)(void*, void*))((void**)vt)[28])(out, obj);
}

extern "C" Map* fn_8006B524(Map* self, Owner* owner, igU32 cap) {
    self->owner = owner;
    self->count = 0;
    self->step = 0;
    self->cap = cap;
    void* vt = *(void**)owner->vt;
    self->items = (Entry**)((void* (*)(void*, igU32))((void**)vt)[45])(owner->vt, cap * 4);
    self->locked = 0;
    return self;
}

extern "C" Map* fn_8006B588(Map* self, igS16 n) {
    if (self) {
        fn_8004B2E0(self->items);
        if (n > 0)
            fn_8006BBA0(self);
    }
    return self;
}

extern "C" void fn_8006B5DC(igU8 create) {
    if (create) {
        if (!lbl_80233B08) {
            igObject* o = (igObject*)fn_8006666C(fn_8004E1C0());
            void* out;
            void* vt = *(void**)o;
            ((void (*)(void*, void*))((void**)vt)[20])(&out, o);
            lbl_80233B08 = o;
        }
    } else {
        if (lbl_80233B08) {
            igObject* o = lbl_80233B08;
            lbl_80233B08 = 0;
            o->release();
        }
    }
}

extern "C" void* fn_8006B684(Map* self, void* key) {
    void* lock;
    void* out1 = 0;
    igU32 out2 = 0;
    if (lbl_80233B08)
        lockOut(&lock, lbl_80233B08);
    fn_8006B980(self, key, &out1, &out2);
    if (lbl_80233B08)
        unlockOut(&lock, lbl_80233B08);
    return out1;
}

extern "C" void* fn_8006B730(Map* self, void* out, void* a, void* key) {
    void* lock;
    if (lbl_80233B08)
        lockOut(&lock, lbl_80233B08);
    *(void**)out = a;
    *((igU32*)out + 1) = 1;
    igU32 out2 = 0;
    void* out1 = 0;
    fn_8006B980(self, key, &out1, &out2);
    fn_8006BAAC(self, out, out2);
    if (lbl_80233B08)
        unlockOut(&lock, lbl_80233B08);
    return out;
}

extern "C" void fn_8006B7F8(Map* self, void* node) {
    void* lock;
    if (lbl_80233B08)
        lockOut(&lock, lbl_80233B08);
    igU32 out2 = 0;
    void* out1 = 0;
    fn_8006B980(self, (char*)node + 8, &out1, &out2);
    fn_8006BA3C(self, out2);
    if (lbl_80233B08)
        unlockOut(&lock, lbl_80233B08);
}

extern "C" void fn_8006B8A4(Map* self, Node* node) {
    void* lock;
    if (lbl_80233B08)
        lockOut(&lock, lbl_80233B08);
    if ((igS32)self->locked > 0) {
        Owner* o = self->owner;
        if (node == o->head) {
            o->head = node->p4;
        } else {
            Node* n = node->p8;
            n->p4 = node->p4;
            if (n->p4)
                n->p4->p8 = n;
        }
        fn_8006BC20(node, 1);
    } else {
        self->locked = self->locked + 1;
    }
    if (lbl_80233B08)
        unlockOut(&lock, lbl_80233B08);
}

extern "C" igS32 fn_8006B980(Map* self, void* key, void** out1, igU32* out2) {
    igU32 step = self->step;
    igU32 base = 0;
    while (step) {
        igU32 idx = base + step;
        if (self->count >= idx) {
            Entry* e = self->items[idx - 1];
            char* k = e->key; // inline at +8
            igS32 c = strcmp((char*)key, k);
            if (!c) {
                e->refs++;
                *out1 = k;
                *out2 = idx - 1;
                return 1;
            }
            if (c > 0)
                base = idx;
        }
        step >>= 1;
    }
    *out2 = base;
    return 0;
}

extern "C" void fn_8006BA3C(Map* self, igU32 idx) {
    self->count = self->count - 1;
    Entry** base = self->items + idx;
    memmove(base, base + 1, (self->count - idx) * 4);
    if (self->count < self->step)
        self->step = self->step >> 1;
}

extern "C" void fn_8006BAAC(Map* self, void* value, igU32 idx) {
    if (self->count == self->cap) {
        igU32 cap = self->cap * 2;
        self->items = (Entry**)fn_8004B1D4(self->items, cap * 4);
        self->cap = cap;
    }
    Entry** base = self->items + idx;
    memmove(base + 1, base, (self->count - idx) * 4);
    self->items[idx] = (Entry*)value;
    self->count = self->count + 1;
    if (self->step * 2 <= self->count)
        self->step = self->step ? self->step * 2 : 1;
}
