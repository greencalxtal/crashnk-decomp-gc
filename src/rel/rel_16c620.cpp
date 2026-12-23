// REL unit .text 0x16C620..0x16C880 (three functions).
//
// fn_1_16C620: state-2 -> 3 transition. Calls fn_1_177B28 on the source
// pointer at +0x3C, copies 0x80 bytes from (source + 0x20) into the record
// reached through holder+0x14 -> +4 (record +8) and sets the record's
// +0x88 flag (1 when the source pointer is non-null, 0 otherwise), then
// stores state 3 and calls fn_1_171950 with the event and the flag at +0x28.
//
// fn_1_16C6B0: delta pump over an intrusive list at +0x2C. When the global
// context word at lbl_1_bss_49064+0x9EC differs from the cached value at
// +0x24, it updates the cache and calls vtable slot +0x14 of every node
// payload (node+8, payload vptr at +4) with the delta.
//
// fn_1_16C764: flush of the object array at +0x30 (count +0x34). Per element
// it calls vtable slots +0x10 (with the owner's arg) and +0x18; the result
// picks which stream (the element table entry chosen by the arg's flags at
// +0x82, or the global stream at +0x18) goes to fn_1_16C880. Then it calls
// slot +0x24 of the owner (vptr at +0) and clears the count.
//
// Only offsets, call targets and vtable slots are verified from retail;
// the names are local placeholders.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void fn_1_177B28(void* box, void* reader);
void fn_1_171950(void* event, u8 flag);
void fn_1_16AFA4(void** out, void* list);
void fn_1_16AF98(void** out, void* list);
void fn_1_16C880(void* self, void* obj, void* stream);
void* memcpy(void* dst, const void* src, u32 n);
}

struct Global {
    u8 pad00[0x18];
    void* f18;  // 0x18: stream handed to fn_1_16C880
    u8 pad1C[0x9EC - 0x1C];
    s32 f9EC;   // 0x9EC: context word
};

extern Global* lbl_1_bss_49064;

// ---- fn_1_16C620 ----

struct Holder620 {
    u8 pad00[4];
    u8* rec;  // 0x04
};

struct Self620 {
    u8 pad00[4];
    s32 state;        // 0x04
    u8 pad08[0x14 - 0x08];
    Holder620* holder;  // 0x14
    u8 pad18[0x28 - 0x18];
    u8 flag28;        // 0x28
    u8 pad29[0x3C - 0x29];
    u8* src;          // 0x3C
};

extern "C" void fn_1_16C620(void* selfp, void* reader, void* event) {
    Self620* self = (Self620*)selfp;
    fn_1_177B28(self->src, reader);
    if (self->state == 2) {
        u8* p = self->src + 0x20;
        u8* rec = self->holder->rec;
        if (p != 0) {
            memcpy(rec + 8, p, 0x80);
            rec[0x88] = 1;
        } else {
            rec[0x88] = 0;
        }
        self->state = 3;
        fn_1_171950(event, self->flag28);
    }
}

// ---- fn_1_16C6B0 ----

struct Obj6B0 {
    u8 pad00[4];
    void** vt;  // 0x04
};

struct Node6B0 {
    Node6B0* next;  // 0x00
    u8 pad04[4];
    Obj6B0* payload;  // 0x08
};

struct Self6B0 {
    u8 pad00[0x24];
    s32 f24;      // 0x24: cached context word
    u8 pad28[4];
    void* f2C;    // 0x2C: list head
};

static __inline Node6B0* listBegin(void* list) {
    Node6B0* it;
    fn_1_16AFA4((void**)&it, list);
    return it;
}

static __inline Node6B0* listEnd(void* list) {
    Node6B0* it;
    fn_1_16AF98((void**)&it, list);
    return it;
}

// The cursor is passed by address, as retail keeps it in the frame.
static __inline void listAdvance(Node6B0** cur) {
    *cur = (*cur)->next;
}

extern "C" void fn_1_16C6B0(void* selfp) {
    Self6B0* self = (Self6B0*)selfp;
    s32 ctx = lbl_1_bss_49064->f9EC;
    s32 delta = ctx - self->f24;
    if (delta != 0) {
        self->f24 = ctx;
        Node6B0* cur = listBegin(self->f2C);
        while (cur != listEnd(self->f2C)) {
            Obj6B0* payload = cur->payload;
            ((void (*)(void*, s32))payload->vt[5])(payload, delta);
            listAdvance(&cur);
        }
    }
}

// ---- fn_1_16C764 ----

struct Obj764 {  // the argument object (r4)
    u8 pad00[0x40];
    void* table[16];  // 0x40..0x7F
    u8 pad80[2];
    u16 f82;          // 0x82: index selector (low 4 bits)
};

struct Elem764 {  // array element, vptr at +4
    u8 pad00[4];
    void** vt;  // 0x04
};

struct Self764 {
    u8 pad00[0x0C];
    void* f0C;      // 0x0C: owner object, vptr at +0
    u8 pad10[0x30 - 0x10];
    Elem764** f30;  // 0x30: element array
    u32 f34;        // 0x34: element count
};

// Element i of the array, re-read at every use (the calls clobber registers).
static __inline Elem764* elemAt(Self764* self, u32 i) {
    return self->f30[i];
}

extern "C" void fn_1_16C764(void* selfp, void* objp) {
    Self764* self = (Self764*)selfp;
    Obj764* arg = (Obj764*)objp;
    // Table pick: low 4 bits of f82 as a word index, written as the bit
    // shuffle the retail code uses (same value as f82 & 0xF).
    u32 flags = arg->f82;
    u32 sign = flags >> 31;
    u32 t = (flags << 28) - sign;
    u32 idx = ((t << 4) | (t >> 28)) + sign;
    void* r26 = arg->table[idx];
    void* r31 = lbl_1_bss_49064->f18;
    for (u32 i = 0; i < self->f34; i++) {
        if (((u8 (*)(void*, void*))elemAt(self, i)->vt[4])(elemAt(self, i), arg) != 0) {
            if (((u8 (*)(void*))elemAt(self, i)->vt[6])(elemAt(self, i)) != 0) {
                fn_1_16C880(self, elemAt(self, i), r26);
            } else {
                fn_1_16C880(self, elemAt(self, i), r31);
            }
        }
        void** owner_vt = *(void***)self->f0C;
        ((void (*)(void*, void*))owner_vt[9])(self->f0C, elemAt(self, i));
    }
    self->f34 = 0;
}
