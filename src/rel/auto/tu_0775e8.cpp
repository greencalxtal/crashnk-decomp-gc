// main_rel unit .text 0x775E8-0x77848: AI item cheat scheduler. Steps to the next
// kart in the list on a randomised timer and may hand it the item fn_1_76EF0 picks.
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Kart {
    u8 pad0[0x10];
    f32 x, y, z;  // 0x10
    u8 pad1[0x80 - 0x1C];
    void* items;  // 0x80
    u8 pad2[0x208 - 0x84];
    u8 given;  // 0x208
};
struct Node {
    Node* next;
    Node* prev;
    Kart* val;
};
struct It {
    Node* n;
    bool operator!=(const It& o) const { return n != o.n; }
};
struct List {
    u8 pad[0x14];
    u32 size;  // 0x14
};
struct Timer {
    u8 pad0[0x14];
    u32 next;  // 0x14
    u8 pad1[4];
    Kart* kart;  // 0x1C
    u8 pad2[0x2C - 0x20];
    f32 min, max;  // 0x2C
    f32 finalLap;  // 0x34
};
struct Race {
    u8 pad[0x4C];
    s32 laps;  // 0x4C
};

extern "C" Race* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1E0A4;
extern "C" void* lbl_1_bss_967C;
extern "C" f32 lbl_1_rodata_1492C;  // 10000.0f
extern "C" void* fn_1_7786C();
extern "C" s32 fn_1_57480(void* o);
extern "C" f32 fn_1_57534(void* o);
extern "C" f32 fn_1_7C768(void* v);
extern "C" void fn_1_77854(void* out, void* list);  // begin, hidden return
extern "C" void fn_1_77848(void* out, void* list);  // end, hidden return
extern "C" Kart* fn_1_2D83C(void* list, s32 index);
extern "C" s32 fn_1_76EF0(void* weights, Kart* kart);
extern "C" u8 fn_1_AECE4(void* a, s32 b);
extern "C" void fn_1_AED24(void* a, s32 b, s32 c);

static inline It listBegin(List* l) {
    It it;
    fn_1_77854(&it, l);
    return it;
}
static inline It listEnd(List* l) {
    It it;
    fn_1_77848(&it, l);
    return it;
}

#pragma fp_contract off
static inline f32 distSq(const Kart* a, const Kart* b) {
    f32 dy = a->y - b->y;
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}
#pragma fp_contract reset

extern "C" void fn_1_775E8(Timer* self, List* list, void* weights) {
    if (list->size == 0) {
        return;
    }
    void* leader = fn_1_7786C();
    if (leader) {
        s32 laps = lbl_1_bss_27C0->laps;
        if (laps <= fn_1_57480(leader) && self->finalLap <= fn_1_57534(leader)) {
            self->next += 4000000;
            return;
        }
    }
    f32 t = fn_1_7C768(lbl_1_bss_1E0A4);
    self->next += (u32)(s32)(t * (self->max - self->min) + self->min) / list->size;
    It it;
    it.n = 0;
    it = listBegin(list);
    while (it != listEnd(list)) {
        if (it.n->val == self->kart) {
            it.n = it.n->next;
            break;
        }
        it.n = it.n->next;
    }
    if (it.n == listEnd(list).n) {
        it = listBegin(list);
    }
    self->kart = it.n->val;
    void* items = self->kart->items;
    s32 item = fn_1_76EF0(weights, self->kart);
    u8 blocked = 1;
    if (item < 5 && item >= 3) {
        for (s32 i = 0; i < 8; i++) {
            Kart* k = fn_1_2D83C(lbl_1_bss_967C, i);
            if (k) {
                if (distSq(k, self->kart) < lbl_1_rodata_1492C) {
                    blocked = 0;
                }
            }
        }
    }
    if (!blocked && fn_1_AECE4(items, item)) {
        fn_1_AED24(items, item, 1);
        self->kart->given = 1;
    }
}
