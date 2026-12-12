// REL unit .text 0x169A6C..0x169C4C: fn_1_169A6C advances the list
// iterator at self->8->0x10 through fn_1_169A60 (storing the result
// at node+8), probes with fn_1_169A54, and returns the +0x88 word of
// the following node (or 0 at the end). fn_1_169AF0 moves the node
// at the list's +0xC (list at self+0xAC) to the front the same way
// as fn_1_169840, stamping its argument at node+8. fn_1_169B58
// walks the list (fn_1_169C58/fn_1_169C4C iterators) moving every
// node whose +8 key matches to the front, decrementing the count.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_169A60(void** out, void* node);
extern void fn_1_169A54(void** out, void* node);
extern void fn_1_169C58(void** out, void* list);
extern void fn_1_169C4C(void** out, void* list);
}

struct Rel169A6CNode {
    Rel169A6CNode* next;   // 0x00
    Rel169A6CNode* prev;   // 0x04
    s32 f8;                // 0x08
    u8 padC[0x7C];
    s32 f88;               // 0x88
};

struct Rel169A6CList {
    u8 pad0[8];
    Rel169A6CNode* f8;     // 0x08
    Rel169A6CNode* fC;     // 0x0C
    u8 pad10[4];
    s32 f14;               // 0x14
};

struct Rel169A6CInner {
    u8 pad0[0x10];
    Rel169A6CNode* f10;    // 0x10
};

struct Rel169A6CObj {
    u8 pad0[8];
    Rel169A6CInner* f8;    // 0x08
    u8 padC[0xA0];
    Rel169A6CList* fAC;    // 0xAC
};

extern "C" s32 fn_1_169A6C(Rel169A6CObj* self) {
    Rel169A6CNode* node = self->f8->f10;
    void* next;
    void* probe;
    Rel169A6CNode* cand;
    fn_1_169A60(&next, node->prev);
    node->f8 = (s32)next;
    fn_1_169A54(&probe, node->prev);
    cand = (Rel169A6CNode*)node->f8;
    if (cand == (Rel169A6CNode*)probe) {
        cand = 0;
    } else {
        cand = *(Rel169A6CNode**)((char*)cand + 8);
    }
    if (cand != 0) {
        return cand->f88;
    }
    return 0;
}

extern "C" void fn_1_169AF0(void* unused, Rel169A6CObj* self, s32 arg2) {
    Rel169A6CList* list = self->fAC;
    Rel169A6CNode* node = list->fC;
    list->fC = node->next;
    list->fC->prev = node->prev;
    list->fC->prev->next = list->fC;
    node->f8 = arg2;
    node->next = list->f8;
    node->prev = list->f8->prev;
    list->f8->prev->next = node;
    list->f8->prev = node;
    list->f8 = node;
    list->f14 += 1;
}

extern "C" void fn_1_169B58(void* unused, Rel169A6CObj* self, u32 arg2) {
    Rel169A6CList* list = self->fAC;
    void* first;
    void* end;
    void* end2;
    Rel169A6CNode* cur;
    fn_1_169C58(&first, list);
    cur = (Rel169A6CNode*)first;
    for (;;) {
        fn_1_169C4C(&end, list);
        if (cur == (Rel169A6CNode*)end) {
            break;
        }
        if ((u32)cur->f8 == arg2) {
            Rel169A6CNode* tmp;
            fn_1_169C4C(&end2, list);
            if (cur == (Rel169A6CNode*)end2) {
                break;
            }
            tmp = cur;
            cur = cur->next;
            if (tmp == list->f8) {
                list->f8 = cur;
            }
            tmp->next->prev = tmp->prev;
            tmp->prev->next = tmp->next;
            tmp->next = list->fC;
            tmp->prev = list->fC->prev;
            list->fC->prev->next = tmp;
            list->fC->prev = tmp;
            list->fC = tmp;
            list->f14 -= 1;
        } else {
            cur = cur->next;
        }
    }
}
