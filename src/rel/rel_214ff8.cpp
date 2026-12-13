// REL unit .text 0x214FF8..0x215128: call vtable slot +0x40 on
// every item of the list at arg0+0x18, release every item, zero the
// item array and count, then release the holder at arg0+0x14 and
// clear it.

typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" void fn_1_214FF8(void* arg0) {
    char* p = (char*)arg0;
    char* list = *(char**)(p + 0x18);
    s32 count = *(s32*)(list + 8);
    void** items = *(void***)(list + 0x10);
    for (s32 i = 0; i < count; i++) {
        void* item = items[i];
        ((void (**)(void*))*(void**)item)[0x40 / 4](item);
    }
    for (s32 i = 0; i < count; i++) {
        RefObj* item = (RefObj*)items[i];
        if (item != 0) {
            item->refs--;
            if ((item->refs & 0x7FFFFF) == 0) fn_800590E4(item);
        }
    }
    s32 n = *(s32*)(list + 8);
    s32 off = 0;
    s32 ctr = n;
    if (n > 0) {
        do {
            items[off / 4] = 0;
            off += 4;
            ctr--;
        } while (ctr != 0);
    }
    *(s32*)(list + 8) = 0;
    RefObj* holder = *(RefObj**)(p + 0x14);
    if (holder != 0) {
        holder->refs--;
        if ((holder->refs & 0x7FFFFF) == 0) fn_800590E4(holder);
    }
    *(void**)(p + 0x14) = 0;
}
