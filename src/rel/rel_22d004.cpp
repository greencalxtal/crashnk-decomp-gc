// REL unit .text 0x22D004..0x22D0A0: find the index of the item in
// the list at arg0+0x14 whose +8 name (or the lbl_801FC674 fallback
// when null) strcmp-matches arg1; -1 when absent. The list and its
// count are reloaded on every iteration.

typedef signed long s32;

extern "C" int strcmp(const char* a, const char* b);
extern char* lbl_801FC674;

extern "C" s32 fn_1_22D004(void* arg0, const char* name) {
    s32 i = 0;
    s32 off = 0;
    for (;;) {
        char* list = *(char**)((char*)arg0 + 0x14);
        if (i >= *(s32*)(list + 8)) {
            return -1;
        }
        char* item = *(char**)(*(char**)(list + 0x10) + off);
        if (item != 0) {
            char* itemName = *(char**)(item + 8);
            if (itemName == 0) {
                itemName = lbl_801FC674;
            }
            if (strcmp(itemName, name) == 0) {
                return i;
            }
        }
        i++;
        off += 4;
    }
}
