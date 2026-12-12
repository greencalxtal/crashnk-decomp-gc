// REL unit .text 0x1D9F04..0x1DA18C (VV rendering: clear the per-scene
// lists of the global state).
//
// fn_1_1D9F04 walks the state's entry table (count at +0x384), keeps each
// valid entry (fn_8005A5AC against lbl_1_bss_53260) in a counted stack
// temporary and calls fn_1_1DA0E0 on it, then releases and nulls the five
// handles at +0x660..+0x6A0 and +0x380 and calls fn_80058A30(self).
// fn_1_1DA0E0 releases every item of the list at +0x28, zeroes the array
// and clears its count. Type and member names are local placeholders.

typedef unsigned char u8;

struct RefObj {
    void* vt;
    int count;
};

extern "C" {
void fn_800590E4(void* p);
void fn_80058A30(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
}

static inline void releaseRef(RefObj* p) {
    if (!p)
        return;
    p->count--;
    if ((p->count & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(RefObj* p) {
    if (p)
        p->count++;
}

struct Hold {
    RefObj* p;
    Hold(RefObj* x) {
        p = x;
        keepRef(p);
    }
    void release() { releaseRef(p); }
};

struct List {
    u8 pad00[8];
    int count;        // +0x08
    u8 pad0C[4];
    RefObj** items;   // +0x10
};

struct Node {
    u8 pad00[0x28];
    List* list;       // +0x28
};

struct Table {
    u8 pad00[0x10];
    Node** entries;   // +0x10
};

struct Obj {
    u8 pad00[0x1C];
    Table* table;     // +0x1C
};

struct State {
    u8 pad000[0x380];
    void* field380;   // +0x380
    int count384;     // +0x384
    u8 pad388[0x660 - 0x388];
    RefObj* f660;     // +0x660
    u8 pad664[0xC];
    RefObj* f670;     // +0x670
    u8 pad674[0xC];
    RefObj* f680;     // +0x680
    u8 pad684[0xC];
    RefObj* f690;     // +0x690
    u8 pad694[0xC];
    RefObj* f6A0;     // +0x6A0
};

extern "C" void fn_1_1DA0E0(Node* self);

extern "C" {
extern State lbl_1_bss_53298;
extern void* lbl_1_bss_53260;
}

extern "C" void fn_1_1D9F04(Obj* self) {
    State* state = &lbl_1_bss_53298;
    for (int i = 0; i < state->count384; i++) {
        Node* entry = self->table->entries[i];
        if (entry && fn_8005A5AC(entry, lbl_1_bss_53260) != 0) {
        } else {
            entry = 0;
        }
        Hold h((RefObj*)entry);
        if (h.p)
            fn_1_1DA0E0((Node*)h.p);
        h.release();
    }

    releaseRef(state->f660);
    state->f660 = 0;
    releaseRef(state->f670);
    state->f670 = 0;
    releaseRef(state->f680);
    state->f680 = 0;
    releaseRef(state->f690);
    state->f690 = 0;
    releaseRef(state->f6A0);
    state->f6A0 = 0;
    state->field380 = 0;
    fn_80058A30(self);
}

extern "C" void fn_1_1DA0E0(Node* self) {
    List* list = self->list;
    int count = list->count;
    for (int i = 0; i < count; i++)
        releaseRef(list->items[i]);
    int n = list->count;
    for (int i = 0; i < n; i++)
        list->items[i] = 0;
    list->count = 0;
}
