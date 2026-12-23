// main_rel unit .text 0x1B06CC-0x1B0D50
// Menu condition evaluator (fn_1_1B06CC) and a button-widget loader
// (fn_1_1B0C40). Names are placeholders; offsets and call targets are retail.

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8D78(u32 size);
void* fn_1_1B8E40(u32 size);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void fn_1_1A03F0(void* self, void* stream);
void* fn_1_1BA1BC(void* stream);
int memcmp(const void* a, const void* b, unsigned long n);
void* memcpy(void*, const void*, unsigned long);
extern char lbl_1_data_24D90[];  // stack vtable
extern char lbl_1_data_24D9C[];  // stack base vtable
}

// Fixed-capacity byte stack; the pool id selects the allocator.
struct ByteStack {
    s32 cap;
    u8* data;
    void* vtable;
    s32 pool;
    s32 top;

    ByteStack(s32 n) : cap(n), vtable(lbl_1_data_24D9C), pool(2) {
        switch (pool) {
            case 0: data = (u8*)fn_1_1B8D78(n); break;
            case 1: data = (u8*)fn_1_1B8D58(n); break;
            case 2: data = (u8*)fn_1_1B8E40(n); break;
        }
        vtable = lbl_1_data_24D90;
        top = -1;
    }
    ~ByteStack() {
        vtable = lbl_1_data_24D90;
        vtable = lbl_1_data_24D9C;
        if (data != 0) {
            switch (pool) {
                case 0: fn_1_1B8DCC(data); break;
                case 1: fn_1_1B8E20(data); break;
                case 2: fn_1_1B8EB8(data); break;
            }
            data = 0;
        }
        cap = 0;
    }
    void push(u8 v) {
        if (top >= -1 && top < cap - 1) {
            top++;
            data[top] = v;
        }
    }
    bool pop(u8& out) {
        if (top >= 0 && top < cap) {
            out = data[top];
            top--;
            return true;
        }
        return false;
    }
};

struct EnvEntry {
    s32 key;
    s32 value;
    u8 valid;
};

struct Env {
    s32 unk0;
    EnvEntry* entries;
    s32 unk8;
    s32 unkC;
    s32 count;
};

struct Compare {
    s32 op;    // 0: equal, 1: not equal
    s32 mode;  // 0: two variables, 1: variable against constant
    s32 key;
    s32 other;  // second key (mode 0) or constant (mode 1)
};

struct Node {
    s32 type;  // 0: comparison, 1: and/or
    union {
        Compare cmp;
        s32 logicOp;  // 0: and, 1: or
    };
};

struct Condition {
    s32 unk0;
    Node* nodes;
    s32 unk8;
    s32 unkC;
    s32 count;
};

#pragma always_inline on

// Visits the environment entries for one comparison node.
struct Matcher {
    const Compare* c;
    u8* result;
    s32 first;
    u8 haveFirst;

    // true stops the walk
    bool visit(const EnvEntry* e) {
        switch (c->mode) {
            case 1:
                if (c->key == e->key) {
                    if (e->valid) {
                        haveFirst = 1;
                        switch (c->op) {
                            case 0: *result = c->other == e->value; break;
                            case 1: *result = c->other != e->value; break;
                        }
                    } else {
                        *result = 0;
                    }
                    return true;
                }
                break;
            case 0:
                if (c->key == e->key || c->other == e->key) {
                    if (!e->valid) {
                        *result = 0;
                        return true;
                    }
                    if (haveFirst) {
                        switch (c->op) {
                            case 0: *result = e->value == first; break;
                            case 1: *result = e->value != first; break;
                        }
                        return true;
                    }
                    haveFirst = 1;
                    first = e->value;
                }
                break;
        }
        return false;
    }
};

struct Evaluator {
    Env* env;
    ByteStack* stack;
    // Retail keeps these in callee-saved registers that are never initialised:
    // a pop from an empty stack reuses the previous value (or garbage).
    u8 a;
    u8 b;

    bool visit(const Node* n) {
        switch (n->type) {
            case 1: {
                stack->pop(a);
                stack->pop(b);
                u8 r = 0;
                switch (n->logicOp) {
                    case 0: if (b && a) r = 1; break;
                    case 1: if (b || a) r = 1; break;
                }
                stack->push(r);
                break;
            }
            case 0: {
                u8 result = 0;
                Matcher m;
                m.c = &n->cmp;
                m.result = &result;
                m.haveFirst = 0;
                m.first = 0;
                for (s32 i = 0; i < env->count; i++) {
                    if (m.visit(&env->entries[i]) == true) break;
                }
                if (m.haveFirst) stack->push(result);
                break;
            }
        }
        return false;
    }
};

extern "C" u8 fn_1_1B06CC(Condition* self, Env* env) {
    ByteStack stack(0x20);
    Evaluator ev;
    ev.env = env;
    ev.stack = &stack;
    ev.a = 0;
    ev.b = 0;
    for (s32 i = 0; i < self->count; i++) {
        if (ev.visit(&self->nodes[i]) == true) break;
    }
    u8 result;
    if (!stack.pop(result)) return 0;
    return result;
}

extern "C" bool fn_1_1B0C08(void* self, const void* a, const void* b) {
    return memcmp(a, b, 1) == 0;
}

struct Stream {
    u8 pad[0xC];
    u8* cur;
};

struct Widget {
    u8 pad0[0x1C];
    s32 hasValue;  // 0x1C
    s32 value;     // 0x20
    u8 rectA[0x10];
    u8 rectB[0x10];
    void* name;  // 0x44
    bool flag;   // 0x48
};

static inline void readBytes(Stream* s, void* dst, u32 n) {
    memcpy(dst, s->cur, n);
    s->cur += n;
}

extern "C" void fn_1_1B0C40(Widget* self, Stream* s) {
    s32 flag;
    fn_1_1A03F0(self, s);
    self->name = fn_1_1BA1BC(s);
    readBytes(s, self->rectA, 0x10);
    readBytes(s, self->rectB, 0x10);
    readBytes(s, &self->hasValue, 4);
    if (self->hasValue != 0) {
        readBytes(s, &self->value, 4);
    } else {
        readBytes(s, &self->value, 4);
    }
    readBytes(s, &flag, 4);
    self->flag = flag == 1;
}
