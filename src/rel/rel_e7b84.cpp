// Calls one virtual method on each entry of the HUD object list.

struct Item {
    int unk0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
};

struct ItemList {
    char pad0[0x14];
    Item* items[200];
    int count; // 0x334
};

extern "C" void fn_1_E7B84(ItemList* list) {
    for (int i = 0; i < list->count; i++) {
        list->items[i]->v1C();
    }
}
