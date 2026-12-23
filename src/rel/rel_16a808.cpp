// main_rel unit .text 0x16A808-0x16AD88: constructor and destructor of VV
// event objects. Names are local placeholders: only offsets, vtable slots and
// call targets are verified from retail.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);  // 0x2C
};

struct Buffer {
    Allocator* a;
    void* data;
    u32 size;
};

struct Ring {
    Allocator* a;
    Buffer* buf;
    u32 unk8;
    u32 unkC;
};

struct Holder {
    Allocator* a;
    Ring* ring;
};

struct Desc {
    u32 w0;
    u32 w1;
    u32 w2;
    float f3;
    u32 w4;
    float f5;
};

struct Node {
    Node* next;  // 0x00
    Node* prev;  // 0x04
    void* data;  // 0x08
};

struct List {
    Allocator* a;    // 0x00
    void* nodes;     // 0x04
    Node* head;      // 0x08
    Node* freeNode;  // 0x0C
    u32 unk10;
    u32 count;  // 0x14
};

struct ListOwner {
    Allocator* a;
    List* list;
};

struct Owner {
    Allocator* a;      // 0x00
    char pad04[0x0C];  // 0x04
    ListOwner* owner;  // 0x10
    void* ev;          // 0x14
    char pad18[0x14];  // 0x18
    List* list;        // 0x2C
    void* extra;       // 0x30
    char pad34[8];     // 0x34
    Allocator** obj3C;  // 0x3C
};

struct Global {
    char pad0[4];
    Owner* current;  // 0x04
    char pad8[8];
    void* ev;  // 0x10
};

extern "C" {
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];
extern char lbl_1_data_AAC0[];
extern const float lbl_1_rodata_169E0;
extern Global* lbl_1_bss_49064;

void* memset(void* dst, int value, unsigned long n);
void fn_80006E00(void* p);
void fn_1_169A54(void** out, void* owner);
void fn_1_169A60(void** out, void* owner);
void fn_1_16AF98(void** out, void* list);
void fn_1_16AFA4(void** out, void* list);
void fn_1_16AD88(void* p);
void fn_1_16BA30(void* p, int a);
void fn_1_16CD24(void* p);
void fn_1_17771C(void* p, int flags);
}

static inline Buffer* newBuffer(Allocator* a, u32 size) {
    Buffer* b = (Buffer*)a->alloc(sizeof(Buffer));
    if (b != 0) {
        b->a = a;
        b->size = size;
        b->data = a->alloc(size);
        memset(b->data, 0, b->size);
    }
    return b;
}

static inline Ring* newRing(Allocator* a) {
    Ring* r = (Ring*)a->alloc(sizeof(Ring));
    if (r != 0) {
        r->a = a;
        r->unk8 = 0;
        r->unkC = 0;
        r->buf = newBuffer(a, 0x2BC0);
    }
    return r;
}

static inline Holder* newHolder(Allocator* a) {
    Holder* h = (Holder*)a->alloc(sizeof(Holder));
    if (h != 0) {
        h->a = a;
        h->ring = newRing(a);
    }
    return h;
}

extern "C" void* fn_1_16A808(char* self, void* a, void* b, const Desc* desc, Allocator* alloc) {
    *(void**)(self + 0x00) = a;
    *(void**)(self + 0x04) = b;
    *(Desc*)(self + 0x08) = *desc;
    *(void**)(self + 0x24) = lbl_1_data_C10;
    *(void**)(self + 0x24) = lbl_1_data_BE0;
    *(void**)(self + 0x24) = lbl_1_data_AAC0;
    *(int*)(self + 0x28) = 1;
    *(int*)(self + 0x2C) = 1;
    *(u8*)(self + 0x30) = 0;
    *(Allocator**)(self + 0x38) = alloc;

    bool used = false;
    if (desc->w0 != 0 || desc->w1 != 0 || desc->w2 != 0xFFFFFFFF ||
        desc->f3 != lbl_1_rodata_169E0 || desc->f5 != lbl_1_rodata_169E0) {
        used = true;
    }
    *(u8*)(self + 0x20) = used;
    if (*(u8*)(self + 0x20) != 0) {
        *(Holder**)(self + 0x3C) = newHolder(alloc);
        *(Holder**)(self + 0x40) = newHolder(alloc);
        *(void**)(self + 0x44) = alloc->alloc(0x578);
    }
    return self;
}

// Unlink a node and put it back on the list's free chain.
static inline void release(List* l, Node* n) {
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = l->freeNode;
    n->prev = l->freeNode->prev;
    l->freeNode->prev->next = n;
    l->freeNode->prev = n;
    l->freeNode = n;
    l->count--;
}

extern "C" Owner* fn_1_16AAA8(Owner* self, short flags) {
    if (self != 0) {
        fn_1_16CD24(self);
        fn_1_16BA30(self, 3);
        self->a->free(self->extra);

        // Retail frees through the list pointer even when it is null.
        List* list = self->list;
        if (list != 0) {
            Node* it;
            fn_1_16AFA4((void**)&it, list);
            for (;;) {
                Node* end;
                fn_1_16AF98((void**)&end, list);
                if (it == end) {
                    break;
                }
                Node* check;
                fn_1_16AF98((void**)&check, list);
                if (it == check) {
                    continue;
                }
                Node* n = it;
                it = it->next;
                if (n == list->head) {
                    list->head = it;
                }
                release(list, n);
            }
            list->a->free(list->nodes);
        }
        list->a->free(list);

        fn_1_16AD88(self->ev);

        ListOwner* owner = self->owner;
        if (owner != 0) {
            List* l = owner->list;
            if (l != 0) {
                Node* first;
                fn_1_169A60((void**)&first, l);
                Node* it = first;
                for (;;) {
                    Node* end;
                    fn_1_169A54((void**)&end, l);
                    if (it == end) {
                        break;
                    }
                    Node* check;
                    fn_1_169A54((void**)&check, l);
                    if (it == check) {
                        continue;
                    }
                    Node* n = it;
                    bool isHead = n == l->head;
                    it = n->next;
                    if (isHead) {
                        l->head = it;
                    }
                    release(l, n);
                }
                l->a->free(l->nodes);
            }
            l->a->free(l);
        }
        owner->a->free(owner);

        Allocator** obj = self->obj3C;
        fn_1_17771C(obj, -1);
        (*obj)->free(obj);

        Global* g = lbl_1_bss_49064;
        if (g->current == self) {
            g->current = 0;
        }
        if (g->ev == self->ev) {
            g->ev = 0;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
