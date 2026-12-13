// REL unit .text 0x1D259C..0x1D2B78 (from tu_1d259c).
//
// fn_1_1D259C(void): obj = *(*lbl_1_bss_4C070+0x50); if obj &&
//   slot1C(obj) byte != 0 (via *(obj+4) table): slot14(obj);
//   slotC(obj); return 0.
// fn_1_1D2620(void): r31 = &lbl_1_data_271A8 kept. tmp =
//   fn_1_1A2CC4(r31); r19 = *( *(tmp+0x3C) + 0x10 ); list30 =
//   *(r19+0x30); count = *(list30+8) cached. Loop i: entry =
//   *(list30->items[i]) (list30/items reloaded each iteration);
//   if (*(u8*)(*(entry+0x10)+0xC) == 0 && found == -1) count0++;
//   if fn_80148708(entry) != 0: found = i. (entry is passed in r3;
//   entry and entry+0x10 are dereferenced without null checks in
//   retail.) *(271A8+0x1A8) = (found - count0) - ceil(
//   *(517B4entry+4)/2) where entry = &517B4 + *(271A8+0xBC)*0x70
//   (srawi+addze = C division). idx = *(271A8+0x1A4); while idx<0:
//   idx += *(1A0); *(1A4)=idx; idx %= *(1A0); *(1A4)=idx. Then the
//   signed-distance walk toward idx (double-magic abs via stack
//   double 0x4330/2^52 in retail): if old1A8 > idx: cur=old1A8 -
//   mod repeatedly, tracking min abs(cur-idx) (best seeded with
//   old1A8-idx), finally *(1A8) = cur, then cur+mod; if old1A8 <
//   idx: mirror with cur += mod, finally *(1A8) = cur-mod.
//   If *(271A8+0xC0) != 2: return 0. Else: g = *lbl_1_bss_1ED2C;
//   fn_1_4B4AC(271A8+0x4B8, 0); r24 = fn_1_1D1D5C(<4B4AC result in
//   r3>); flag = fn_8003D81C(271A8+0x4C4,
//   fn_1_4B4AC(271A8+0x4D0,0)) != 0; rec = fn_1_80004(g, 2, r24, 0);
//   fn_1_13A2DC(*519E4, 0x10, 271A8+0x4D8, time/60000,
//   (time/1000)%60, (time/10)%100, 0x3C, time/1000) where time =
//   *(rec+0x14) (all unsigned div/mod, 60000 via 0x10000-0x15A0);
//   fn_1_4B730(*(271A8+0x390), *519E4);
//   fn_1_13A2DC(*519E4+0x10, 0x10, rec+4);
//   fn_1_4B730(*(271A8+0x3A0), *519E4+0x10);
//   str = switch (*(rec+0)) 0..15 -> 271A8+2C0/2C8/2D4/2DC/2E4/2F0/
//   2F8/300/308/314/31C/324/32C/334/338/33C, default +2C0 (jumptable
//   order from asm blocks: case2=+2D4, case3=+2DC -- draft swapped
//   them); fn_1_13A2DC(*519E4+0x20, 0x10, str);
//   fn_1_4B730(*(271A8+0x3B0), *519E4+0x20); then 5 iterations
//   (byte offsets 0x30,0x40,... in *519E4 buffer; dest slots at
//   271A8+0x3DC/+0x440/+0x4A4 + i*4): rec2 = fn_1_80004(g, flag,
//   r24, i); same three format/set pairs; return 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_data_271A8[];
extern char lbl_1_bss_517B4[];
extern void* lbl_1_bss_519E4;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_4C070;
void* fn_1_1A2CC4(void* a);
u8 fn_80148708(void* a);
s32 fn_1_4B4AC(void* a, s32 b);
s32 fn_1_1D1D5C(void* a);
s32 fn_8003D81C(void* a, void* b);
void* fn_1_80004(void* a, s32 b, void* c, u32 d);
void fn_1_13A2DC(void* a, s32 b, void* c, ...);
void fn_1_4B730(void* a, void* b);
}

#define G271(off) (*(s32*)(lbl_1_data_271A8 + (off)))

static inline void callViaVoid(void* via, s32 slot, void* obj) {
    ((void (*)(void*))*(void**)((char*)via + slot))(obj);
}

static inline u8 callViaByte(void* via, s32 slot, void* obj) {
    return ((u8 (*)(void*))*(void**)((char*)via + slot))(obj);
}

extern "C" s32 fn_1_1D259C(void) {
    void* obj = *(void**)((char*)lbl_1_bss_4C070 + 0x50);

    if (obj != 0) {
        void* via = *(void**)((char*)obj + 4);
        if (callViaByte(via, 0x1C, obj) != 0) {
            callViaVoid(via, 0x14, obj);
            callViaVoid(via, 0xC, obj);
        }
    }
    return 0;
}

static char* strFor259c(s32 v, char* base) {
    switch (v) {
    case 0: return base + 0x2C0;
    case 1: return base + 0x2C8;
    case 2: return base + 0x2D4;
    case 3: return base + 0x2DC;
    case 4: return base + 0x2E4;
    case 5: return base + 0x2F0;
    case 6: return base + 0x2F8;
    case 7: return base + 0x300;
    case 8: return base + 0x308;
    case 9: return base + 0x314;
    case 10: return base + 0x31C;
    case 11: return base + 0x324;
    case 12: return base + 0x32C;
    case 13: return base + 0x334;
    case 14: return base + 0x338;
    case 15: return base + 0x33C;
    default: return base + 0x2C0;
    }
}

extern "C" s32 fn_1_1D2620(void) {
    char* g271 = lbl_1_data_271A8;
    void* tmp19;
    s32 found = -1;
    s32 count0 = 0;
    s32 i;
    s32 off = 0;
    s32 count;
    s32 idx;
    s32 old;

    tmp19 = *(void**)((char*)fn_1_1A2CC4(g271) + 0x3C);
    tmp19 = *(void**)((char*)tmp19 + 0x10);
    count = *(s32*)((char*)*(void**)((char*)tmp19 + 0x30) + 8);
    for (i = 0; i < count; i++) {
        void* list30 = *(void**)((char*)tmp19 + 0x30);
        void* items = *(void**)((char*)list30 + 0x10);
        void* entry = *(void**)((char*)items + off);
        void* entrySub = *(void**)((char*)entry + 0x10);

        if (*(u8*)((char*)entrySub + 0xC) == 0 && found == -1) {
            count0++;
        }
        if (fn_80148708(entry) != 0) {
            found = i;
        }
        off += 4;
    }
    idx = G271(0x1A4);
    G271(0x1A8) = (found - count0) -
                  (*(s32*)((char*)lbl_1_bss_517B4 + G271(0xBC) * 0x70 + 4) / 2);
    while (idx < 0) {
        idx += G271(0x1A0);
    }
    G271(0x1A4) = idx;
    idx = idx % G271(0x1A0);
    G271(0x1A4) = idx;
    old = G271(0x1A8);
    if (old > idx) {
        s32 best = old - idx;
        s32 cur = old;

        for (;;) {
            s32 d;
            cur -= G271(0x1A0);
            d = cur - idx;
            if ((f32)d < 0.0f) {
                d = -d;
            }
            if (d < best) {
                best = d;
                continue;
            }
            break;
        }
        G271(0x1A8) = cur;
        G271(0x1A8) = cur + G271(0x1A0);
    } else if (old < idx) {
        s32 best = idx - old;
        s32 cur = old;

        for (;;) {
            s32 d;
            cur += G271(0x1A0);
            d = cur - idx;
            if ((f32)d < 0.0f) {
                d = -d;
            }
            if (d < best) {
                best = d;
                continue;
            }
            break;
        }
        G271(0x1A8) = cur;
        G271(0x1A8) = cur - G271(0x1A0);
    }
    if (G271(0xC0) != 2) {
        return 0;
    }
    {
        void* g = lbl_1_bss_1ED2C;
        s32 r24;
        s32 flag;
        void* rec;
        u32 time;
        char* bufBase;
        s32 boff;
        s32 i2;
        s32 doff;

        r24 = fn_1_1D1D5C((void*)fn_1_4B4AC(g271 + 0x4B8, 0));
        flag = fn_8003D81C(g271 + 0x4C4, (void*)fn_1_4B4AC(g271 + 0x4D0, 0)) != 0;
        rec = fn_1_80004(g, 2, (void*)(u32)r24, 0);
        time = *(u32*)((char*)rec + 0x14);
        fn_1_13A2DC(lbl_1_bss_519E4, 0x10, g271 + 0x4D8,
                    time / 60000U, (time / 1000U) % 60U,
                    (time / 10U) % 100U, 0x3C, time / 1000U);
        fn_1_4B730(*(void**)(g271 + 0x390), lbl_1_bss_519E4);
        fn_1_13A2DC((char*)lbl_1_bss_519E4 + 0x10, 0x10, (char*)rec + 4);
        fn_1_4B730(*(void**)(g271 + 0x3A0), (char*)lbl_1_bss_519E4 + 0x10);
        fn_1_13A2DC((char*)lbl_1_bss_519E4 + 0x20, 0x10,
                    strFor259c(*(s32*)rec, g271));
        fn_1_4B730(*(void**)(g271 + 0x3B0), (char*)lbl_1_bss_519E4 + 0x20);
        boff = 0x30;
        doff = 0;
        for (i2 = 0; i2 < 5; i2++) {
            void* rec2 = fn_1_80004(g, flag, (void*)(u32)r24, (u32)i2);
            u32 t2 = *(u32*)((char*)rec2 + 0x14);

            fn_1_13A2DC((char*)lbl_1_bss_519E4 + boff, 0x10, g271 + 0x4D8,
                        t2 / 60000U, (t2 / 1000U) % 60U,
                        (t2 / 10U) % 100U, 0x3C, t2 / 1000U);
            fn_1_4B730(*(void**)(g271 + 0x3DC + doff),
                       (char*)lbl_1_bss_519E4 + boff);
            boff += 0x10;
            fn_1_13A2DC((char*)lbl_1_bss_519E4 + boff, 0x10, (char*)rec2 + 4);
            fn_1_4B730(*(void**)(g271 + 0x440 + doff),
                       (char*)lbl_1_bss_519E4 + boff);
            boff += 0x10;
            fn_1_13A2DC((char*)lbl_1_bss_519E4 + boff, 0x10,
                        strFor259c(*(s32*)rec2, g271));
            fn_1_4B730(*(void**)(g271 + 0x4A4 + doff),
                       (char*)lbl_1_bss_519E4 + boff);
            boff += 0x10;
            doff += 4;
        }
    }
    return 1;
}
