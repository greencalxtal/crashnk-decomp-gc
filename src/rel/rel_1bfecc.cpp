// main_rel unit .text 0x1BFECC..0x1C11E0: node update (fn_1_1BFECC), list
// lookups (fn_1_1C014C, fn_1_1C0194, fn_1_1C022C), vtable dispatch helpers
// (fn_1_1C02C0, fn_1_1C0380), the 2-D rect hookup (fn_1_1C048C) and the big
// object-attach routine (fn_1_1C0594). Refcounts at +4 of every object; a
// zero count masked to 23 bits frees through fn_800590E4.
extern "C" {
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

struct Vec2f {
    float x;
    float y;
};
struct Msg3 {
    int type;
    int zero;
    unsigned int arg;
};

extern void* lbl_1_bss_4AA70;
extern void* lbl_1_bss_4AACC;
extern void* lbl_1_bss_4AB58;
extern void* lbl_1_bss_4ABB4;
extern void* lbl_1_bss_4FD8C;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_55818;
extern void* lbl_1_bss_502AC;
extern u32 lbl_80242864;
extern u8 lbl_1_data_25684[];
extern float lbl_1_rodata_170F0;

void fn_800590E4(void* p);
void* fn_1_1A29F0(void* self);
void* fn_1_1A2A14(void* obj);
void* fn_1_1A2A38(void* buf);
void* fn_1_1A2A68(void* x);
void fn_1_1C35F4(void* self, void* callback, void* arg);
void fn_1_1BDBC0(void);
void fn_1_1BDAAC(void);
void* fn_1_1C4D7C(void* x);
void fn_80112E94(void* a, void* b);
void fn_1_1CF1E4(void* obj, s32 v);
void fn_1_1D2BE4(void* obj);
u8 fn_1_1D36D8(void* obj, s32 flag);
void fn_1_1B011C(void* obj);
void fn_1_1D480C(void* a, void* b, s32 c);
void fn_1_1CABD0(void* a, void* b);
void* fn_8013672C(void* list, u32 index);
u8 fn_8005A5AC(void* obj, void* meta);
void* fn_801433D0(void* list, s32 index);
s32 fn_801433C0(void* list);
void fn_8005B9F8(void* list, void* value);
void* fn_8014880C(void* self);
void fn_8014B264(void* node, void* value);
void fn_1_1BE8E4(void* self);
void fn_1_1E3C4C(void* self);
void* fn_1_1BAB18(void* base, u32 n);
void* fn_1_1B18D4(void* obj);
void* fn_1_1B196C(void* obj);
void fn_1_1B8EB8(void* p);
void fn_1_1E39E8(void* a, void* b);
void fn_8014E830(void* image, const Vec2f* uv0, const Vec2f* uv1);
void fn_8014F1B4(void* node, Msg3* msg);
u8 fn_801486D8(void* obj);
void* fn_1_F765C(void* key);
void fn_1_1E4350(void* a, void* b);
void fn_1_1E4284(void* a, void* b, s32 c, float d);
void fn_80144ADC(void* a, void* b);
void fn_1_1E3DB0(void* a, void* b);
void fn_1_1A23D0(void* a, void* b, void* c, void* d, void* e);
void fn_1_1BC32C(void* list);
int strcmp(const char* a, const char* b);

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
static inline void vcall0(void* o, s32 off) {
    (*(void (**)(void*))((u8*)*(void**)o + off))(o);
}
static inline void vcall1(void* o, s32 off, s32 arg) {
    (*(void (**)(void*, s32))((u8*)*(void**)o + off))(o, arg);
}
// Picks a slot of a {cap, count, ..., items} list: append at count if there is
// room, else the first element nothing else references. Returns a new ref.
static void* list_acquire(u8* S) {
    s32 cap = *(s32*)S;
    s32 cnt = *(s32*)(S + 4);
    void** arr = *(void***)(S + 0xc);
    if (cnt < cap) {
        void* e = arr[cnt];
        *(s32*)(S + 4) = cnt + 1;
        rc_inc(e);
        return e;
    }
    for (s32 i = 0; i < cap; i++) {
        void* e = arr[i];
        if (e && (*(s32*)((u8*)e + 4) & 0x7FFFFF) == 1) {
            rc_inc(e);
            return e;
        }
    }
    return 0;
}

// Rebuilds the per-frame table of self: clears a byte per entry, then walks the
// 16-byte entries of the node table, recomputing the 4 bounds from the
// first-match sub-object's +8 value.
void fn_1_1BFECC(void* self) {
    void* r30 = fn_1_1A29F0(self);
    void* bufv = fn_1_1A2A14(r30);
    s32 count = *(s32*)((u8*)r30 + 8) / 4;
    void* r18 = fn_1_1A2A38(bufv);
    for (s32 i = 0; i < count; i++) ((u8*)bufv)[i] = 0;
    fn_1_1C35F4(self, (void*)fn_1_1BDBC0, &bufv);
    // Four-call chain on r18, then fn_80112E94(r18, result). The r3 seen by the
    // next fn_1_1A2A68 is whatever the void callee left; modelled as r18.
    void* x = fn_1_1C4D7C(r18);
    x = fn_1_1A2A68(x);
    x = fn_1_1C4D7C(x);
    x = fn_1_1A2A68(x);
    fn_80112E94(r18, x);
    void* r29 = fn_1_1A2A68(r18);

    s32 v2c = *(s32*)((u8*)self + 0x2c);
    s32 v30 = *(s32*)((u8*)self + 0x30);
    s32 v34 = *(s32*)((u8*)self + 0x34);
    s32 v38 = *(s32*)((u8*)self + 0x38);
    s32 r27 = v2c < 0 ? 0x10 : 7;
    s32 r26 = v30 < 0 ? 0x10 : 7;
    s32 r25 = 0xa;
    s32 r31 = v34 < 0 ? 0x10 : 7;
    s32 r24 = v38 < 0 ? 0x10 : 6;

    u8* base = *(u8**)((u8*)r30 + 0x10);
    for (s32 k = 0; k < count; k++) {
        if (!((u8*)bufv)[k]) continue;
        u8* ent = base + 16 * k;
        void* e0 = *(void**)(ent + 0);
        void* e1 = *(void**)(ent + 4);
        void* e2 = *(void**)(ent + 8);
        void* e3 = *(void**)(ent + 0xc);
        void* sub = fn_8013672C(e0, 0);
        s32 v18 = *(s32*)(*(u8**)((u8*)sub + 0xc) + 8);
        if (v18 < r27) {
            fn_1_1CF1E4(r29, v2c);
            r27 = 0x10;
        }
        if (v18 < r26) {
            fn_1_1D2BE4(r29);
            r26 = 0x10;
        }
        if (v18 < r25) {
            if (fn_1_1D36D8(r29, 0)) r25 = 0x10;
        }
        if (v18 < r24) {
            fn_1_1B011C(r29);
            r24 = 0x10;
        }
        fn_80112E94(r29, e1);
        fn_1_1C4D7C(e1);
        fn_80112E94(e1, e2);
        fn_1_1C4D7C(e2);
        fn_80112E94(e2, e3);
    }
    if (r27 < 0x10) fn_1_1CF1E4(r29, v2c);
    if (r26 < 0x10) fn_1_1D2BE4(r29);
    if (r25 < 0x10) fn_1_1D36D8(r29, 1);
    if (r31 < 0x10) fn_1_1D480C(lbl_1_bss_53058, r29, v34);
    if (r24 < 0x10) fn_1_1B011C(r29);
    fn_1_1CABD0(lbl_1_bss_4FD8C, r29);
}

// Index of the first list element equal to key, or -1.
s32 fn_1_1C014C(void* self, u32 key) {
    u8* node = *(u8**)((u8*)self + 0x10);
    u8* desc = *(u8**)(node + 0x30);
    s32 n = *(s32*)(desc + 8);
    u32* items = *(u32**)(desc + 0x10);
    for (s32 i = 0; i < n; i++) {
        if (items[i] == key) return i;
    }
    return -1;
}

// First element of the list whose name at +0x38 equals name and which passes
// fn_8005A5AC against lbl_1_bss_4AA70.
void* fn_1_1C0194(void* self, const char* name) {
    s32 n = fn_801433C0(self);
    for (s32 i = 0; i < n; i++) {
        void* item = fn_801433D0(self, i);
        if (fn_8005A5AC(item, lbl_1_bss_4AA70) && strcmp((const char*)((u8*)item + 0x38), name) == 0) return item;
    }
    return 0;
}

// The target-th element (0-based) among those passing fn_8005A5AC.
void* fn_1_1C022C(void* self, s32 target) {
    s32 n = fn_801433C0(self);
    s32 seen = 0;
    for (s32 i = 0; i < n; i++) {
        void* item = fn_801433D0(self, i);
        if (fn_8005A5AC(item, lbl_1_bss_4AA70)) {
            if (seen == target) return item;
            seen++;
        }
    }
    return 0;
}

// Sets the object at self+0x34 (+0xc) to val for one vtable call (slot 0x78),
// then re-enters the list update. The retail index search over the node's
// array only computes a value nothing reads, so it is not repeated here.
void fn_1_1C02C0(void* self, u32 val, void* v) {
    if (val == 0) {
        void* t = fn_8014880C(self);
        fn_8014B264(*(void**)((u8*)t + 0xc), (void*)0);
        return;
    }
    void* o = *(void**)(*(u8**)((u8*)self + 0x34) + 0xc);
    void* saved = *(void**)((u8*)o + 0x10);
    *(void**)((u8*)o + 0x10) = v;
    vcall0(o, 0x78);
    *(void**)((u8*)o + 0x10) = saved;
    void* t = fn_8014880C(self);
    fn_8014B264(*(void**)((u8*)t + 0xc), (void*)val);
}

// Only acts when the state byte at +0x24 is 1; always clears it afterwards.
// Same dead index search as fn_1_1C02C0 (its result is never read).
void fn_1_1C0380(void* self) {
    if (*(s32*)((u8*)self + 0x24) == 1) {
        u8* node = *(u8**)((u8*)self + 0x10);
        u8* desc = *(u8**)(node + 0x30);
        s32 idx = *(s32*)((u8*)self + 0x28);
        void** items = *(void***)(desc + 0x10);
        void* v29 = items[idx];
        void* v6 = *(void**)((u8*)self + 0x2c);
        if (v29 == 0) {
            void* t = fn_8014880C(self);
            fn_8014B264(*(void**)((u8*)t + 0xc), (void*)0);
        } else {
            void* o = *(void**)(*(u8**)((u8*)self + 0x34) + 0xc);
            void* saved = *(void**)((u8*)o + 0x10);
            *(void**)((u8*)o + 0x10) = v6;
            vcall0(o, 0x78);
            *(void**)((u8*)o + 0x10) = saved;
            void* t = fn_8014880C(self);
            fn_8014B264(*(void**)((u8*)t + 0xc), v29);
        }
        fn_1_1C35F4(*(void**)((u8*)self + 0x18), (void*)fn_1_1BDAAC, (void*)0);
    }
    *(s32*)((u8*)self + 0x24) = 0;
    fn_1_1BE8E4(self);
}

// Attaches the rect of the object found under self+0x34 to the image at
// obj+8, when the type tag matches lbl_80242864 and the flag at +0x28 is set.
void fn_1_1C048C(void* self, void* ev) {
    fn_1_1E3C4C(self);
    if (*(u32*)((u8*)ev + 8) != lbl_80242864) return;
    u8* r30 = *(u8**)((u8*)self + 0x34);
    if (!r30 || *(u32*)(r30 + 0x28) == 0) return;
    u8* s8 = *(u8**)((u8*)self + 8);
    u8* d20 = *(u8**)(s8 + 0x20);
    void* base = s8[0x24] ? *(void**)(*(u8**)(d20 + 0x2c) + 0x54) : *(void**)(*(u8**)(d20 + 0x2c) + 0x44);
    void* r29 = fn_1_1BAB18(base, 0x200);
    void* a = fn_1_1B18D4(r29);
    void* m = fn_1_1B196C(r29);
    fn_1_1B8EB8(r29);
    if (a) fn_1_1E39E8(r30, a);
    if (m) {
        float* rr = (float*)m;
        Vec2f uv0 = {rr[0], rr[3]};
        Vec2f uv1 = {rr[2], rr[1]};
        fn_8014E830(*(void**)(r30 + 8), &uv0, &uv1);
    }
}

// The big attach routine. Four list slots are acquired from the global pool at
// lbl_502AC (+0x1e4, +0x1f8, +0x20c, +0x220, +0x234, +0x248); the global is
// re-read once here (shortcut: it does not change during the call).
void fn_1_1C0594(void* self, void* a, void* b, void* key, void* c) {
    u8* P = (u8*)lbl_1_bss_502AC;
    void* L20 = list_acquire(P + 0x1e4);
    *(void**)((u8*)L20 + 0x2c) = a;
    void* X = fn_1_F765C(key);
    fn_1_1E4350(L20, X);
    fn_1_1E4284(L20, (void*)lbl_1_data_25684, 0, lbl_1_rodata_170F0);

    void* L1C = list_acquire(P + 0x1f8);
    fn_80144ADC(L1C, L20);
    rc_inc(b);
    rc_dec(*(void**)((u8*)L1C + 0xc));
    *(void**)((u8*)L1C + 0xc) = b;

    void* r29 = *(void**)((u8*)L20 + 8);
    void* L18 = list_acquire(P + 0x20c);

    void* XL = *(void**)((u8*)X + 0x14);
    s32 nn = *(s32*)((u8*)XL + 8);
    void** items = *(void***)((u8*)XL + 0x10);
    for (s32 i = 0; i < nn; i++) fn_8005B9F8(*(void**)((u8*)L18 + 0x20), items[i]);

    void* L14 = list_acquire(P + 0x220);
    vcall1(L14, 0x74, 0);
    fn_8005B9F8(*(void**)((u8*)L18 + 0x20), L14);

    if (c && *(void**)((u8*)c + 0x30)) {
        void* L10 = list_acquire(P + 0x234);
        void* Lc = list_acquire(P + 0x248);
        void* L8 = list_acquire(P + 0x248);
        fn_80112E94(L10, Lc);
        fn_80112E94(Lc, L8);
        fn_80112E94(L8, r29);
        r29 = L10;
        rc_inc(L10);
        rc_dec(*(void**)((u8*)c + 0x70));
        *(void**)((u8*)c + 0x70) = L10;
        rc_dec(L8);
        rc_dec(Lc);
        rc_dec(L10);
    }

    fn_1_1A23D0(L1C, r29, L18, *(void**)((u8*)L1C + 0x10), *(void**)((u8*)a + 0x18));
    fn_1_1E3DB0(self, L1C);
    u8* r24 = *(u8**)((u8*)L1C + 8);
    if (*(float*)(r24 + 0x18) == lbl_1_rodata_170F0) {
        *(float*)(r24 + 0x18) = lbl_1_rodata_170F0;
        *(float*)(r24 + 0x1c) = lbl_1_rodata_170F0;
        *(float*)(r24 + 0x20) = lbl_1_rodata_170F0;
        *(float*)(r24 + 0x24) = lbl_1_rodata_170F0;
        vcall0(r24, 0x54);
    }
    if (fn_8005A5AC(r24, lbl_1_bss_55818)) {
        rc_inc(L1C);
        rc_dec(*(void**)((u8*)self + 0x30));
        *(void**)((u8*)self + 0x30) = L1C;
    } else if (fn_8005A5AC(r24, lbl_1_bss_4ABB4)) {
        rc_inc(L1C);
        rc_dec(*(void**)((u8*)self + 0x34));
        *(void**)((u8*)self + 0x34) = L1C;
    } else if (fn_8005A5AC(r24, lbl_1_bss_4AB58)) {
        rc_inc(L1C);
        rc_dec(*(void**)((u8*)self + 0x38));
        *(void**)((u8*)self + 0x38) = L1C;
    }
    rc_dec(L14);
    rc_dec(L18);
    rc_dec(L1C);
    rc_dec(L20);
}
}
