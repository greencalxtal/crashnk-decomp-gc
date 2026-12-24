// REL unit .text 0x4E350..0x4E498 (tu_04e350): removes the nodes of the item
// list whose item pointer equals arg (each one is moved to the list tail),
// then clears arg from the four 0x14-byte slots of the owner.
//
// EQUIVALENT, not matching: behaviour taken from the retail instructions;
// register allocation and scheduling not compared.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct ListNode {
    ListNode* next;   // +0
    ListNode* prev;   // +4
    void* item;       // +8
};

// Intrusive list header (see tu_04dac4): +0 allocator, +4 element,
// +8 head, +0xC tail, +0x10 end sentinel, +0x14 count.
struct ListHdr {
    void* alloc;
    void* elem;
    ListNode* head;
    ListNode* tail;
    void* end;
    s32 count;
};

extern "C" {
void fn_1_4E088(void* out, void* list);
void fn_1_1B804(void* out, void* list);
}

// Unlink n and append it before the tail; the tail pointer moves to n.
static void moveToTail(ListHdr* L, ListNode* n) {
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = L->tail;
    n->prev = L->tail->prev;
    L->tail->prev->next = n;
    L->tail->prev = n;
    L->tail = n;
    L->count -= 1;
}

extern "C" void fn_1_4E350(void* selfp, u32 arg) {
    u8* self = (u8*)selfp;
    void* holder = *(void**)(self + 4);
    ListHdr* L = *(ListHdr**)((u8*)holder + 4);

    ListNode* cur;
    ListNode* end;
    fn_1_4E088(&cur, L);
    for (;;) {
        fn_1_1B804(&end, L);
        if (cur == end) {
            break;
        }
        if ((u32)cur->item == arg) {
            ListNode* next = cur->next;
            if (cur == L->head) {
                L->head = next;
            }
            moveToTail(L, cur);
            cur = next;
        } else {
            cur = cur->next;
        }
    }

    for (s32 i = 0; i < 4; i++) {
        u8* base = self + i * 0x14;
        if (*(u32*)(base + 0x20) == arg) {
            *(u32*)(base + 0x20) = 0;
            *(s32*)(base + 0x1C) = -1;
        }
        if (*(u32*)(base + 0x28) == arg) {
            *(u32*)(base + 0x28) = 0;
            *(s32*)(base + 0x24) = -1;
        }
    }
}
