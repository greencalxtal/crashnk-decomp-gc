// REL unit .text 0x1A1810..0x1A1BF0 (GUI, front-end screens): one function.
//
// fn_1_1A1810 (992 B): command interpreter. cmd->op selects one of 13 cases
// (jump table jumptable_1_data_248F0). Most cases first check the optional
// pointer cmd->a with fn_1_1B06CC(cmd->a, ctx->arr) and return 0 when it
// refuses. Case 0 is a search over the rule records of ctx->arr; case 7 swaps
// a refcounted reference held at +0x3C of the object from fn_1_1A2CC4.
// Return values: 1 for the flag-setting cases, 0 otherwise.
//
// EQUIVALENT, not matching: same calls, argument values, offsets, refcount
// operations and branch structure as build/GCNE7D/main_rel/asm/auto/tu_1a1810.s.
// The case bodies are in the retail address order and inline, so the call
// sequence lines up. Register allocation and the frame layout differ.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_1B1A94(u32 mask);
u8 fn_1_1B06CC(void* a, void* b);
void fn_1_1B03F4(u32 v);
void fn_1_1B045C(u32 v);
u32 fn_1_1A0CB8(s32 idx, void* arg);
void fn_1_1BA114(void* p);
void fn_1_1A6530(void* p, u32 z);
void fn_1_1A2EDC(u32 a, u32 b, u32 c);
void fn_1_1A3020(void);
void fn_1_1A3124(u32 v);
void* fn_1_1A2CC4(void);
void* fn_1_1C022C(void* a, u32 b);
void fn_1_1A6BD8(void* pp);
void fn_800590E4(void* p);
}

// Command: op +0, then a/b/c at +4/+8/+0xC. The rule of case 0 is the 12 bytes
// at +4 (kind, key, value), so a/b/c double as its fields.
struct Cmd {
    u32 op;
    u32 a;
    u32 b;
    u32 c;
};

// Context: arr +0 (Array of 12-byte records), counter +4, flag +8.
struct Ctx {
    void* arr;
    u32 counter;
    u8 flag;
};

// Record of ctx->arr: key +0, value +4, flag byte +8 (12 bytes).
struct Rec12 {
    u32 key;
    u32 val;
    u8 used;
};

struct Array {
    u8 pad0[4];
    Rec12* base;
    u8 pad8[8];
    s32 count;
};

// Refcounted holder: rc +4, reference +0x3C.
struct Holder {
    u32 w0;
    u32 rc;
    u8 pad8[0x34];
    Holder* ref;
};

// Guard shared by most cases: a non-null cmd->a must pass fn_1_1B06CC.
// Written as an expression, not a helper, so the call sequence stays as retail.
#define GUARD(cmd, ctx) ((cmd)->a == 0 || fn_1_1B06CC((void*)(cmd)->a, (ctx)->arr) != 0)

// Decrement a refcount; free through fn_800590E4 when the low 23 bits reach 0.
#define RELEASE(p)                                 \
    do {                                           \
        (p)->rc -= 1;                              \
        if (((p)->rc & 0x007FFFFF) == 0) {         \
            fn_800590E4(p);                        \
        }                                          \
    } while (0)

// fn_1_1A1810 (0x1A1810, 992 bytes).
extern "C" u32 fn_1_1A1810(Cmd* cmd, Ctx* ctx) {
    ctx->counter += 1;
    switch (cmd->op) {
    case 9:
        fn_1_1B1A94(cmd->a);
        return 0;
    case 10:
        if (!GUARD(cmd, ctx)) {
            return 0;
        }
        fn_1_1B03F4(cmd->b);
        return 0;
    case 11:
        if (!GUARD(cmd, ctx)) {
            return 0;
        }
        fn_1_1B045C(cmd->b);
        return 0;
    case 8:
        ctx->counter = (u32)-(s32)ctx->counter;
        return 1;
    case 0: {
        // Rule records: kind 1 updates the first matching key; kind 0 pairs a
        // pending record (same key as the rule) with the record keyed by the
        // rule's value and copies its value across.
        Array* arr = (Array*)ctx->arr;
        s32 rule_kind = (s32)cmd->a;
        u32 rule_key = cmd->b;
        u32 rule_val = cmd->c;
        u8 pending = 0;
        u32 pending_val = 0;
        Rec12* pending_rec = 0;
        u8 pending_set = 0;
        for (s32 i = 0; i < arr->count; i++) {
            Rec12* rec = &arr->base[i];
            if (rule_kind == 1) {
                if (rec->key == rule_key) {
                    rec->val = rule_val;
                    rec->used = 1;
                    break;
                }
                continue;
            }
            if (rule_kind != 0) {
                continue;
            }
            if (rec->key == rule_key) {
                pending_rec = rec;
                pending_set = 1;
                if (pending != 0) {
                    rec->val = pending_val;
                    rec->used = 1;
                    break;
                }
            }
            if (rec->key != rule_val) {
                continue;
            }
            if (rec->used == 0) {
                break;
            }
            pending = 1;
            pending_val = rec->val;
            if (pending_set == 0) {
                continue;
            }
            pending_rec->val = rec->val;
            pending_rec->used = 1;
            break;
        }
        return 0;
    }
    case 1:
        fn_1_1A0CB8((s32)cmd->a, ctx->arr);
        return 0;
    case 4:
        if (!GUARD(cmd, ctx)) {
            return 0;
        }
        fn_1_1A2EDC(0, 0, 0);
        ctx->flag = 1;
        return 1;
    case 12:
        if (!GUARD(cmd, ctx)) {
            return 0;
        }
        fn_1_1A2EDC(0, 1, 0);
        ctx->flag = 1;
        return 1;
    case 5:
        if (!GUARD(cmd, ctx)) {
            return 0;
        }
        fn_1_1A3020();
        ctx->flag = 1;
        return 1;
    case 6:
        if (!GUARD(cmd, ctx)) {
            return 0;
        }
        fn_1_1A3124(cmd->b);
        ctx->flag = 1;
        return 1;
    case 7: {
        // Retarget the holder's reference (both sides refcounted), then drop
        // the local reference taken through fn_1_1A6BD8.
        Holder* h = (Holder*)fn_1_1A2CC4();
        if (h == 0) {
            return 0;
        }
        Holder* nref = (Holder*)fn_1_1C022C(h, cmd->b);
        if (nref != 0) {
            nref->rc += 1;
        }
        if (h->ref != 0) {
            RELEASE(h->ref);
        }
        h->ref = nref;
        h->rc += 1;
        Holder* local = h;
        fn_1_1A6BD8(&local);
        if (local != 0) {
            RELEASE(local);
        }
        return 0;
    }
    case 3:
        fn_1_1A6530((void*)cmd->a, 0);
        return 0;
    case 2:
        fn_1_1BA114(&cmd->a);
        return 0;
    default:
        return 0;
    }
}
