// main_rel unit .text 0x16AFB0-0x16BA30: join-request and announce packets of
// the VV event system. Names are local placeholders: only offsets, vtable
// slots and call targets are verified from retail.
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

struct Address;
extern "C" void fn_1_1789D0(Address* addr);

struct Address {
    u32 host;  // 0x00
    u16 port;  // 0x04

    Address() { fn_1_1789D0(this); }
};

struct Stream {
    Allocator* a;  // 0x00
    u8* buf;       // 0x04
    u32 capacity;  // 0x08, in bits
    u32 unkC;      // 0x0C
    u32 pos;       // 0x10, in bits
};

struct Message {
    Allocator* a;     // 0x00
    Address addr;     // 0x04
    u32 unkC;         // 0x0C
    Stream* stream;   // 0x10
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

// Object at self+0x0C: vtable at +0, method in slot 0x0C.
struct Notify {
    virtual void v08();
    virtual void notify();  // 0x0C
};

extern "C" {
extern char lbl_1_bss_49064[];
extern char lbl_1_bss_490A8[];

void* memset(void* dst, int value, unsigned long n);
void fn_1_169A54(void** out, void* owner);
void fn_1_169A60(void** out, void* owner);
void* fn_1_16FEA0(void* mem, Allocator* a, Address* addr, void* ev, u32 bits, int n, u32 arg);
void fn_1_170B24(void* a, void* b, u8 c, int d);
void fn_1_16BA30(void* p, int a);
u32 fn_1_17789C(void* queue, u32 host, void* key);
void fn_1_1778AC(void* queue, Stream* s);
void fn_1_16B130(char* self, Message* msg);
void fn_1_16B2A4(char* self);
void fn_1_16B4CC(Stream* s);
}

// Append the low 8 bits of `value` at the current bit position.
static inline void writeByte(Stream* s, u8 value) {
    u32 pos = s->pos;
    if (pos + 8 <= s->capacity) {
        for (u32 src = 0, left = 8; left != 0;) {
            u32 shift = pos & 7;
            u32 n = left < 8 - src ? left : 8 - src;
            if (n > 8 - shift) {
                n = 8 - shift;
            }
            u32 mask = (1 << n) - 1;
            u8* p = &s->buf[pos >> 3];
            *p = (u8)((*p & ~(mask << shift)) | (((value >> src) & mask) << shift));
            src += n;
            pos += n;
            left -= n;
        }
        s->pos += 8;
    }
}

extern "C" void fn_1_16AFB0(char* self) {
    Allocator* a = *(Allocator**)self;
    char* g = *(char**)lbl_1_bss_49064;
    char* info = *(char**)(g + 0x0C);

    Message* msg = (Message*)a->alloc(sizeof(Message));
    if (msg != 0) {
        msg->a = a;
        fn_1_1789D0(&msg->addr);
        Stream* s = (Stream*)a->alloc(sizeof(Stream));
        if (s != 0) {
            s->a = a;
            s->capacity = 0x200;
            s->buf = (u8*)a->alloc(0x40);
            u32 bits = s->capacity;
            if (bits & 7) {
                bits += 8 - (bits & 7);
            }
            memset(s->buf, 0, bits >> 3);
            s->unkC = 0;
            s->pos = 0;
        }
        msg->stream = s;
    }
    msg->addr = *(Address*)lbl_1_bss_490A8;
    msg->unkC = *(u32*)(*(char**)(info + 0x4C) + 4);
    fn_1_16B130(self, msg);

    // Retail frees through null pointers when an allocation failed.
    if (msg != 0) {
        Stream* s = msg->stream;
        if (s != 0) {
            s->a->free(s->buf);
        }
        s->a->free(s);
    }
    msg->a->free(msg);
}

extern "C" void fn_1_16B130(char* self, Message* msg) {
    if (*(int*)(self + 0x04) == 0) {
        return;
    }
    fn_1_16BA30(self, 3);
    Address addr;
    addr.host = fn_1_17789C(*(void**)(self + 0x3C), msg->addr.host, &msg->unkC);
    if (addr.host == 0xFFFFFFFF) {
        *(int*)(self + 0x04) = 0;
        return;
    }

    Allocator* a = *(Allocator**)self;
    char* cfg = *(char**)(self + 0x2C);
    u32 size = *(u32*)(self + 0x18) << 3;
    u32 arg = *(u32*)(cfg + 0x18);
    void* ev = *(void**)(self + 0x14);
    void* obj = a->alloc(0xB4);
    if (obj != 0) {
        obj = fn_1_16FEA0(obj, a, &addr, ev, size, 4, arg);
    }

    List* l = (*(ListOwner**)(self + 0x10))->list;
    Node* n = l->freeNode;
    l->freeNode = n->next;
    l->freeNode->prev = n->prev;
    l->freeNode->prev->next = l->freeNode;
    n->data = obj;
    n->next = l->head;
    n->prev = l->head->prev;
    l->head->prev->next = n;
    l->head->prev = n;
    l->head = n;
    l->count++;

    (*(Notify**)(self + 0x0C))->notify();
    fn_1_16B2A4(self);
    *(u32*)(self + 0x20) = *(u32*)(*(char**)lbl_1_bss_49064 + 0x9E8);
    *(int*)(self + 0x04) = 2;
}

extern "C" void fn_1_16B2A4(char* self) {
    ListOwner* owner = *(ListOwner**)(self + 0x10);
    // The owner's +0x04 is the list, and its +0x08 caches the head.
    char* lst = (char*)owner;
    void* head;
    fn_1_169A60(&head, *(void**)(lst + 4));
    *(void**)(lst + 8) = head;
    void* end;
    fn_1_169A54(&end, *(void**)(lst + 4));
    void* ev;
    if (*(void**)(lst + 8) == end) {
        ev = 0;
    } else {
        ev = (*(Node**)(lst + 8))->data;
    }
    if (ev == 0) {
        return;
    }

    Stream* s = *(Stream**)(*(char**)lbl_1_bss_49064 + 0x18);
    fn_1_16B4CC(s);
    writeByte(s, 1);
    fn_1_1778AC(*(void**)(self + 0x3C), s);
    u32 pos = s->pos;
    if (pos & 7) {
        u32 aligned = pos + (8 - (pos & 7));
        if (aligned <= s->capacity) {
            s->pos = aligned;
        }
    }
    fn_1_170B24(ev, s, 0, 0);
}

// Rewind the stream and write the packet header.
extern "C" void fn_1_16B4CC(Stream* s) {
    s->pos = 0;
    s->unkC = 0;
    writeByte(s, 0);
    writeByte(s, 0);
    writeByte(s, 0);
    writeByte(s, 1);
    if (s->pos + 0x30 <= s->capacity) {
        s->pos += 0x30;
    }
}
