// main_rel unit .text 0x1BF924..0x1BFEA8: list rebuild (fn_1_1BF924) and its
// helpers. Refcounts live at +4 of every object; zero (masked to 23 bits)
// frees through fn_800590E4. Lists are {cap, count, ..., items at +0x10}.
struct Msg3 {
    int type;
    int zero;
    unsigned int arg;
};

extern "C" {
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern void* lbl_1_bss_4C070;
extern void* lbl_1_bss_4AA70;
extern void* lbl_1_bss_4AACC;
extern u32 lbl_80242864;

void fn_800590E4(void* p);
s32 fn_801433C0(void* list);
void* fn_801433D0(void* list, s32 index);
void fn_8014339C(void* list, s32 index);
void fn_80143354(void* list, void* item);
void fn_80143378(void* list, void* item);
void fn_1_1BC32C(void* list);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8014F1B4(void* node, Msg3* msg);
u8 fn_801486D8(void* obj);

static inline void rc_inc(void* p) {
    if (p) ++*(s32*)((u8*)p + 4);
}
static inline void rc_dec(void* p) {
    if (p) {
        s32* rc = (s32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

void fn_1_1BFBC8(void* self, void** slot) {
    void* list = *(void**)((u8*)*(void**)((u8*)self + 0xc) + 0xa4);
    rc_inc(list);
    fn_80143354(list, *slot);
    rc_dec(list);
}

void fn_1_1BFC38(void* self, void** slot) {
    void* list = *(void**)((u8*)*(void**)((u8*)self + 0xc) + 0xa4);
    rc_inc(list);
    fn_80143378(list, *slot);
    rc_dec(list);
}

// Rebuilds the list under *arg: the two global lists are re-read, every
// element of *arg whose flagged sub-object (+0x10, byte +0x24) is set gets
// its message handler called, then fn_1_1BC32C runs.
s32 fn_1_1BF924(void* self, void** arg) {
    void* a = *(void**)lbl_1_bss_4C070;
    rc_inc(a);
    void* b = *(void**)lbl_1_bss_4C070;
    rc_inc(b);
    void* c = b;
    rc_inc(c);
    fn_1_1BFC38(self, &c);
    rc_dec(c);

    s32 n = fn_801433C0(a);
    for (s32 i = 0; i < n; i++) fn_8014339C(a, n - i - 1);
    fn_80143354(a, *arg);

    void* d = b;
    rc_inc(d);
    fn_1_1BFBC8(self, &d);
    rc_dec(d);

    for (s32 k = 0; k < fn_801433C0(*arg); k++) {
        void* item = fn_801433D0(*arg, k);
        if (!fn_8005A5AC(item, lbl_1_bss_4AA70)) continue;
        u8* node = *(u8**)((u8*)item + 0x10);
        u8* desc = *(u8**)(node + 0x30);
        s32 cnt = *(s32*)(desc + 8);
        for (s32 j = 0; j < cnt; j++) {
            u8* desc2 = *(u8**)(node + 0x30);
            void* elem = ((void**)*(void**)(desc2 + 0x10))[j];
            if (!fn_8005A5AC(elem, lbl_1_bss_4AACC)) continue;
            u8* e = (u8*)elem;
            if (!e[0x6e]) continue;
            u8* sub = *(u8**)(e + 0x10);
            if (!sub[0x24]) continue;
            e[0x6d] = 0;
            sub[0x24] = 0;
            Msg3 msg = {2, 0, lbl_80242864};
            fn_8014F1B4(sub, &msg);
        }
    }

    fn_1_1BC32C(*arg);
    rc_dec(b);
    rc_dec(a);
    return 1;
}

// Scans the 4 slots at self+0x6c and returns the element with index `want`
// among the ones that pass the test; `start` walks towards `end` (flag selects
// the direction). Returns the element or 0 (retail returns the just-released
// pointer on the found path, reproduced as-is).
void* fn_1_1BFCA8(void* self, s32 start, s32 want, u8 flag, s32 skip) {
    u8* node = *(u8**)((u8*)self + 0x10);
    u8* desc = *(u8**)(node + 0x30);
    s32 n = *(s32*)(desc + 8);
    s32 step = flag ? 1 : -1;
    s32 end = flag ? n : -1;
    void* local = 0;
    s32 count = 0;
    if (start < 0 || start >= n) return 0;
    void** items = *(void***)(desc + 0x10);
    for (s32 i = start; i != end; i += step) {
        void* item = items[i];
        rc_inc(item);
        rc_dec(local);
        local = item;
        u8 ok;
        if (!fn_801486D8(item)) {
            ok = 0;
        } else if (skip == -1) {
            ok = 1;
        } else {
            ok = 1;
            for (s32 k = 0; k < 4; k++) {
                if (k == skip) continue;
                if (item == *(void**)((u8*)self + 0x6c + 4 * k)) {
                    ok = 0;
                    break;
                }
            }
        }
        if (ok) {
            if (count == want) {
                rc_dec(local);
                return local;
            }
            count++;
        }
    }
    rc_dec(local);
    return 0;
}
}
