// REL unit .text 0x57B34..0x5821C: standing of a player for a goal kind.
// fn_1_57B34 is the rank (1..8), fn_1_57EC4 the progress towards the goal
// (0..1). Kinds: 12 kills, 13 deaths, 15 kills or time, 17 score.
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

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

struct Ent {
    u8 pad0[8];
    u8 type;      // 0x08
    u8 pad9[0x2F];
    u32 flags;    // 0x38
    u8 pad3C[0xA4];
    s32 kills;    // 0xE0
    s32 fE4;      // 0xE4
    s32 deaths;   // 0xE8
    u8 padEC[0x44];
    s32 score;    // 0x130
    u8 pad134[0x1C];
    u8 finished;  // 0x150
};

struct Game {
    u8 pad0[0x70];
    s32 maxKills;   // 0x70
    s32 maxDeaths;  // 0x74
    s32 maxTime;    // 0x78, seconds
};

struct Timer {
    u8 pad0[0xC];
    u32 time;  // 0x0C, milliseconds
};

struct Clock {
    u8 pad0[0x10];
    Timer* timer;  // 0x10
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

static inline f32 larger(f32 a, f32 b) { return a > b ? a : b; }

extern "C" {
extern Game* lbl_1_bss_27C0;
extern Clock* lbl_1_bss_84C0;
extern void* lbl_1_bss_967C;
extern f32 lbl_1_rodata_14620;  // 0.0f
extern f32 lbl_1_rodata_14624;  // 1.0f
extern f32 lbl_1_rodata_14678;  // 0.001f

Iterator fn_1_2D79C(void* manager, s32 a, u8 b);

s32 fn_1_57B34(Ent* self, s32 kind) {
    s32 rank = 1;
    switch (kind) {
    case 12:
    case 15: {
        s32 best = 0;
        Iterator it;
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (!o->finished && best < o->kills) {
                best = o->kills;
            }
            it.next(mask, type);
        }
        rank = best - self->kills + 1;
        break;
    }
    case 13: {
        s32 best = 1000;
        Iterator it;
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (!o->finished && best > o->deaths) {
                best = o->deaths;
            }
            it.next(mask, type);
        }
        rank = self->deaths - best + 1;
        break;
    }
    case 17: {
        s32 best = 0;
        Iterator it;
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (!o->finished && best < o->score) {
                best = o->score;
            }
            it.next(mask, type);
        }
        rank = best - self->score + 1;
        break;
    }
    }
    return MAX(MIN(rank, 8), 1);
}

f32 fn_1_57EC4(Ent* self, s32 kind) {
    f32 done = lbl_1_rodata_14620;
    switch (kind) {
    case 12: {
        s32 best = 0;
        Iterator it;
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (!o->finished && best < o->kills) {
                best = o->kills;
            }
            it.next(mask, type);
        }
        done = fn_1_57EC4(self, 17);
        if (lbl_1_bss_27C0->maxKills > 0) {
            done = larger((f32)best / (f32)lbl_1_bss_27C0->maxKills, done);
        }
        break;
    }
    case 17:
        if (lbl_1_bss_27C0->maxTime != 0) {
            done = lbl_1_rodata_14678 * (f32)lbl_1_bss_84C0->timer->time / (f32)lbl_1_bss_27C0->maxTime;
            break;
        }
        return done;
    case 13:
        done = fn_1_57EC4(self, 17);
        if (lbl_1_bss_27C0->maxDeaths > 0) {
            if ((f32)self->deaths / (f32)lbl_1_bss_27C0->maxDeaths > done) {
                done = (f32)self->deaths / (f32)lbl_1_bss_27C0->maxDeaths;
            }
        }
        break;
    case 15: {
        f32 time = fn_1_57EC4(self, 17);
        done = fn_1_57EC4(self, 12);
        done = MAX(time, done);
        break;
    }
    }
    return MAX(MIN(done, lbl_1_rodata_14624), lbl_1_rodata_14620);
}
}
