// REL unit .text 0x3546C..0x360E0 (cold): fn_1_3546C, the entity-list
// serialiser. It collects the list entries that pass a mask and a flag test
// (up to 20 in the frame), writes the count and per-entry fields into the bit
// stream `bs`, then writes one block of per-entry values chosen by the object
// type (+0xC) and subtype (+0x10).
//
// Bit stream (writer layout): buffer +0x4, capacity in bits +0x8, position in
// bits +0x10. A single flag bit is written only if it fits (bs_bit); the
// position then advances.
//
// EQUIVALENT (docs/EQUIVALENT.md): retail keeps the collected entries, the
// per-entry keys and the ranks in stack arrays overlapping each other. Here
// they are separate arrays of the same logical size. The bit stream bytes are
// the same. Retail reads entry 0 for type 1 even when none was collected; here
// that read sees zero.
//
// shortcut: at most 8 entries per list in the rank and key arrays (retail's
// frame overlaps them beyond that), upgrade if a list ever exceeds 8.

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define H16(p, o) (*(u16*)((u8*)(p) + (o)))

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

struct NodeRef {
    void* node;
    NodeRef(void* n) : node(n) {}
};

struct IterRet {
    void* list;   // +0x0
    void* cur;    // +0x4
    u32 key;      // +0x8
    u8 flag;      // +0xC
};

extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_36DB4;

extern "C" IterRet fn_1_2D79C(void* manager, s32 a, s32 b);
extern "C" NodeRef fn_1_2B4A0(void* list);
extern "C" u8 fn_1_2EB74(void* a, void* b, u32* c, u32* d);
extern "C" void fn_1_360E0(void* bs, u32 value, s32 bits);
extern "C" void fn_1_AA38(void* bs, u32 value, s32 bits);
extern "C" s32 fn_1_57474(void* o);
extern "C" u8 fn_1_5792C(void* b);
extern "C" s32 fn_1_8087C(void* obj);
extern "C" u8 fn_1_80D80(void* obj, s32 a, s32 b);
extern "C" void fn_1_80E68(void* obj, s32 n);
extern "C" u8 fn_1_811B8(void* obj);
extern "C" u8 fn_1_36264(void* obj, void* item);
extern "C" u8 fn_1_80820(void* obj);
extern "C" s32 fn_1_83778(void* obj);
extern "C" s32 fn_1_8379C(void* obj, s32 idx);
extern "C" s32 fn_1_80DF4(void* obj);
extern "C" s32 fn_1_A0150(void* obj, s32 idx);

// Writes one flag bit if it fits: returns 0 and writes nothing when the
// stream is full.
static u32 bs_bit(void* bs, u32 set) {
    u32 pos = W(bs, 0x10);
    u8* d = (u8*)P(bs, 0x4);
    if (pos + 1 > W(bs, 0x8)) {
        return 0;
    }
    if (set) {
        d[pos >> 3] = (u8)(d[pos >> 3] | (1u << (pos & 7)));
    } else {
        d[pos >> 3] = (u8)(d[pos >> 3] & ~(1u << (pos & 7)));
    }
    W(bs, 0x10) = pos + 1;
    return 1;
}

extern "C" void fn_1_3546C(void* obj, void* bs) {
    void* ctx = lbl_1_bss_1ED2C;
    IterRet it = fn_1_2D79C(lbl_1_bss_967C, 4, 0xff);
    void* list = it.list;
    void* cur = it.cur;
    u32 key = it.key;
    u8 flag = it.flag;
    void* arr[20] = {0};
    s32 tmp[8] = {0};
    u32 rank[8] = {0};
    s32 count = 0;
    s32 type;
    s32 sub;
    s32 i;
    s32 j;
    s32 k;
    u8 res = 0;

    // Collect the entries of the list that pass the key and flag tests.
    for (;;) {
        if (fn_1_2B4A0(list).node == cur) {
            break;
        }
        {
            void* item = P(cur, 0x8);
            if (!fn_1_5792C(item)) {
                arr[count++] = item;
            }
            cur = P(cur, 0x0);
        }
        while (fn_1_2B4A0(list).node != cur) {
            void* item = P(cur, 0x8);
            if (key == 0xFFFFFFFFu || (W(item, 0x38) & key) != 0 || flag == B(item, 0x8)) {
                break;
            }
            cur = P(cur, 0x0);
        }
    }

    fn_1_360E0(bs, (u32)count, 4);

    // Result flag from the object type and subtype.
    type = S(obj, 0xC);
    sub = S(obj, 0x10);
    if (type == 0) {
        if (sub == 2) {
            for (i = 0; i < count; i++) {
                void* item = arr[i];
                if (B(item, 0x138) && B(item, 0x139) && B(item, 0x13a) && fn_1_57474(item) == 1 &&
                    fn_1_36264(obj, item)) {
                    res = 1;
                    break;
                }
            }
        } else if (sub == 1 || sub == 4) {
            for (i = 0; i < count; i++) {
                void* item = arr[i];
                void* t;
                if (!fn_1_36264(obj, item)) {
                    continue;
                }
                if (fn_1_57474(item) == 1) {
                    res = 1;
                    break;
                }
                t = P(item, 0x158);
                if (t != 0 && fn_1_57474(t) == 1) {
                    res = 1;
                    break;
                }
            }
        } else if (sub == 3) {
            res = fn_1_811B8(ctx);
        } else if (sub == 5) {
            for (i = 0; i < count; i++) {
                if (W(arr[i], 0x130) >= W(lbl_1_bss_36DB4, 0x18)) {
                    res = 1;
                    break;
                }
            }
        } else if (sub == 6) {
            res = fn_1_80820(ctx);
        } else {
            res = 1;
        }
    } else if (type == 2 || type == 3) {
        if (sub == 0xa) {
            res = fn_1_811B8(ctx);
        }
    } else {
        res = 1;
    }

    // Per-entry fields.
    for (i = 0; i < count; i++) {
        u32 p10;
        u32 p14;
        fn_1_2EB74(lbl_1_bss_967C, arr[i], &p14, &p10);
        fn_1_360E0(bs, p10, 4);
        fn_1_360E0(bs, p14, 4);
        fn_1_360E0(bs, W(arr[i], 0xdc), 3);
        fn_1_360E0(bs, H16(arr[i], 0xa), 0x10);
    }

    bs_bit(bs, res);
    if (fn_1_80D80(ctx, S(obj, 0xC), S(obj, 0x10))) {
        fn_1_80E68(ctx, count);
    }

    // Per-type block. Types 2 and 3 with subtype 0xA, and type 0 with
    // subtypes 2, 3 and 5, write their own values; the rest falls through.
    type = S(obj, 0xC);
    sub = S(obj, 0x10);
    if (type == 2 || type == 3) {
        if (sub == 0xa) {
            fn_1_AA38(bs, (u32)fn_1_83778(ctx), 3);
            for (i = 0; i < count; i++) {
                fn_1_AA38(bs, (u32)fn_1_8379C(ctx, (s32)B(arr[i], 0x8) - 1), 6);
            }
            fn_1_AA38(bs, (u32)fn_1_80DF4(ctx), 3);
        }
    } else if (type == 0) {
        if (sub == 2) {
            for (i = 0; i < count; i++) {
                void* item = arr[i];
                if (!fn_1_36264(obj, item)) {
                    continue;
                }
                bs_bit(bs, B(item, 0x138) != 0);
                bs_bit(bs, B(item, 0x139) != 0);
                if (!bs_bit(bs, B(item, 0x13a) != 0)) {
                    break;
                }
            }
        } else if (sub == 3) {
            fn_1_AA38(bs, (u32)fn_1_83778(ctx), 3);
            for (i = 0; i < count; i++) {
                fn_1_AA38(bs, (u32)fn_1_8379C(ctx, (s32)B(arr[i], 0x8) - 1), 6);
            }
            fn_1_AA38(bs, (u32)fn_1_8087C(ctx), 3);
        } else if (sub == 5) {
            for (i = 0; i < count; i++) {
                void* item = arr[i];
                if (!fn_1_36264(obj, item)) {
                    continue;
                }
                fn_1_AA38(bs, W(item, 0x130), 8);
                fn_1_AA38(bs, W(lbl_1_bss_36DB4, 0x18), 8);
                {
                    u32 a = W(lbl_1_bss_27C0, 0x78) * 1000u;
                    u32 b = W(P(lbl_1_bss_84C0, 0x10), 0xc);
                    fn_1_360E0(bs, a >= b ? a - b : 0, 0x18);
                }
                break;
            }
        }
    }

    // Tail: type 1 with subtype 8, type 4, and the default layout.
    type = S(obj, 0xC);
    if (type == 4) {
        s32 max = 0;
        s32 amax = 0;
        u8 f = 0;
        void* p27 = lbl_1_bss_27C0;
        sub = S(obj, 0x10);
        for (i = 0; i < count; i++) {
            void* item = arr[i];
            s32 v;
            if (B(item, 0x150) != 0) {
                tmp[i] = 0;
                continue;
            }
            if (sub == 0x11) {
                v = S(item, 0x134);
            } else if (sub == 0xe) {
                v = S(item, 0x12c);
            } else if (sub == 0xd) {
                v = S(p27, 0x74) - S(item, 0xe8);
            } else {
                v = S(item, 0xe0);
            }
            tmp[i] = v;
            if (max < v) {
                max = v;
                amax = i;
            }
        }
        for (j = 0; j < count; j++) {
            rank[j] = 0;
            for (k = 0; k < count; k++) {
                if (j != k && tmp[j] < tmp[k]) {
                    rank[j]++;
                }
            }
        }
        for (j = 0; j < count; j++) {
            u32 nxt = 1;
            for (k = 0; k < count; k++) {
                if (j != k && rank[j] == rank[k]) {
                    rank[k] += nxt;
                    nxt++;
                }
            }
        }
        for (k = 0; k < count; k++) {
            void* item = arr[k];
            u32 d;
            if (B(item, 0x150) != 0 || amax == k) {
                continue;
            }
            d = W(item, 0xdc);
            if (d != 0 && W(arr[amax], 0xdc) == d) {
                continue;
            }
            if (max > tmp[k]) {
                continue;
            }
            f = 1;
            break;
        }
        for (i = 0; i < count; i++) {
            void* item = arr[i];
            fn_1_360E0(bs, (u32)((s32)B(item, 0x8) - 1), 4);
            fn_1_360E0(bs, rank[i], 3);
            for (j = 0; j < count; j++) {
                u32 d4 = W(arr[j], 0xd4) * 4u;
                fn_1_360E0(bs, W(item, d4 + 0xec), 10);
                fn_1_360E0(bs, W(item, d4 + 0x10c), 10);
            }
            if (sub == 0x11) {
                fn_1_360E0(bs, W(item, 0x134), 10);
            }
            if (max > tmp[i]) {
                fn_1_360E0(bs, 2, 2);
            } else if (f) {
                fn_1_360E0(bs, 1, 2);
            } else {
                fn_1_360E0(bs, 0, 2);
            }
        }
        return;
    }

    if (type == 1 && sub == 8) {
        fn_1_360E0(bs, (u32)((s32)B(arr[0], 0x8) - 1), 5);
        fn_1_360E0(bs, W(P(arr[0], 0x7c), 0x6c), 0x14);
        return;
    }

    // Default layout: the count of the second table, then per entry its
    // index and key, and one value per table row.
    {
        s32 n2 = S(lbl_1_bss_27C0, 0x4c);
        fn_1_360E0(bs, (u32)n2, 4);
        for (i = 0; i < count; i++) {
            void* item = arr[i];
            u8 a = B(item, 0x8);
            s32 n = fn_1_57474(item);
            u8 f = fn_1_36264(obj, item);
            fn_1_360E0(bs, (u32)((s32)a - 1), 5);
            fn_1_360E0(bs, (u32)(n - 1), 4);
            bs_bit(bs, f);
            for (k = 0; k < n2; k++) {
                fn_1_360E0(bs, (u32)fn_1_A0150(P(item, 0x7c), k + 1), 0x14);
            }
        }
    }
}
