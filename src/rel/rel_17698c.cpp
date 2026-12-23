// REL unit .text 0x17698C..0x176BFC:
//   fn_1_17698C initializes a node pool in the wrapper at arg0 (owner
//     at +0, pool at +4): allocates the pool (0x1C) and a buffer of
//     (count+2) 0xC-byte nodes through the owner's slot 0x1C, links
//     them into a circular list headed by node 0 with a sentinel
//     past the last node (sentinel->next and node1->prev point at
//     each other), and sets the free-list head at +0xC to node 1.
//   fn_1_176AC8 tears the pool down: walks the list from pool+8
//     unlinking each node into the free list at +0xC (decrementing
//     the count at +0x14) until the current node equals pool+0x10,
//     frees the buffer and the pool through slot 0x2C, and calls
//     fn_80006E00(arg0) when its short flag argument is positive.
//
// EQUIVALENT: same calls and list stores; GC/2.7 register choices
// differ in the list walks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Owner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* slot1C(unsigned int size);   // +0x1C
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void slot2C(void* ptr);            // +0x2C
};

struct Node {
    Node* next;       // +0x00
    Node* prev;       // +0x04
    u8 data[4];       // +0x08
};

struct Pool {
    Owner* owner;     // +0x00
    Node* buf;        // +0x04
    Node* head;       // +0x08
    Node* freeHead;   // +0x0C
    Node* tail;       // +0x10
    s32 count;        // +0x14
    s32 capacity;     // +0x18 (starts at 2)
};

struct Obj {
    Owner* owner;     // +0x00
    Pool* pool;       // +0x04
};

extern "C" void fn_1_176BFC(Node** out, Pool* pool);
extern "C" void fn_1_176C08(Node** out, Pool* pool);
extern "C" void fn_80006E00(Obj* obj);

extern "C" Obj* fn_1_17698C(Obj* obj, Owner* owner) {
    obj->owner = owner;
    Pool* pool = (Pool*)owner->slot1C(0x1C);
    if (pool != 0) {
        pool->owner = owner;
        pool->capacity = 2;
        pool->count = 0;
        pool->buf = (Node*)owner->slot1C((pool->capacity + 2) * 0xC);
        pool->tail = pool->buf;
        Node* first = pool->tail;
        first->next = first;
        first->prev = first;
        pool->head = pool->tail;
        s32 i = 1;
        s32 offset = 0xC;
        while (i < pool->capacity + 2) {
            i++;
            Node* node = (Node*)((char*)pool->buf + offset);
            node->next = node + 1;
            offset += 0xC;
            node->prev = node - 1;
        }
        Node* sentinel = (Node*)((char*)pool->buf + pool->capacity * 0xC + 0xC);
        ((Node*)((char*)pool->buf + 0xC))->prev = sentinel;
        sentinel->next = (Node*)((char*)pool->buf + 0xC);
        pool->freeHead = (Node*)((char*)pool->buf + 0xC);
    }
    obj->pool = pool;
    return obj;
}

extern "C" Obj* fn_1_176AC8(Obj* obj, short flag) {
    if (obj != 0) {
        Pool* pool = obj->pool;
        if (pool != 0) {
            Node* var;
            fn_1_176C08(&var, pool);
            for (;;) {
                Node* sp10;
                fn_1_176BFC(&sp10, pool);
                if (var == sp10) {
                    break;
                }
                Node* sp8;
                fn_1_176BFC(&sp8, pool);
                if (var != sp8) {
                    Node* node = var;
                    var = var->next;
                    if (node == pool->head) {
                        pool->head = var;
                    }
                    node->next->prev = node->prev;
                    node->prev->next = node->next;
                    node->next = pool->freeHead;
                    node->prev = pool->freeHead->prev;
                    pool->freeHead->prev->next = node;
                    pool->freeHead->prev = node;
                    pool->freeHead = node;
                    pool->count--;
                }
            }
            pool->owner->slot2C(pool->buf);
        }
        pool->owner->slot2C(pool);
        if (flag > 0) {
            fn_80006E00(obj);
        }
    }
    return obj;
}
