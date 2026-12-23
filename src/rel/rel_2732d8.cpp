// REL unit .text 0x2732D8..0x2734DC region:
// fn_1_2732D8 resizes the 8-byte-element list at
// arg0 (+4 count, +8 data) to arg1: grow through
// fn_1_2632EC with a zero pair, shrink through
// fn_1_274530(list,begin,end).
// fn_1_273344 is a bounded random helper built on
// rand() (31-bit candidates, rejection sampling by
// bit width 15/30/other), returning a value in
// [0, arg0); arg0==1 returns 0, arg0==0 returns the
// raw 31-bit candidate.

typedef signed int s32;
typedef unsigned int u32;

extern s32 lbl_1_rodata_1AA18;

extern "C" {
void fn_1_2732D8(void* arg0, u32 arg1);
u32 fn_1_273344(s32 arg0);
void fn_1_2632EC(void* list, void* end, s32 one, void* item);
void fn_1_274530(void* list, void* begin, void* end);
u32 rand();
}

extern "C" void fn_1_2732D8(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        void* pair[2];
        pair[0] = 0;
        pair[1] = 0;
        fn_1_2632EC(arg0_,
                    *(char**)(arg0 + 8) + count * 8,
                    arg1 - count, pair);
        return;
    }
    if (arg1 < count) {
        char* data = *(char**)(arg0 + 8);
        fn_1_274530(arg0_, data + arg1 * 8, data + count * 8);
    }
}

static inline u32 rand31() {
    u32 v = rand() >> 13;
    v = (rand() << 2) | v;
    v = (rand() << 17) | v;
    return v;
}

extern "C" u32 fn_1_273344(s32 arg0) {
    s32 bits;
    if (arg0 == 1) {
        return 0;
    }
    if (arg0 == 0) {
        return rand31();
    }
    bits = 15;
    while (bits < 0x20 && (u32)arg0 > (1u << bits)) {
        s32 step = 0x20 - bits;
        s32 first = lbl_1_rodata_1AA18;
        if (!(step < first)) {
            step = first;
        }
        bits += step;
    }
    if (bits == 15) {
        u32 q = 0x8000u / (u32)arg0;
        u32 lim = q * (u32)arg0;
        u32 cand;
        do {
            cand = rand();
        } while (lim != 0 && cand >= lim);
        return cand / q;
    }
    if (bits == 30) {
        u32 q = 0x40000000u / (u32)arg0;
        u32 lim = q * (u32)arg0;
        u32 cand;
        do {
            u32 lo = rand();
            cand = (rand() << 15) | lo;
        } while (lim != 0 && cand >= lim);
        return cand / q;
    }
    {
        u32 q;
        u32 lim;
        u32 cand;
        if ((u32)arg0 & 1) {
            q = 0xFFFFFFFFu / (u32)arg0;
        } else {
            q = 0x80000000u / ((u32)arg0 >> 1);
        }
        lim = q * (u32)arg0;
        do {
            cand = rand31();
        } while (lim != 0 && cand >= lim);
        return cand / q;
    }
}
