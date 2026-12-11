// REL unit .text 0x1FA524..0x1FA5F8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Runs two lists at +0x20 and +0x24 of the argument: every element of the
// first list gets vtable slot +0x9C with the first argument, then the result
// of fn_801362B8 is kept and the second list is handed to fn_80136080
// element by element. A one-shot global byte at lbl_1_bss_5A1F0 guards it.
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

struct List {
    char pad0[8];
    int count;      // 0x08
    char pad1[4];
    void** items;   // 0x10
};

struct VTable9C {
    char pad[0x9C];
    void (*slot)(void* self, void* arg);
};

extern "C" unsigned char lbl_1_bss_5A1F0;
extern "C" void* fn_801362B8(void* a, void* b);
extern "C" void fn_80136080(void* a, void* b);

extern "C" void* fn_1_1FA524(void* a, void* b) {
    if (lbl_1_bss_5A1F0 == 1) {
        return 0;
    }
    List* l1 = *(List**)((char*)b + 0x20);
    for (int i = 0; i < l1->count; i++) {
        void* e = l1->items[i];
        VTable9C* vt = *(VTable9C**)e;
        vt->slot(e, a);
    }
    void* result = fn_801362B8(a, b);
    List* l2 = *(List**)((char*)b + 0x24);
    for (int j = 0; j < l2->count; j++) {
        fn_80136080(a, l2->items[j]);
    }
    return result;
}
