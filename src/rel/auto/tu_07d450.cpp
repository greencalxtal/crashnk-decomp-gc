// main_rel unit .text 0x7D450-0x7D48C
typedef signed int s32;

struct Counts {
    s32 unk0;
    s32 unk4;
    s32 count[11]; // 0x08, entries 1..10
};

extern "C" s32 fn_1_7D450(Counts* c, s32 idx) {
    return c->count[idx];
}

extern "C" s32 fn_1_7D460(Counts* c) {
    s32 sum = 0;
    for (s32 i = 10; i > 0; i--) {
        sum += c->count[i];
    }
    return sum;
}
