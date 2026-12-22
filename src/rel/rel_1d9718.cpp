// REL unit .text 0x1D9718..0x1D9E90 (VV rendering: scene attach and the
// registration of every node's children in the global list).
//
// The scene state at lbl_1_bss_53298 holds the scene object (+0x380), its node
// count (+0x384) and five reference-counted lists from +0x660 on. The same
// storage is reached through lbl_1_bss_5361C (+0x384) and lbl_1_bss_53928
// (+0x690) in fn_1_1D9718, as in retail.
// EQUIVALENT, not matching: fn_1_1D9824 (docs/EQUIVALENT.md).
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
    u8 pad20[0xC];
    s32 f2C;        // 0x2C
    s32 f30;        // 0x30
    s32 f34;        // 0x34
};

struct List : Object {
    s32 count;      // 0x08
    s32 pad0C;      // 0x0C
    Node** items;   // 0x10
};

struct Holder60 {
    u8 pad00[0x60];
    void* f60;      // 0x60
};

extern "C" {
u8 fn_8005A5AC(void* object, void* meta);
void fn_80058A2C(void* self, u8 arg);
void fn_800590E4(void* object);
s32 fn_8005BE88(List* list, Node* item);
s32 fn_1_1DA200();
void* fn_1_1D5654(void* pool);
void* fn_8002642C(void* pool);
void* fn_8005C2D4(void* pool);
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
    Ref(void* o) : p((T*) o) {}
    Ref(T* o) : p(o) { if (p != 0) p->refcount++; }
    ~Ref() { release(p); }
    operator T*() const { return p; }
    Ref& operator=(const Ref& o) {
        T* n = o.p;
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
    s32 index6A4;       // 0x6A4
    s32 index6A8;       // 0x6A8
    s32 mode;           // 0x6AC
};

extern SceneState lbl_1_bss_53298;
extern s32 lbl_1_bss_5361C;
extern List* lbl_1_bss_53928;
extern void* lbl_1_bss_53260;
extern void* lbl_1_bss_531D0;
extern void* lbl_1_bss_531CC;
extern Holder60* lbl_1_bss_730;

static inline Node* cast(Node* o, void*& meta) {
    if (o != 0 && fn_8005A5AC(o, meta)) {
        return o;
    }
    return 0;
}

extern "C" void fn_1_1D9718(Node* self) {
    if (lbl_1_bss_53928 != 0 && lbl_1_bss_53928->count <= 0) {
        for (s32 i = 0; i < lbl_1_bss_5361C; i++) {
            Node* node = cast(self->list1C->items[i], lbl_1_bss_53260);
            fn_1_1DA200();
            if (node != 0) {
                fn_1_1DA200();
                for (s32 j = 0; j < node->f34 + node->f30 + node->f2C; j++) {
                    fn_8005BE88(lbl_1_bss_53928, node->list1C->items[j]);
                }
            }
        }
    }
}

// Retail sets `list` (r27) only when `keepCount` is clear and reads it
// uninitialised otherwise; here it is always set.
extern "C" void fn_1_1D9824(Node* self, u8 keepCount) {
    SceneState* state = &lbl_1_bss_53298;
    List* list = self->list1C;

    fn_80058A2C(self, keepCount);
    state->scene = self;
    state->nodeCount = 0;
    if (!keepCount) {
        for (s32 i = 0; i < list->count; i++) {
            Ref<Node> node(cast(self->list1C->items[i], lbl_1_bss_53260));
            if (node != 0) {
                state->nodeCount++;
            }
        }
    }
    for (s32 i = 0; i < list->count; i++) {
        if (cast(self->list1C->items[i], lbl_1_bss_531D0) != 0) {
            state->index6A4 = i;
        }
        if (cast(self->list1C->items[i], lbl_1_bss_531CC) != 0) {
            state->index6A8 = i;
        }
    }

    void* pool = state->mode == 1 ? lbl_1_bss_730->f60 : 0;
    state->slots[0].list = fn_1_1DA200() == 1 ? Ref<List>(fn_1_1D5654(pool)) : Ref<List>(fn_1_1D5654(0));
    state->slots[1].list = fn_1_1DA200() == 1 ? Ref<List>(fn_8002642C(pool)) : Ref<List>(fn_8002642C(0));
    state->slots[2].list = fn_1_1DA200() == 1 ? Ref<List>(fn_8005C2D4(pool)) : Ref<List>(fn_8005C2D4(0));
    state->slots[3].list = fn_1_1DA200() == 1 ? Ref<List>(fn_8005C2D4(pool)) : Ref<List>(fn_8005C2D4(0));
    state->last = fn_1_1DA200() == 1 ? Ref<List>(fn_8005C2D4(pool)) : Ref<List>(fn_8005C2D4(0));
}
