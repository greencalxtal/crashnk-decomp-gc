// REL unit .text 0x20BDD4..0x20C344: env map render bracket and its setup.
// fn_1_20BDD4 appends three attributes held in this TU's statics plus
// holder's +0x3C one to the context's per-index state stacks, renders, then
// retires and pops them in reverse. fn_1_20C1FC creates the three statics.
// Names are placeholders: only offsets, slots and call targets are verified.
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned long u32;

struct Node {
    void** vt;     // 0x0
    u32 rc;        // 0x4
    s16 field8;    // 0x8
    s16 fieldA;    // 0xA
};

struct Stack {
    u8 pad00[8];
    s32 count;     // 0x8
    s32 capacity;  // 0xC
    Node** items;  // 0x10
    u8 pad14[8];
    void (*callback)(Node*, u32);  // 0x1C
};

struct Table {
    u8 pad00[0x10];
    Stack** items;  // 0x10
};

struct Context {
    u8 pad00[0x10];
    Table* table;  // 0x10
    u8 pad14[0x1C];
    u32 f30;       // 0x30
    u8 pad34[0x10];
    s32* base;     // 0x44
};

struct Renderer {
    u8 pad00[0x34];
    Context* context;  // 0x34
};

struct Holder {
    u8 pad00[0x3C];
    Node* node;  // 0x3C
};

extern "C" {
void fn_800282F4(void* vec, s32 count, s32 size);
void fn_800590E4(void* object);
void fn_800F7BCC(Context* context, Stack* stack, s32 index);
s32 fn_80100264(Renderer* renderer, Holder* holder);
s32 fn_801362B8(Renderer* renderer, Holder* holder);
void* fn_8004E1C0();
Node* fn_8009ACD8(void* pool);
Node* fn_80089F80(void* pool);
Node* fn_80086BA8(void* pool);
extern u8 lbl_1_data_2EAD8;
extern char lbl_1_bss_5CA40[];  // the three handles sit at +0x334/0x344/0x354
}

#define HANDLE(off) (*(Node**)(lbl_1_bss_5CA40 + off))

static inline void push(Context* c, Node* const& node) {
    s32 index = node->fieldA + c->base[node->field8];
    Stack* s = c->table->items[index];
    s32 n = s->count;
    if (n < s->capacity) {
        s->count = n + 1;
    } else {
        fn_800282F4(s, n + 1, 4);
    }
    s->items[n] = node;
    fn_800F7BCC(c, s, index);
}

static inline void pop(Context* c, Node* node) {
    s32 index = node->fieldA + c->base[node->field8];
    Stack* s = c->table->items[index];
    Node* last = s->items[s->count - 1];
    if (s->callback != 0) s->callback(last, c->f30);
    s->count--;
    fn_800F7BCC(c, s, index);
}

extern "C" s32 fn_1_20BDD4(Renderer* renderer, Holder* holder) {
    Node* node = holder->node;
    if (lbl_1_data_2EAD8 != 0) return fn_80100264(renderer, holder);
    Context* c = renderer->context;
    push(c, HANDLE(0x334));
    push(c, HANDLE(0x344));
    push(c, HANDLE(0x354));
    push(c, node);
    s32 result = fn_801362B8(renderer, holder);
    pop(c, node);
    pop(c, HANDLE(0x344));
    pop(c, HANDLE(0x354));
    pop(c, HANDLE(0x334));
    return result;
}

static inline void release(Node* o) {
    if (o != 0) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void call1(Node* o, s32 slot, s32 arg) {
    ((void (*)(Node*, s32))o->vt[slot / 4])(o, arg);
}

extern "C" void fn_1_20C1FC() {
    void* pool = fn_8004E1C0();
    release(HANDLE(0x334));
    HANDLE(0x334) = fn_8009ACD8(pool);
    call1(HANDLE(0x334), 0x74, 1);
    call1(HANDLE(0x334), 0x58, 0);
    pool = fn_8004E1C0();
    release(HANDLE(0x344));
    HANDLE(0x344) = fn_80089F80(pool);
    call1(HANDLE(0x344), 0x74, 0);
    pool = fn_8004E1C0();
    release(HANDLE(0x354));
    HANDLE(0x354) = fn_80086BA8(pool);
    call1(HANDLE(0x354), 0x74, 0);
}
