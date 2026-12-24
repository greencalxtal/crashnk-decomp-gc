#ifndef REL_SLOT_MGR_H
#define REL_SLOT_MGR_H

// The 8-slot object manager of rel 0x2AA68..0x2D414 and its pointer list.
// Names are local placeholders: only offsets and vtable slots are from retail.

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // +0x2C
};

struct Object {
    u32 unk0;
    void* vtable;           // 0x04
    u8 type;                // 0x08
    u8 pad9[7];
    float pos[3];           // 0x10
    u8 pad1C[0x1C];
    u32 flags;              // 0x38
};

struct Node {
    Node* next;             // 0x00
    Node* prev;             // 0x04
    Object* object;         // 0x08
};

struct List {
    Allocator* allocator;   // 0x00
    Node* nodes;            // 0x04
    Node* head;             // 0x08, sentinel = end
    Node* freeHead;         // 0x0C
    Node* sentinel;         // 0x10
    u32 count;              // 0x14
    u32 capacity;           // 0x18
};

struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B494(List* list);   // begin
extern "C" NodeRef fn_1_2B4A0(List* list);   // end

static inline u8 Test(u8 value) { return value; }

static inline Node* Erase(List* list, Node* node) {
    if (node == fn_1_2B4A0(list).node) {
        return node;
    }
    Node* cur = node;
    node = node->next;
    if (cur == list->head) {
        list->head = node;
    }
    cur->next->prev = cur->prev;
    cur->prev->next = cur->next;
    cur->next = list->freeHead;
    cur->prev = list->freeHead->prev;
    list->freeHead->prev->next = cur;
    list->freeHead->prev = cur;
    list->freeHead = cur;
    list->count--;
    return node;
}

static inline void Remove(List* list, Object* object) {
    Node* node = fn_1_2B494(list).node;
    while (node != fn_1_2B4A0(list).node) {
        if (node->object == object) {
            node = Erase(list, node);
        } else {
            node = node->next;
        }
    }
}

struct Iterator {
    List* list;             // 0x00
    NodeRef cur;            // 0x04
    u32 mask;               // 0x08
    u8 type;                // 0x0C

    Iterator() : list(0), cur(0) {}
    void next() {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Object* object = cur.node->object;
            if (mask == 0xFFFFFFFF || (mask & object->flags) || type == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

struct ListHolder {
    Allocator* allocator;   // 0x00
    List* list;             // 0x04
};

struct Slot {
    u8 used;                // 0x00
    s32 a;                  // 0x04
    s32 b;                  // 0x08
    void* current;          // 0x0C
    Object* object;         // 0x10
    void* fx;               // 0x14
    u32 unk18;
    u32 time;               // 0x1C
};

struct SlotMgr {
    Allocator* allocator;   // 0x00
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    ListHolder* holder;     // 0x18
    Slot slots[8];          // 0x1C
    Allocator* pool;        // 0x11C
    void* unk120;
    void* unk124;
    u32 unk128;
    u32 unk12C;
    u32 unk130;
};

extern "C" Iterator fn_1_2D79C(void* manager, s32 mask, s32 type);
extern "C" void fn_1_2D890(SlotMgr* self, Object* object, s32 index, s32 flag);

#endif
