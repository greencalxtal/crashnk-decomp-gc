// REL unit .text 0x174FC0..0x175124.
//
// Matching. fn_1_174FC0 clears the "touched" flag of every entity; fn_1_17502C
// writes the pending messages one client wants, the reliable ones to the
// client's current slot and the others to the shared stream.
// Names are local placeholders: only offsets, call targets and the field layout
// are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Node {
    Node* next;  // 0x00
    Node* prev;  // 0x04
    struct Entity* data;  // 0x08
};

struct Entity {
    u8 pad00[0x0C];
    u8 touched;  // 0x0C
};

struct Iter {
    Node* node;

    Iter(Node* n) : node(n) {}
    ~Iter() {}
};

struct List;
struct BitStream;

struct Global {
    u8 pad00[0x18];
    BitStream* out;  // 0x18
};

struct Message {
    u32 f00;
    virtual void v08();
    virtual void v0C();
    virtual u8 wants(struct Client* c);  // 0x10
    virtual void v14();
    virtual u8 reliable();  // 0x18
};

struct Client {
    u8 pad00[0x40];
    BitStream* slots[16];  // 0x40
    u8 pad80[2];
    u16 sequence;          // 0x82
};

struct Server {
    u8 pad00[0x30];
    List* entities;     // 0x30
    u8 pad34[0xC];
    Message** messages;  // 0x40
    u32 messageCount;    // 0x44
};

extern "C" {
extern Global* lbl_1_bss_49064;

Iter fn_1_169C58(List* list);
Iter fn_1_169C4C(List* list);
void fn_1_175124(Server* self, Message* m, BitStream* s);
}

extern "C" void fn_1_174FC0(Server* self) {
    for (Node* n = fn_1_169C58(self->entities).node; n != fn_1_169C4C(self->entities).node;
         n = n->next) {
        n->data->touched = 0;
    }
}

extern "C" void fn_1_17502C(Server* self, Client* c) {
    BitStream* out = lbl_1_bss_49064->out;
    BitStream* slot = c->slots[c->sequence % 16];
    for (u32 i = 0; i < self->messageCount; i++) {
        if (self->messages[i]->wants(c)) {
            if (self->messages[i]->reliable()) {
                fn_1_175124(self, self->messages[i], slot);
            } else {
                fn_1_175124(self, self->messages[i], out);
            }
        }
    }
}
