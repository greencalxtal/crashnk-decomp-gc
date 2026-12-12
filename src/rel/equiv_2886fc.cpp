// REL unit .text 0x2886FC..0x2889D8 (Havok physics): a Havok pair map (the
// +0x74 hash/list of 8-byte entries {key, flags} with count +0x78 and array
// +0x7C, plus a flat array of pointers at +0x24/+0x28) and the per-frame
// application of a cell to every stored body.
//
// fn_1_2886FC(self, agent, value) inserts {agent, value} into the +0x74 list
// (fn_1_2890C4), rehashes (fn_1_288BF8), and if fn_1_2A6C20(agent, self) is 0
// pushes an entry {self, flags} into agent's own list with fn_1_231E50. The
// flags word is built from an uninitialised stack word by retail
// (rlwimi bit 8 = 1, then the top byte = 0); reproduced as such and noted in
// docs/EQUIVALENT.md.
// fn_1_2887BC(self) = self->24 + self->78.
// fn_1_2887CC(self, i): self->28[i] when i < self->24, else the word at
// self->7C + 8*(i - self->24).
// fn_1_2887FC(self, a, b, c) dispatches on (c == 1): b == 1 calls
// fn_1_288848(self, a), b == 0 calls fn_1_288524(self, a); returns 0.
// fn_1_288848(self, target) erases target from the +0x74 list (linear search,
// fn_1_288FB0), rehashes, then walks target's entry list and removes self's
// entry through fn_1_97CE0.
// fn_1_28890C(self, cell) makes sure the default object exists
// (fn_1_288638, and fn_1_2AA8D0 through slot 0x50 when +0x6C is clear), then for
// every pair in the list calls the body's slot 0x1C with (default, &cell) and
// stores the cell into the body at +0x14/+0x18.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2886fc.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

struct Cell {
    s32 i;  // 0x0
    f32 f;  // 0x4
};

extern "C" void fn_1_2890C4(void* list, void* end, void* entry, s32 one);
extern "C" void fn_1_288BF8(void* p);
extern "C" s32 fn_1_2A6C20(void* a, void* b);
extern "C" void fn_1_231E50(void* list, void* end, s32 one, void* entry);
extern "C" void fn_1_288524(void* self, void* a);
extern "C" void fn_1_288848(void* self, void* a);
extern "C" void fn_1_288FB0(void* list, void* item);
extern "C" void* fn_1_97CE0(void* p);
extern "C" void* fn_1_288638(void* self);
extern "C" void* fn_1_2AA8D0(void);

extern "C" void fn_1_2886FC(void* self_, void* agent, u32 value) {
    u8* self = (u8*)self_;
    u32 entry[2];
    entry[0] = (u32)agent;
    entry[1] = value;
    fn_1_2890C4(self + 0x74, (u8*)P(self, 0x7C) + 8 * W(self, 0x78), entry, 1);
    fn_1_288BF8((u8*)P(self, 0x7C) + 8 * W(self, 0x78));
    if (fn_1_2A6C20(agent, self) == 0) {
        u32 push[2];
        push[0] = (u32)self;
        u32 flags;  // uninitialised stack word in retail
        flags = (flags & 0xFF00FFFF) | 0x00800000;
        flags &= 0x00FFFFFF;
        push[1] = flags;
        fn_1_231E50((u8*)agent + 8,
                    (u8*)P(agent, 0x10) + 8 * W(agent, 0xC), 1, push);
    }
}

extern "C" void* fn_1_2887BC(void* self) {
    return (u8*)P(self, 0x24) + W(self, 0x78);
}

extern "C" u32 fn_1_2887CC(void* self, s32 i) {
    if (i < (s32)W(self, 0x24))
        return *(u32*)((u8*)P(self, 0x28) + 4 * i);
    return *(u32*)((u8*)P(self, 0x7C) + 8 * (i - W(self, 0x24)));
}

extern "C" s32 fn_1_2887FC(void* self, void* a, s32 b, s32 c) {
    if (c == 1) {
        if (b == 1)
            fn_1_288848(self, a);
        else if (b == 0)
            fn_1_288524(self, a);
    }
    return 0;
}

extern "C" void fn_1_288848(void* self_, void* target) {
    u8* self = (u8*)self_;
    u32* p = (u32*)P(self, 0x7C);
    u32* end = (u32*)((u8*)p + 8 * W(self, 0x78));
    while (p != end) {
        if ((void*)*p == target) {
            fn_1_288FB0(self + 0x74, target);
            break;
        }
        p += 2;
    }
    fn_1_288BF8((u8*)P(self, 0x7C) + 8 * W(self, 0x78));
    u8* e = (u8*)P(target, 0x10);
    u8* eEnd = e + 8 * W(target, 0xC);
    while (e < eEnd) {
        if (P(e, 0) == self)
            e = (u8*)fn_1_97CE0((u8*)target + 8);
        else
            e += 8;
    }
}

extern "C" void fn_1_28890C(void* self_, Cell* cell) {
    u8* self = (u8*)self_;
    void* def = fn_1_288638(self);
    if (B(self, 0x6C) == 0) {
        void* d = fn_1_2AA8D0();
        void** vt = *(void***)self;
        ((void (*)(void*, void*))vt[20])(self, d);
    }
    for (u32 i = 0; i < W(self, 0x78); i++) {
        u8* body = *(u8**)((u8*)P(self, 0x7C) + 8 * i);
        Cell tmp;
        W(&tmp, 0) = W(cell, 0);
        W(&tmp, 4) = W(cell, 4);
        void** vt = *(void***)body;
        ((void (*)(void*, void*, Cell*))vt[7])(body, def, &tmp);
        W(body, 0x14) = W(cell, 0);
        F(body, 0x18) = F(cell, 4);
    }
}
