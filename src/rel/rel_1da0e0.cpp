// REL unit .text 0x1DA0E0..0x1DA18C (VV rendering: empty a node's +0x28 list).
//
// Releases every element, then clears the array and the count. It is a unit of
// its own because retail calls it out of line from fn_1_1D9F04.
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
    u8 pad08[0x20];
    List* list28;   // 0x28
};

struct List : Object {
    s32 count;      // 0x08
    s32 pad0C;      // 0x0C
    Node** items;   // 0x10
};

extern "C" {
void fn_800590E4(void* object);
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

static inline void releaseItems(List* list) {
    s32 n = list->count;
    for (s32 i = 0; i < n; i++) {
        release(list->items[i]);
    }
}

static inline void clearItems(List* list) {
    s32 n = list->count;
    for (s32 i = 0; i < n; i++) {
        list->items[i] = 0;
    }
    list->count = 0;
}

extern "C" void fn_1_1DA0E0(Node* self) {
    List* list = self->list28;
    releaseItems(list);
    clearItems(list);
}
