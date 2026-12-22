// REL unit .text 0xC5294..0xC57FC (weapons: item state and bit-stream side).
//
// fn_1_C5294 walks the lbl_1_bss_967C list (mask 8, id 0xFF) while the
// object has a live +0x3C and the lbl_1_bss_1ED2C sub-object's +0xE byte is
// set: for every entry with a +0x40 target whose +0x3C state is 3 or 4, it
// tests the entry position through fn_1_13ACB4(self+0x3C, pos, 15404) and,
// when the +0x70 id differs from the target's +0xDC and the +0xE byte is
// still set, calls self's vtable slot 0x28; then fn_1_C2BB8(self).
// fn_1_C5488 is the stream side: fn_1_C2BC0, three bits of the byte-swapped
// +0x70 and one bit of (+0x74 != 0). fn_1_C5648 sets +0x74 and the +0xC byte.
// fn_1_C5658 handles the +0x70 id against the other object: in mode 6 it
// re-arms lbl_1_bss_1E6F0 (7/8/9 for id 1/2/5), marks +0x74's +0x60 and
// +0x60; otherwise it either registers the id through fn_1_56EEC or, when
// the ids agree, calls fn_1_56F18 under the bss flags.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c5294.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    void* obj;     // 0x08
};

struct Vtbl {
    u8 pad0[0x28];
    void (*fn28)(void* self);  // 0x28
};

struct SelfC {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x0C - 0x08];
    u8 b0C;        // 0x0C
    u8 padD[0x3C - 0x0D];
    u32 f3C;       // 0x3C
    u8 pad40[0x60 - 0x40];
    u8 b60;        // 0x60
    u8 pad61[0x70 - 0x61];
    u32 f70;       // 0x70
    u32 f74;       // 0x74
};

struct BitStream {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Item40 {
    u8 pad0[0xDC];
    s32 fDC;       // 0xDC
};

struct Item {
    u8 pad0[8];
    u8 id;         // 0x08
    u8 pad9[7];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x38 - 0x1C];
    u32 f38;       // 0x38
    s32 f3C;       // 0x3C
    Item40* f40;   // 0x40
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);   // end of list

// Same iterator source as the matched fn_1_57228 (rel_564b4.cpp): the u8 layer
// around the comparisons and the base class are what mwcc needs.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;      // 0x08
    u8 type;       // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Item* object = (Item*)cur.node->obj;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->f38) ||
                filterType == object->id) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

struct Sub1ED2C {
    u8 pad0[0x0A];
    u8 b0A;        // 0x0A
    u8 padB[3];
    u8 b0E;        // 0x0E
};

struct Mgr1ED2C {
    u8 pad0[0x28];
    Sub1ED2C* f28; // 0x28
};

struct Mgr27C0 {
    u8 pad0[0x54];
    s32 f54;       // 0x54
    u8 pad58[0x84 - 0x58];
    u8 b84;        // 0x84
};

struct Other {
    u8 pad0[0xDC];
    s32 fDC;       // 0xDC
};

extern "C" {
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1ED2C;
extern Mgr27C0* lbl_1_bss_27C0;
extern f32 lbl_1_rodata_15404;

Iterator fn_1_2D79C(void* list, s32 mask, s32 id);
void fn_1_C2BB8(void* self);
void fn_1_C2BC0(void* self, void* stream);
u8 fn_1_13ACB4(s32 a, f32* vec, f32 f);
s32 fn_1_7D48C(void* o);
void fn_1_7D838(void* o, s32 v);
u8 fn_1_56EDC(void* o);
void fn_1_56EEC(void* o, s32 id);
void fn_1_56F18(void* o);

// Retail reads the settings block again at every use.
static inline Sub1ED2C* settings() { return ((Mgr1ED2C*)lbl_1_bss_1ED2C)->f28; }

void fn_1_C5294(SelfC* self) {
    if (self->f3C != 0) {
        if (settings()->b0E != 0) {
            Iterator it;
            it = fn_1_2D79C(lbl_1_bss_967C, 8, 0xFF);
            u8 type = it.type;
            u32 mask = it.mask;
            while (!Test(it.cur == fn_1_2B4A0(it.list))) {
                Item* o = (Item*)it.cur.node->obj;
                if (o->f40 != 0 && o->f3C < 5 && o->f3C >= 3) {
                    f32 pos[3];
                    pos[0] = o->x;
                    pos[1] = o->y;
                    pos[2] = o->z;
                    if (fn_1_13ACB4((s32)self->f3C, pos, lbl_1_rodata_15404)) {
                        if (o->f40->fDC != (s32)self->f70) {
                            if (settings()->b0E != 0)
                                self->vt->fn28(self);
                        }
                    }
                }
                it.next(mask, type);
            }
        }
    }
    fn_1_C2BB8(self);
}

static inline void writeBits(BitStream* s, u32 value, u32 n) {
    if (s->bit + n > s->cap)
        return;
    for (u32 i = 0; i < n; i++) {
        u32 d = s->bit + i;
        if ((value >> i) & 1)
            s->data[d >> 3] |= 1 << (d & 7);
        else
            s->data[d >> 3] &= ~(1 << (d & 7));
    }
    s->bit += n;
}

void fn_1_C5488(SelfC* self, BitStream* s) {
    fn_1_C2BC0(self, s);
    u32 v = self->f70;
    u32 swapped = ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) |
                  ((v >> 8) & 0xFF00) | (v >> 24);
    writeBits(s, swapped, 3);
    writeBits(s, self->f74 != 0, 1);
}

void fn_1_C5648(SelfC* self, u32 a2) {
    self->f74 = a2;
    self->b0C = 1;
}

void fn_1_C5658(SelfC* self, Other* other) {
    if (lbl_1_bss_27C0->f54 == 6) {
        if (fn_1_7D48C(lbl_1_bss_1E6F0) == 0xA) {
            switch (self->f70) {
            case 1:
                fn_1_7D838(lbl_1_bss_1E6F0, 7);
                break;
            case 2:
                fn_1_7D838(lbl_1_bss_1E6F0, 8);
                break;
            case 5:
                fn_1_7D838(lbl_1_bss_1E6F0, 9);
                break;
            }
            if (self->f74 != 0) {
                *(u8*)(self->f74 + 0x60) = 1;
                self->f74 = 0;
            }
            self->b60 = 1;
        }
    } else if (self->f70 != (u32)other->fDC) {
        if (self->f74 != 0) {
            if (!fn_1_56EDC(other)) {
                fn_1_56EEC(other, (s32)self->f70);
                *(u8*)(self->f74 + 0x60) = 1;
                self->f74 = 0;
                self->b0C = 1;
            }
        }
    } else {
        if (fn_1_56EDC(other)) {
            Sub1ED2C* sub = ((Mgr1ED2C*)lbl_1_bss_1ED2C)->f28;
            if (lbl_1_bss_27C0->b84 != 0 || sub->b0A == 0 || self->f74 != 0)
                fn_1_56F18(other);
        }
    }
}
}
