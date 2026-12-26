// REL unit .text 0x1D8454..0x1D8728 (inside auto/tu_1d80b0): removes one entry
// from the 0x58-byte keyed table at lbl_1_bss_538F8 and notifies the objects it
// referenced.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// A Key is {smart pointer at +0, 20 ints at +4 (init -1), count at +0x54}. The
// lookup key takes arg's handle (refcount++), finds the entry through
// fn_1_1D8728, then the stored entry is copied out (handle refcount++ again),
// its count ids are walked high to low: each non-(-1) id indexes
// lbl_1_bss_53618->+0x1C->+0x10; a non-null object that passes
// fn_8005A5AC(obj, lbl_1_bss_53260) gets fn_1_1D951C(obj, arg). The table slot
// is freed with fn_800284A4(container, index, 0x58) and both handles released
// (count--, and fn_800590E4 when the low 23 bits are zero). Returns 1, or 0
// when the entry was not found. fn_1_1DA200 brackets the table access.

typedef unsigned int u32;

struct RefObj {
    void* vt;  // 0x0
    int count; // 0x4
};

struct Key {
    RefObj* ptr; // 0x0
    int ids[20]; // 0x4
    int count;   // 0x54
};

struct Container {
    char pad[8];
    int count;   // 0x8
    int padC;
    Key* entries; // 0x10
};

struct Table1C {
    char pad[0x10];
    void** entries; // 0x10
};

struct Obj53618 {
    char pad[0x1C];
    Table1C* table; // 0x1C
};

extern "C" {
void fn_1_1DA200();
int fn_1_1D8728(Container* c, Key* key);
void fn_800284A4(Container* c, int index, int size);
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* a, void* b);
void fn_1_1D951C(void* obj, void* arg);
extern Container* lbl_1_bss_538F8;
extern Obj53618* lbl_1_bss_53618;
extern void* lbl_1_bss_53260;
}

static void release(RefObj* p) {
    if (!p)
        return;
    p->count--;
    if ((p->count & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static void keep(RefObj* p) {
    if (p)
        p->count++;
}

extern "C" int fn_1_1D8454(RefObj* arg) {
    fn_1_1DA200();
    if (!lbl_1_bss_53618)
        return 0;

    Key a;
    a.ptr = 0;
    a.count = 0;
    for (int i = 0; i < 20; i++)
        a.ids[i] = -1;
    keep(arg);
    a.ptr = arg;

    int index = fn_1_1D8728(lbl_1_bss_538F8, &a);
    fn_1_1DA200();
    if (index == -1) {
        release(a.ptr);
        a.ptr = 0;
        return 0;
    }

    Key* entry = &lbl_1_bss_538F8->entries[index];
    Key b;
    b.ptr = entry->ptr;
    keep(b.ptr);
    for (int i = 0; i < 20; i++)
        b.ids[i] = entry->ids[i];
    b.count = entry->count;

    for (int i = b.count - 1; i >= 0; i--) {
        int id = b.ids[i];
        if (id == -1)
            continue;
        void* obj = lbl_1_bss_53618->table->entries[id];
        if (obj && fn_8005A5AC(obj, lbl_1_bss_53260))
            fn_1_1D951C(obj, arg);
    }

    fn_800284A4(lbl_1_bss_538F8, index, 0x58);
    release(b.ptr);
    b.ptr = 0;
    release(a.ptr);
    a.ptr = 0;
    return 1;
}
