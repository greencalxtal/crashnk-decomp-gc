// REL unit .text 0x1D9F04..0x1DA18C (VV rendering: scene detach).
//
// fn_1_1D9F04 empties the +0x28 list of every node of the scene object, drops
// the five lists of the scene state at lbl_1_bss_53298 (see rel_1d9718.cpp) and
// forgets the scene; fn_1_1DA0E0 releases and clears one node's +0x28 list.
// Names are local placeholders: only offsets, call targets and the refcount
// protocol are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct List;

// Common header of the engine objects: vtable, then the reference count.
struct Object {
    void* vt;       // 0x00
    s32 refcount;   // 0x04
};

struct Node : Object {
    u8 pad08[0x14];
    List* list1C;   // 0x1C
    u8 pad20[8];
    List* list28;   // 0x28
};

struct List : Object {
    s32 count;      // 0x08
    s32 pad0C;      // 0x0C
    Node** items;   // 0x10
};

extern "C" {
u8 fn_8005A5AC(void* object, void* meta);
void fn_80058A30(void* self);
void fn_800590E4(void* object);
void fn_1_1DA0E0(Node* self);
}

// Decrement the reference count and free the object when its low 23 bits
// reach zero.
static inline void release(Object* o) {
    if (o != 0) {
        o->refcount--;
        if ((o->refcount & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

// Owning handle.
template <class T>
struct Ref {
    T* p;
    Ref(T* o) : p(o) { if (p != 0) p->refcount++; }
    ~Ref() { release(p); }
    Ref& operator=(T* n) {
        if (n != 0) {
            n->refcount++;
        }
        release(p);
        p = n;
        return *this;
    }
};

struct Slot {
    Ref<List> list; // 0x0
    s32 pad4[3];    // 0x4
};

struct SceneState {
    u8 pad000[0x380];
    Node* scene;        // 0x380
    s32 nodeCount;      // 0x384
    u8 pad388[0x660 - 0x388];
    Slot slots[4];      // 0x660
    Ref<List> last;     // 0x6A0
};

extern SceneState lbl_1_bss_53298;
extern void* lbl_1_bss_53260;

static inline Node* cast(Node* o, void*& meta) {
    return o != 0 && fn_8005A5AC(o, meta) ? o : 0;
}

extern "C" void fn_1_1D9F04(Node* self) {
    SceneState& state = lbl_1_bss_53298;

    for (s32 i = 0; i < state.nodeCount; i++) {
        Ref<Node> node(cast(self->list1C->items[i], lbl_1_bss_53260));
        if (node.p != 0) {
            fn_1_1DA0E0(node.p);
        }
    }
    state.slots[0].list = 0;
    state.slots[1].list = 0;
    state.slots[2].list = 0;
    state.slots[3].list = 0;
    state.last = 0;
    state.scene = 0;
    fn_80058A30(self);
}

extern "C" void fn_1_1DA0E0(Node* self) {
    List* list = self->list28;
    s32 i;
    s32 n = list->count;
    for (i = 0; i < n; i++) {
        release(list->items[i]);
    }
    n = list->count;
    for (i = 0; i < n; i++) {
        list->items[i] = 0;
    }
    list->count = 0;
}
