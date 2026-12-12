// REL unit .text 0x2AA8E0..0x2AAA90 (Havok physics): a small reference table
// of bodies and its insert / remove operations.
//
// fn_1_2AA8E0(self, i) returns element i (count at +0x34, array at +0x38).
// fn_1_2AA8F0(self, body, u8 flag) registers body: fn_1_288640(body, self),
// append through fn_1_23A1C8(&list, end, 1, &slot), then if fn_1_2A6C20(new,
// self) returns 0 push a stack entry {self, 0} into the new object's list with
// fn_1_231E50(new + 8, new[0x10] + 8 * new[0xC], 1, &entry). When flag is set
// and the table has more than one element it calls fn_1_2AB974(base, end - 4,
// end, &flagbyte).
// fn_1_2AA9E8(self, body) erases body: linear search by pointer, fn_1_25AE08
// on the found slot, then walk body's 8-byte entry list and for the entry
// whose word 0 is self call fn_1_97CE0 on body + 8 and restart from its result.
//
// Retail reads two uninitialised stack slots: the high byte of the entry at
// sp+0x18 (fully masked off, the result is 0) and the byte handed to
// fn_1_2AB974 as its 4th argument (documented in docs/EQUIVALENT.md). The
// first is reproduced as zero; the second stays an uninitialised local.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2aa8e0.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments and
// loop bounds; register choices and stack layout differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" void fn_1_288640(void* body, void* self);
extern "C" void fn_1_23A1C8(void* list, void* end, s32 one, void* out);
extern "C" s32 fn_1_2A6C20(void* a, void* self);
extern "C" void fn_1_231E50(void* list, void* end, s32 one, void* entry);
extern "C" void fn_1_2AB974(void* base, void* last, void* end, void* flag);
extern "C" void fn_1_25AE08(void* list, void* slot);
extern "C" void* fn_1_97CE0(void* list);

struct Entry {
    void* owner;
    u32 flags;
};

extern "C" u32 fn_1_2AA8E0(void* self, s32 i) {
    return *(u32*)((u8*)P(self, 0x38) + 4 * i);
}

extern "C" void fn_1_2AA8F0(void* self, void* body, u8 flag) {
    fn_1_288640(body, self);
    u32* base = (u32*)P(self, 0x38);
    u32* end = (u32*)((u8*)base + 4 * W(self, 0x34));
    void* slot = 0;
    fn_1_23A1C8((u8*)self + 0x30, end, 1, &slot);
    if (fn_1_2A6C20(slot, self) == 0) {
        Entry e;
        e.owner = self;
        e.flags = 0;
        fn_1_231E50((u8*)slot + 8, (u8*)P(slot, 0x10) + 8 * W(slot, 0xC), 1, &e);
    }
    if (flag != 0) {
        u32* p = (u32*)P(self, 0x38);
        u32* last = (u32*)((u8*)p + 4 * W(self, 0x34) - 4);
        u32* end = (u32*)((u8*)p + 4 * W(self, 0x34));
        if (p != last && last != end) {
            u8 flagbyte;
            fn_1_2AB974(p, last, end, &flagbyte);
        }
    }
}

extern "C" void fn_1_2AA9E8(void* self, void* body) {
    u32* base = (u32*)P(self, 0x38);
    u32* end = (u32*)((u8*)base + 4 * W(self, 0x34));
    u32* p = base;
    while (p != end) {
        if ((void*)*p == body)
            break;
        p++;
    }
    fn_1_25AE08((u8*)self + 0x30, p);
    u8* e = (u8*)P(body, 0x10);
    while (e < (u8*)P(body, 0x10) + 8 * W(body, 0xC)) {
        if (P(e, 0) == self)
            e = (u8*)fn_1_97CE0((u8*)body + 8);
        else
            e += 8;
    }
}
