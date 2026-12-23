// REL unit .text 0x183CCC..0x184040 (inside auto/tu_18356c).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_1_183CCC: looks up item [idx] of the list at +0x1C, finds the owner
// object held by the holder [slot] of the context list at +0x18 -> +0x20, and
// then either calls the DOL helpers fn_800EF004/fn_800EF6B8/fn_800EF5A4 on the
// owner's child list, or (when the item has no matching child) writes a
// scaled 64-bit value into the matching child at +0x40. Returns 1 on success,
// 0 when the index, item or owner is missing.
// fn_1_183FE0: nested table lookup, returns the +0xC word of element [idx] of
// the list at +0x34 of the holder [arg2->0x54] of the context list at +0x18
// -> +0x20 of the object at +0x50 of self.
//
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.
// shortcut: retail reads through a null owner (lowmem) when its type check
// fails or the owner has no child; we return 0 / skip the write instead,
// revisit if a caller ever hits that path.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;

extern "C" {
u8 fn_8005A5AC(void* field, u32 value);
void fn_800EF004(void* obj);
void fn_800EF6B8(void* obj, void* elem, u32 a, u32 b, u32 c);
void fn_800EF5A4(void* obj, void* elem, f32 f1, f32 f2, u32 a, u32 b, u32 c, u32* tmp, u32 d,
                 s64 q, u32 z0, u32 z1);
u64 __cvt_dbl_usll(f32 v);
s64 __div2i(s64 a, s64 b);
extern u32 lbl_8023E668;
extern f32 lbl_1_rodata_16FF0;
extern f32 lbl_1_rodata_17000;
}

// Find the first element of list (+0x8 count, +0x10 items) whose field at
// off equals value; 0 when none matches.
static char* list_find(char* list, u32 off, char* value) {
    s32 n = *(s32*)(list + 0x8);
    char** items = *(char***)(list + 0x10);
    for (s32 i = 0; i < n; i++) {
        if (*(char**)(items[i] + off) == value) {
            return items[i];
        }
    }
    return 0;
}

// Rotate left by 14 (rotlwi r, r, 14).
static u32 rotl14(u32 v) { return (v << 14) | (v >> 18); }

extern "C" s32 fn_1_183CCC(char* self, u32 slot, s32 idx, u32 unused_r6, u32 p25, u32 p24,
                           u32 p26, u32 p27) {
    (void)unused_r6;

    char* list = *(char**)(self + 0x1C);
    if (idx >= *(s32*)(list + 0x8)) {
        return 0;
    }
    char* item = (*(char***)(list + 0x10))[idx];
    if (item == 0) {
        return 0;
    }

    // owner = holder[slot] (ctx list at +0x18 -> +0x20) -> +0x20
    char* ctx = *(char**)(self + 0x18);
    char* holders = *(char**)(ctx + 0x20);
    char* holder = (*(char***)(holders + 0x10))[slot];
    char* obj = *(char**)(holder + 0x20);
    if (obj == 0 || fn_8005A5AC(obj, lbl_8023E668) == 0) {
        return 0;  // shortcut, see header
    }

    char* kids = *(char**)(obj + 0x18);
    s32 nkids = *(s32*)(kids + 0x8);

    char* found = list_find(kids, 0x8, item);
    if (found != 0) {
        fn_800EF004(obj);
        char* match = list_find(kids, 0x18, found);
        if (match != 0) {
            fn_800EF6B8(obj, *(char**)(match + 0x8), 0, p27, 0);
        }
    }

    // The timed path runs only when the last kid's key is absent from the
    // item's sub list; otherwise the plain update path runs.
    bool sub_hit = false;
    if (nkids > 0) {
        char* last = (*(char***)(kids + 0x10))[nkids - 1];
        sub_hit = list_find(*(char**)(item + 0x18), 0x8, *(char**)(last + 0x8)) != 0;
    }

    if (nkids > 0 && !sub_hit) {
        s64 q = __div2i(*(s64*)(item + 0x30), 3);
        u32 tmp = *(u32*)(item + 0xC);
        fn_800EF5A4(obj, item, lbl_1_rodata_17000, lbl_1_rodata_16FF0, p26, p27, 0, &tmp, 0, q,
                    0, 0);
    } else {
        fn_800EF6B8(obj, item, p26, p27, 0);
    }

    // Scale the packed 18+32 bit field into the matching child's 64-bit slot.
    char* c = list_find(kids, 0x8, item);
    if (c != 0) {
        u32 mix = (rotl14(p25) & 0xFFFFC000u) | (rotl14(p24) & 0x3FFFu);
        f32 t = (f32)mix * *(f32*)(c + 0x38);
        u64 x = __cvt_dbl_usll(t);
        *(s64*)(c + 0x40) = (s64)(0 - (x << 18));
    }
    return 1;
}

extern "C" void* fn_1_183FE0(char* self, char* arg1, s32 idx) {
    char* sub = *(char**)(self + 0x50);
    if (sub == 0) {
        return 0;
    }
    char* list = *(char**)(*(char**)(sub + 0x18) + 0x20);
    char* holder = (*(char***)(list + 0x10))[*(u32*)(arg1 + 0x54)];
    char* elems = *(char**)(holder + 0x34);
    if (elems == 0 || idx > *(s32*)(elems + 0x8)) {
        return 0;
    }
    return *(void**)((*(char***)(elems + 0x10))[idx] + 0xC);
}
