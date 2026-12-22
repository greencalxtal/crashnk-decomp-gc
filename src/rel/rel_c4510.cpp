// REL unit .text 0xC4510..0xC49DC (weapons: item update and id matching).
//
// fn_1_C4510 writes three bits of the byte-swapped +0x100 id to the stream
// after fn_1_C2BC0. fn_1_C4660 walks the lbl_1_bss_967C list (mask 8, id
// 0xFF) while +0x3C is live and either lbl_1_bss_1ED2C byte (+0xE or +0xF)
// is set: for entries with a +0x40 target in state 3 or 4 whose position
// passes fn_1_13ACB4(self+0x3C, pos, 153F4), it calls self's vtable 0x28
// when the id at +0x100 equals the target's +0xDC and +0xF is set, or when
// it differs and +0xE is set; then fn_1_C3B54. fn_1_C4894 probes
// lbl_1_bss_36DB4 for the id and returns 153F8 (marking self+0x10) or 153F0.
// fn_1_C48FC does the same match for a peer object under the +0x78 / peer
// +0x90/+0x94/+0xA0 gates, setting +0x60 and re-registering through
// fn_1_DA6D4 or fn_1_56EEC.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c4510.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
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

struct BitStream {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Self {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x3C - 0x08];
    u32 f3C;       // 0x3C
    u8 pad40[0x60 - 0x40];
    u8 b60;        // 0x60
    u8 pad61[0x70 - 0x61];
    void* f70;     // 0x70
    u8 pad74[4];
    f32 f78;       // 0x78
    u8 pad7C[0x100 - 0x7C];
    u32 f100;      // 0x100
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

struct Peer {
    u8 pad0[0x90];
    s32 f90;       // 0x90
    s32 f94;       // 0x94
    u8 pad98[0xA0 - 0x98];
    s32 fA0;       // 0xA0
    u8 padA4[0xDC - 0xA4];
    s32 fDC;       // 0xDC
};

struct Sub {
    u8 pad0[0x0E];
    u8 b0E;        // 0x0E
    u8 b0F;        // 0x0F
};

struct Mgr1ED2C {
    u8 pad0[0x28];
    Sub* f28;      // 0x28
};

extern "C" {
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_36DB4;
extern f32 lbl_1_rodata_153F0;
extern f32 lbl_1_rodata_153F4;
extern f32 lbl_1_rodata_153F8;

void fn_1_C2BC0(void* self, void* stream);
void fn_1_C3B54(void* self);
Iterator fn_1_2D79C(void* list, s32 mask, s32 id);
u8 fn_1_13ACB4(s32 a, f32* vec, f32 f);
u8 fn_1_DA6D4(void* mgr, u32 id, s32 a);
void fn_1_27E48(void* o, s32 a);
u8 fn_1_56EDC(void* o);
void fn_1_56EEC(void* o, u32 id);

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

void fn_1_C4510(Self* self, BitStream* s) {
    fn_1_C2BC0(self, s);
    u32 v = self->f100;
    u32 swapped = ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) |
                  ((v >> 8) & 0xFF00) | (v >> 24);
    writeBits(s, swapped, 3);
}

// Retail reads the settings block again at every use.
static inline Sub* settings() { return ((Mgr1ED2C*)lbl_1_bss_1ED2C)->f28; }

void fn_1_C4660(Self* self) {
    if (self->f3C != 0) {
        if (settings()->b0E != 0 || settings()->b0F != 0) {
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
                    if (fn_1_13ACB4((s32)self->f3C, pos, lbl_1_rodata_153F4)) {
                        if (o->f40->fDC == (s32)self->f100) {
                            if (settings()->b0F != 0)
                                self->vt->fn28(self);
                        } else {
                            if (settings()->b0E != 0)
                                self->vt->fn28(self);
                        }
                    }
                }
                it.next(mask, type);
            }
        }
    }
    fn_1_C3B54(self);
}

f32 fn_1_C4894(Self* self) {
    if (fn_1_DA6D4(lbl_1_bss_36DB4, self->f100, 0)) {
        fn_1_27E48((char*)self + 0x10, 4);
        return lbl_1_rodata_153F8;
    }
    return lbl_1_rodata_153F0;
}

void fn_1_C48FC(Self* self, Peer* other) {
    if (self->f78 < lbl_1_rodata_153F0)
        return;
    if (other->fA0 > 0)
        return;
    if (other->f90 > 0)
        return;
    if (other->f94 > 0)
        return;
    if (self->f100 == (u32)other->fDC) {
        if (self->f70 == 0)
            return;
        fn_1_27E48((char*)self + 0x10, 4);
        fn_1_DA6D4(lbl_1_bss_36DB4, self->f100, 1);
        self->b60 = 1;
    } else {
        if (fn_1_56EDC(other))
            return;
        fn_1_56EEC(other, self->f100);
        self->b60 = 1;
    }
}
}
