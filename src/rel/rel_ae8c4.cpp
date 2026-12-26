// REL unit .text 0xAE8C4..0xAE9F4 (auto/tu_0ae8c4).
// Intrusive singly-linked list: push-front, unlink, two virtual dispatch
// walks (vtable slots 8 and 0xC) and a two-field constructor. Reconstructed
// from build/GCNE7D/main_rel/asm/auto/tu_0ae8c4.s; names are local
// placeholders, only the offsets and slots are verified from retail.

struct Node;

struct NodeVt {
    char pad0[8];
    void (*slot8)(Node*, int);  // 0x8
    void (*slotC)(Node*, int);  // 0xC
};

struct Node {
    NodeVt* vt;  // 0x0
    Node* next;  // 0x4
};

struct List {
    void* field0;  // 0x0
    Node* first;   // 0x4
};

extern "C" {

void fn_1_AE8C4(List* list, Node* node) {
    node->next = list->first;
    list->first = node;
}

void fn_1_AE8D4(List* list, Node* node) {
    Node* it = list->first;
    if (it == node) {
        list->first = node->next;
    } else {
        while (it != 0) {
            if (it->next == node) {
                it->next = node->next;
                break;
            }
            it = it->next;
        }
    }
}

void fn_1_AE91C(List* list, int arg) {
    for (Node* it = list->first; it != 0; it = it->next) {
        it->vt->slot8(it, arg);
    }
}

void fn_1_AE978(List* list, int arg) {
    for (Node* it = list->first; it != 0; it = it->next) {
        it->vt->slotC(it, arg);
    }
}

void* fn_1_AE9D4(List* list, void* a, Node* b) {
    list->field0 = a;
    list->first = b;
    *(void**)((char*)list + 0x8) = 0;
    *(void**)((char*)list + 0xC) = 0;
    *(void**)((char*)list + 0x10) = 0;
    *(void**)((char*)list + 0x14) = 0;
    return list;
}

}
