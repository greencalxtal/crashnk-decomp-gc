// REL unit .text 0x21F474..0x21F574: fn_1_21F474, the per-object callback the
// VV traversals hand to fn_801361BC. Calls the base visitor fn_801362B8 with
// flag 0x200 of the node cleared when the node is of class lbl_80240390.

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_bss_5EB50;
extern void* lbl_8023F728;
extern void* lbl_1_bss_5E4E8;
extern void* lbl_80240390;
u8 fn_8005A5AC(void* obj, void* meta);
int fn_801362B8(void* node, void* arg);
}

struct VvNode {
    u8 pad0[0xE4];
    u32 flags;  // 0xE4
};

static inline void* castTo(void* obj, void* const& meta) {
    if (obj && fn_8005A5AC(obj, meta)) return obj;
    return 0;
}

extern "C" int fn_1_21F474(void* node, void* arg) {
    if (lbl_1_bss_5EB50 == 1) return fn_801362B8(node, arg);
    // retail casts both arguments and discards the results
    if (node) fn_8005A5AC(node, lbl_8023F728);
    if (arg) fn_8005A5AC(arg, lbl_1_bss_5E4E8);
    VvNode* typed = (VvNode*)castTo(node, lbl_80240390);
    int res;
    if (typed == 0) {
        res = fn_801362B8(node, arg);
    } else {
        u32 flags = typed->flags;
        typed->flags = flags & ~0x200;
        res = fn_801362B8(node, arg);
        typed->flags |= flags;
    }
    if (res == 2) return 2;
    return 0;
}
