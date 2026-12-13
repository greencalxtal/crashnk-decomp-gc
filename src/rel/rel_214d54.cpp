// REL unit .text 0x214D54..0x214FF0: fn_1_214D54 appends arg1 to the
// list at arg0+0x18 (addref arg0, release arg1's old +0x14 holder,
// link arg1+0x14 = arg0); fn_1_214DD0 searches the tree by name:
// direct +8 names for the first two levels, fn_1_E9408 for the
// third, fn_1_214FF0 for the fourth, then an iterator walk
// (fn_1_214D4C/fn_1_214D3C/fn_1_E9374) recursing into fn_1_214DD0.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

struct List {
    u8 pad0[8];
    s32 count;      // +0x08
    u8 padC[4];
    void** items;   // +0x10
};

struct Node {
    u8 pad0[8];
    char* name;     // +0x08
    u8 padC[0x18 - 0xC];
    List* list;     // +0x18
};

extern "C" {
void fn_8005B9F8(void* list, void* item);
void fn_800590E4(void* p);
int strcmp(const char* a, const char* b);
char* fn_1_E9408(void* nameSlot);
char* fn_1_214FF0(void* node);
void fn_1_214D4C(void* list);
void* fn_1_214D3C(void* list, s32 idx);
s32 fn_1_E9374(void* list);
}

extern "C" void fn_1_214D54(RefObj* arg0, RefObj* arg1) {
    fn_8005B9F8(*(void**)((char*)arg0 + 0x18), arg1);
    if (arg0 != 0) {
        arg0->refs++;
    }
    RefObj* old = *(RefObj**)((char*)arg1 + 0x14);
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    *(void**)((char*)arg1 + 0x14) = arg0;
}

extern "C" void* fn_1_214DD0(Node* root, const char* name) {
    if (strcmp(*(char**)((char*)root + 8), name) == 0) {
        return root;
    }
    s32 count1 = root->list->count;
    for (s32 i1 = 0; i1 < count1; i1++) {
        Node* child = (Node*)root->list->items[i1];
        if (strcmp(*(char**)((char*)child + 8), name) == 0) {
            return child;
        }
        s32 count2 = child->list->count;
        for (s32 i2 = 0; i2 < count2; i2++) {
            Node* b = (Node*)child->list->items[i2];
            if (strcmp(*(char**)((char*)b + 8), name) == 0) {
                return b;
            }
            s32 count3 = b->list->count;
            for (s32 i3 = 0; i3 < count3; i3++) {
                Node* c = (Node*)b->list->items[i3];
                if (strcmp(fn_1_E9408((char*)c + 8), name) == 0) {
                    return c;
                }
                s32 count4 = c->list->count;
                for (s32 i4 = 0; i4 < count4; i4++) {
                    Node* d = (Node*)c->list->items[i4];
                    if (strcmp(fn_1_214FF0(d), name) == 0) {
                        return d;
                    }
                    fn_1_214D4C(d->list);
                    s32 count5 = fn_1_E9374(d->list);
                    for (s32 j = 0; j < count5; j++) {
                        fn_1_214D4C(d->list);
                        Node* node = (Node*)fn_1_214D3C(d->list, j);
                        void* found = fn_1_214DD0(node, name);
                        if (found != 0) {
                            return found;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
