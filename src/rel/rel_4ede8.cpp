// REL unit .text 0x4EDE8..0x4F450 (carved out of auto/tu_04ede8): eight
// functions of the event/slot queue and the battle kill-point check.
//
//   fn_1_4EDE8   sets the byte-flag word at obj+8 -> +0x7C = 1
//   fn_1_4EDF8   fills the four 0x14-stride slots (+0x20/+0x28 pointers)
//                from the list at +4 (fn_1_4E4CC / fn_1_1B804 iterator)
//   fn_1_4F054   push one (arg1, arg2) event into the 0x80 ring (count < 15)
//                or, when idle, call fn_1_6C160 directly
//   fn_1_4F16C   mark the first unflagged node whose key is arg1
//   fn_1_4F1FC   pop events from the 0x80 ring, call fn_1_6C160 for each
//   fn_1_4F2AC   battle state 12/13 check: sum the four slots and play the
//                "battle:killpoint" / "battle:lifelost" cue
//   fn_1_4F430 / fn_1_4F440   counter at +0xB4 increment / decrement
//
// Offsets and call order are from the retail disassembly (scripts/lookup.py
// --rel 0x4EDE8). Retail reads its own list iterators through hidden return
// pointers (fn_1_4D9D8 = begin, fn_1_4D9CC = end, fn_1_1B804 = end of the
// scan list); the same calls are kept in the same order.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): see the per-function rows.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U16(p, off) (*(u16*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

// Out record of fn_1_4E4CC: the list handle (fed to fn_1_1B804 for the end
// sentinel), the first node, the filter key (-1 = no filter) and the class
// byte the nodes are compared against.
struct ScanQuery {
    u32 handle;   // +0
    void* node;   // +4
    s32 key;      // +8
    u8 cls;       // +12
};

extern "C" void* lbl_1_bss_28B0;   // state block; +0x184 = battle state
extern "C" void* lbl_1_bss_43CDC;  // cue manager handed to fn_1_1031B8

extern "C" void fn_1_4D9D8(void** out, void* list);     // begin iterator
extern "C" void fn_1_4D9CC(void** out, void* list);     // end iterator
extern "C" void fn_1_1B804(void** out, u32 handle);     // scan end sentinel
extern "C" void fn_1_4E4CC(ScanQuery* out, u32 src, s32 key, u32 cls);
extern "C" void fn_1_6C160(u32 a, u32 b, u32 c);
extern "C" void fn_1_1031B8(void* mgr, const char* name, s32 a, s32 b,
                            s32 c, f32 f1, f32 f2);

extern "C" void fn_1_4EDE8(u8* self) {
    U32(PTR(self, 8), 0x7C) = 1;
}

// One slot: when the pointer at keyOff+4 is empty and the key is not -1, scan
// the list for the first node whose payload id matches the key (stores the
// payload into the slot); otherwise walk the list skipping nodes that fail
// the mask/class filter, then retry the id check on the next node.
static void fill_slot(u8* self, u8* elem, u32 keyOff, u32 ptrOff) {
    ScanQuery q;
    void* end;
    void* cur;
    void* pl;

    if (PTR(elem, ptrOff) != 0 || U32(elem, keyOff) == 0xFFFFFFFFu) {
        return;
    }
    fn_1_4E4CC(&q, U32(self, 4), -1, 0xFF);
    cur = q.node;
    for (;;) {
        fn_1_1B804(&end, q.handle);
        if (cur == end) {
            return;
        }
        if (U32(elem, keyOff) == (u32)U16(PTR(PTR(cur, 8), 8), 8)) {
            PTR(elem, ptrOff) = PTR(cur, 8);
            return;
        }
        cur = PTR(cur, 0);
        for (;;) {
            fn_1_1B804(&end, q.handle);
            if (cur == end) {
                break;
            }
            if (q.key == -1) {
                break;
            }
            pl = PTR(cur, 8);
            if ((u32)q.key & U32(pl, 0x10)) {
                break;
            }
            if (q.cls == U8(pl, 0xC)) {
                break;
            }
            cur = PTR(cur, 0);
        }
    }
}

extern "C" void fn_1_4EDF8(u8* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8* elem = self + i * 0x14;
        fill_slot(self, elem, 0x1C, 0x20);
        fill_slot(self, elem, 0x24, 0x28);
    }
}

// Push (arg1, arg2) into the ring at +0x80 (capacity +0x84, head +0x88,
// tail +0x8C, in-flight +0xAC, count +0xB0). Returns the new count, or 0.
extern "C" s32 fn_1_4F054(u8* self, u32 arg1, u32 arg2) {
    s32 result = 0;

    if (S32(self, 0xAC) < 1 && U32(self, 0x88) == U32(self, 0x8C)) {
        S32(self, 0xAC) = S32(self, 0xAC) + 1;
        fn_1_6C160(arg1, arg2, 1);
        return result;
    }
    if (S32(self, 0xB0) < 0xF) {
        void* it;
        void* end;
        u8* node = 0;

        fn_1_4D9D8(&it, self + 0x90);
        for (;;) {
            fn_1_4D9CC(&end, self + 0x90);
            if (it == end) {
                break;
            }
            if (U8(it, 0x10) != 0) {
                node = (u8*)it + 8;
                break;
            }
            it = PTR(it, 0);
        }
        // Retail has no 0 check here: a free node is always present
        // while the count is below 15.
        U8(node, 8) = 0;
        U32(node, 0) = arg1;
        U32(node, 4) = arg2;
        ((void**)PTR(self, 0x80))[U32(self, 0x8C)] = node;
        U32(self, 0x8C) = (U32(self, 0x8C) + 1) % U32(self, 0x84);
        S32(self, 0xB0) = S32(self, 0xB0) + 1;
        result = S32(self, 0xB0);
    }
    return result;
}

// Mark the first unflagged node whose key is arg1; returns 1 if one was found.
extern "C" s32 fn_1_4F16C(u8* self, u32 arg1) {
    s32 result = 0;
    void* it;
    void* end;

    fn_1_4D9D8(&it, self + 0x90);
    fn_1_4D9CC(&end, self + 0x90);
    while (it != end) {
        if (U32(it, 8) == arg1) {
            if (U8(it, 0x10) == 0) {
                U8(it, 0x10) = 1;
                result = 1;
            }
        }
        it = PTR(it, 0);
        fn_1_4D9CC(&end, self + 0x90);
    }
    return result;
}

// Drain the ring while nothing is in flight: each popped event whose flag at
// +8 is clear gets the flag set and is passed to fn_1_6C160.
extern "C" void fn_1_4F1FC(u8* self) {
    while (U32(self, 0x88) != U32(self, 0x8C) && S32(self, 0xAC) < 1) {
        u32 head = U32(self, 0x88);
        u8* ev = (u8*)((void**)PTR(self, 0x80))[head];

        U32(self, 0x88) = (head + 1) % U32(self, 0x84);
        if (U8(ev, 8) == 0) {
            U8(ev, 8) = 1;
            fn_1_6C160(U32(ev, 0), U32(ev, 4), 0);
        }
        S32(self, 0xB0) = S32(self, 0xB0) - 1;
        S32(self, 0xAC) = S32(self, 0xAC) + 1;
    }
    S32(self, 0xAC) = 0;
}

// Battle state (lbl_1_bss_28B0+0x184) 12 or 13: sum the four slots at
// +0x28 (0x14 stride) and play the kill-point / life-lost cue.
extern "C" void fn_1_4F2AC(u8* self) {
    s32 state = S32(lbl_1_bss_28B0, 0x184);
    s32 sum9 = 0;
    s32 sum10 = 0;
    s32 sum11 = 0;
    s32 sum12 = 0;
    s32 i;

    if (state >= 14 || state < 12) {
        return;
    }
    for (i = 0; i < 4; i++) {
        u8* e = (u8*)PTR(self, i * 0x14 + 0x28);
        if (e != 0) {
            u8* o = (u8*)PTR(e, 8);
            sum9 += S32(e, 0xCD0);
            sum10 += S32(o, 0xC8);
            sum11 += S32(e, 0xCCC);
            sum12 += S32(o, 0xCC);
        }
    }
    if (state == 12) {
        if (sum12 > sum11) {
            fn_1_1031B8(lbl_1_bss_43CDC, "battle:killpoint", 0, 0, 0, 0.0f, 1.0f);
            return;
        }
        if (sum10 > sum9) {
            fn_1_1031B8(lbl_1_bss_43CDC, "battle:lifelost", 0, 0, 0, 0.0f, 1.0f);
            return;
        }
    } else {
        if (sum10 > sum9) {
            fn_1_1031B8(lbl_1_bss_43CDC, "battle:lifelost", 0, 0, 0, 0.0f, 1.0f);
        }
    }
}

extern "C" void fn_1_4F430(u8* self) {
    S32(self, 0xB4) = S32(self, 0xB4) + 1;
}

extern "C" void fn_1_4F440(u8* self) {
    S32(self, 0xB4) = S32(self, 0xB4) - 1;
}
