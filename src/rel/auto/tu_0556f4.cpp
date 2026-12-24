// REL unit .text 0x556F4..0x564B4 (7 functions): the end of the player state
// writer (vector and ranged float into a bit stream) and the hit handling of
// a player: fn_1_55988 / fn_1_55B40 / fn_1_55FD8 apply a hit unless an effect
// blocks it, fn_1_560B0 books the kill on both sides and for the teams.
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Converts a value to the little-endian order of the bit stream.
static inline void toLittle(u32& v) {
#ifndef PORT
    u32 x = v;
    v = (x >> 24) + ((x >> 8) & 0xFF00) + ((x << 8) & 0xFF0000) + (x << 24);
#endif
}

static inline u32 min(u32 a, u32 b) { return a < b ? a : b; }

// Same writer as rel_51b40.cpp.
struct BitStream {
    u8 pad00[4];
    u8* data;   // 0x04
    u32 cap;    // 0x08, in bits
    u32 start;  // 0x0C, in bits
    u32 pos;    // 0x10, in bits

    void copyBits(const u8* src, u32 srcPos, u32 left, u32 dstPos) {
        u32 bytes = left >> 3;
        if ((dstPos & 7) == 0 && (srcPos & 7) == 0 && bytes != 0) {
            srcPos >>= 3;
            dstPos >>= 3;
            left &= 7;
            for (; bytes != 0; bytes--) {
                data[dstPos++] = src[srcPos++];
            }
            dstPos <<= 3;
            srcPos <<= 3;
        }
        while (left != 0) {
            u32 so = srcPos & 7;
            u32 d = dstPos & 7;
            u32 srcLeft = 8 - so;
            u32 dstLeft = 8 - d;
            u32 cnt = min(min(left, srcLeft), dstLeft);
            data[dstPos >> 3] = cnt == 8 ? 0 : data[dstPos >> 3] & ~(((1 << cnt) - 1) << d);
            data[dstPos >> 3] |=
                (cnt == 8 ? src[srcPos >> 3] : ((1 << cnt) - 1) & (src[srcPos >> 3] >> so)) << d;
            srcPos += cnt;
            dstPos += cnt;
            left -= cnt;
        }
    }

    void write(u32 value, u32 n) {
        int v = value;
        if (pos + n <= cap) {
            toLittle(*(u32*)&v);
            copyBits((const u8*)&v, 0, n, pos);
            pos += n;
        }
    }
};

struct List;
struct Ent;

struct Node {
    Node* next;   // 0x00
    s32 unk4;
    Ent* object;  // 0x08
};

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);  // end of list

struct Car {
    u8 pad0[0x3E0];
    s32 state;  // 0x3E0
};

struct Linked {
    void* alloc;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void release();  // 0x34
};

struct Ent {
    u8 pad0[8];
    u8 type;         // 0x08
    u8 pad9[0x2F];
    u32 flags;       // 0x38
    u8 pad3C[0x3C];
    Car* car;        // 0x78
    u8 pad7C[0xC];
    void* effects;   // 0x88
    u8 pad8C[8];
    s32 protect;     // 0x94
    u8 pad98[0x3C];
    s32 index;       // 0xD4
    u8 padD8[4];
    s32 team;        // 0xDC
    s32 kills;       // 0xE0
    s32 ownKills;    // 0xE4
    s32 deaths;      // 0xE8
    s32 killed[8];   // 0xEC, by victim
    s32 killedBy[8]; // 0x10C, by attacker
    u8 pad12C[0x24];
    u8 finished;     // 0x150
    u8 active;       // 0x151
    u8 pad152[0xE];
    Linked* link;    // 0x160

    void dropLink() {
        if (link != 0) {
            link->release();
            link = 0;
        }
    }
};

struct Game {
    u8 pad0[0x58];
    s32 mode;         // 0x58
    u8 pad5C[0x18];
    s32 maxDeaths;    // 0x74
    u8 pad78[4];
    u8 friendlyFire;  // 0x7C
};

struct Session {
    u8 pad0[0x28];
    struct { u8 pad0[0xC]; u8 dropOnHit; }* rules;  // 0x28
};

struct Tuning {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x68];
    s32 fBC;
    s32 fC0;
    u8 padC4[0x38];
    s32 fFC;
    s32 f100;
    u8 pad104[0x2C];
    s32 f130;
    s32 f134;
    u8 pad138[0x6C];
    s32 f1A4;
    s32 f1A8;
    u8 pad1AC[0x64];
    s32 f210;
    s32 f214;
    u8 pad218[0x20];
    s32 f238;
    s32 f23C;
};

// Same list iterator as rel_564b4.cpp.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;  // 0x08
    u8 type;   // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Ent* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

struct Vec3 {
    f32 x, y, z;
};

extern "C" {
extern Game* lbl_1_bss_27C0;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_9A2C;
extern Session* lbl_1_bss_1ED2C;
extern Tuning* lbl_1_bss_3ECE4;

Iterator fn_1_2D79C(void* manager, s32 a, u8 b);
void fn_1_307C4(void* a, Ent* b, Ent* c);
void fn_1_553C4(BitStream* bs, s32 bits, f32 value, f32 range);
void fn_1_564B4(Ent* self, s32 amount);
void fn_1_56664(Ent* self);
u8 fn_1_56EDC(Ent* self);
void fn_1_57110(Ent* self);
void fn_1_573D4(Ent* self, s32 count);
void fn_1_5751C(Ent* self);
void fn_1_94784(Car* car, s32 kind, u8 alt);
void fn_1_947E0(Car* car, s32 kind);
void fn_1_C1010(void* effects, s32 id, u8 on, s32 time);
void fn_1_C1530(void* effects, s32 id, s32 flags);
u8 fn_1_C15BC(void* effects, s32 id);
void fn_1_C1604(void* effects, s32 id, s32 v);
void fn_1_55F8C(Ent* self);
void fn_1_560B0(Ent* self, Ent* other, s32 amount);

void fn_1_556F4(BitStream* bs, Vec3* v, s32 bits, f32 range) {
    fn_1_553C4(bs, bits, v->x, range);
    fn_1_553C4(bs, bits, v->y, range);
    fn_1_553C4(bs, bits, v->z, range);
}

// Writes `value`, limited to [lo, hi], scaled to `bits` bits.
void fn_1_55778(BitStream* bs, u32 bits, f32 value, f32 lo, f32 hi) {
    value = MAX(MIN(value, hi), lo);
    bs->write((u32)((value - lo) * ((f32)((1 << bits) - 1) / (hi - lo))), bits);
}

s32 fn_1_55988(Ent* self, s32 kind, Ent* other) {
    if (fn_1_C15BC(self->effects, 19)) {
        return 0;
    }
    if (fn_1_C15BC(self->effects, 0)) {
        fn_1_C1604(self->effects, 0, 0);
        return 0;
    }
    if (fn_1_C15BC(self->effects, 2)) {
        return 0;
    }
    if (fn_1_C15BC(self->effects, 6)) {
        fn_1_C1604(self->effects, 6, 0);
        return 0;
    }
    if (fn_1_C15BC(self->effects, 11)) {
        fn_1_C1604(self->effects, 11, 0);
    }
    if (fn_1_C15BC(self->effects, 10)) {
        fn_1_C1604(self->effects, 10, 0);
    }
    switch (kind) {
    case 0:
        fn_1_573D4(self, lbl_1_bss_3ECE4->f1A8);
        break;
    case 2:
        fn_1_C1530(self->effects, 14, 0);
        break;
    case 4:
        fn_1_C1530(self->effects, 16, 0);
        break;
    }
    fn_1_947E0(self->car, kind);
    if (self->flags & 2) {
        self->deaths++;
        if (other != 0) {
            other->kills++;
        }
    }
    fn_1_55F8C(self);
    return 1;
}

s32 fn_1_55B40(Ent* self, Ent* other, s32 kind, u8 alt) {
    if (self->car->state == 11) {
        return 0;
    }
    if (fn_1_C15BC(self->effects, 19)) {
        return 0;
    }
    if (fn_1_C15BC(self->effects, 0)) {
        fn_1_C1604(self->effects, 0, 0);
        return 0;
    }
    if (fn_1_C15BC(self->effects, 2)) {
        return 0;
    }
    if (kind != 1 && fn_1_C15BC(self->effects, 6)) {
        fn_1_C1604(self->effects, 6, 0);
        return 0;
    }
    if (fn_1_C15BC(self->effects, 9)) {
        fn_1_C1604(self->effects, 9, 0);
    }
    switch (kind) {
    case 6:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f23C);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f238);
        }
        fn_1_560B0(self, other, 3);
        break;
    case 5:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f1A8);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f1A4);
        }
        fn_1_560B0(self, other, 3);
        fn_1_C1010(self->effects, 19, 1, 5000);
        break;
    case 8:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f100);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->fFC);
        }
        fn_1_560B0(self, other, 3);
        fn_1_5751C(self);
        break;
    case 7:
        fn_1_573D4(self, 2);
        fn_1_5751C(self);
        fn_1_560B0(self, other, 3);
        break;
    case 3:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f50);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f4C);
        }
        fn_1_5751C(self);
        fn_1_560B0(self, other, 3);
        fn_1_C1010(self->effects, 19, 1, self->protect);
        break;
    case 4:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->fC0);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->fBC);
        }
        fn_1_5751C(self);
        fn_1_560B0(self, other, 3);
        fn_1_C1010(self->effects, 19, 1, self->protect);
        break;
    case 1:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f134);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f130);
        }
        fn_1_5751C(self);
        fn_1_560B0(self, other, 3);
        fn_1_C1010(self->effects, 19, 1, self->protect);
        break;
    case 2:
        if (alt) {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f214);
        } else {
            fn_1_573D4(self, lbl_1_bss_3ECE4->f210);
        }
        fn_1_560B0(self, other, 3);
        fn_1_C1010(self->effects, 10, alt, 0);
        break;
    case 14:
        fn_1_573D4(self, 3);
        fn_1_5751C(self);
        fn_1_560B0(self, other, 3);
        break;
    }
    fn_1_94784(self->car, kind, alt);
    fn_1_55F8C(self);
    return 1;
}

void fn_1_55F8C(Ent* self) {
    self->dropLink();
}

void fn_1_55FD8(Ent* self, Ent* other) {
    if (self->car->state != 11 && !self->finished && !fn_1_C15BC(self->effects, 2)) {
        if (fn_1_C15BC(self->effects, 0)) {
            fn_1_C1604(self->effects, 0, 0);
        } else {
            fn_1_560B0(self, other, 3);
            fn_1_5751C(self);
            fn_1_94784(self->car, 1, 0);
            self->dropLink();
        }
    }
}

void fn_1_560B0(Ent* self, Ent* other, s32 amount) {
    if (lbl_1_bss_27C0->mode == 15) {
        if (fn_1_56EDC(self) && lbl_1_bss_1ED2C->rules->dropOnHit) {
            fn_1_57110(self);
        }
        return;
    }
    if (lbl_1_bss_27C0->mode == 16) {
        if (self->active) {
            fn_1_56664(self);
            return;
        }
        if (other == 0 || !other->active) {
            return;
        }
    }
    if (other == 0) {
        other = self;
    }
    if (other != 0) {
        if (other == self || (self->team != 0 && self->team == other->team)) {
            if (!lbl_1_bss_27C0->friendlyFire) {
                return;
            }
            self->kills--;
            self->ownKills--;
            self->deaths++;
            self->killedBy[other->index]++;
            other->killed[self->index]++;
            if (self->team != 0) {
                Iterator it;
                it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
                u8 type = it.type;
                u32 mask = it.mask;
                while (!Test(it.cur == fn_1_2B4A0(it.list))) {
                    Ent* o = it.cur.node->object;
                    if (o != self && o->team == self->team) {
                        o->kills--;
                    }
                    it.next(mask, type);
                }
            }
        } else {
            self->deaths++;
            self->killedBy[other->index]++;
            other->kills++;
            other->ownKills++;
            other->killed[self->index]++;
            if (other->team != 0) {
                Iterator it;
                it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
                u8 type = it.type;
                u32 mask = it.mask;
                while (!Test(it.cur == fn_1_2B4A0(it.list))) {
                    Ent* o = it.cur.node->object;
                    if (o != other && o->team == other->team) {
                        o->kills++;
                    }
                    it.next(mask, type);
                }
            }
        }
    }
    if (lbl_1_bss_27C0->mode == 13 && self->deaths < lbl_1_bss_27C0->maxDeaths) {
        fn_1_C1010(self->effects, 2, 0, 0);
    }
    fn_1_564B4(self, amount);
    fn_1_307C4(lbl_1_bss_9A2C, self, other);
}
}
