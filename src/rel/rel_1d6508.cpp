// REL unit .text 0x1D6508..0x1D67A8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// List rebuild and walk of a VV object table. lbl_1_bss_53938 is a
// reference-counted list (refcount at +4, element count at +8, element array
// at +0x10). When it is null it is rebuilt from a source object (the +0x60
// field of *lbl_1_bss_730 when lbl_1_bss_53944 == 1) through fn_8005C2D4; the
// old list is released and every element it held is released and cleared.
// Then fn_1_1D8044 picks an index into arg0's +0x1C table, and the node there
// is walked: its +0x1C list's entries [0x2C+0x30+0x34 .. count) are handed to
// fn_8005BE88, and its +0x28 list gives the next node. fn_1_1DA200 brackets
// every step (a lock or a phase check; it takes no argument and its result is
// only compared with 1).
// Names are local placeholders: only offsets, call targets and the refcount
// protocol are verified from retail.

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
s32 fn_1_1DA200();
void* fn_8005C2D4(void* p);
void fn_800590E4(void*);
s32 fn_1_1D8044();
void fn_8005BE88(void* list, void* item);
}

extern s32 lbl_1_bss_53938;
extern s32 lbl_1_bss_53944;
extern s32 lbl_1_bss_730;

struct Ref {
    s32 unk00;  // 0x00
    s32 count;  // 0x04
};

struct List {
    s32 unk00;    // 0x00
    s32 refcount; // 0x04
    s32 count;    // 0x08
    s32 pad0C;    // 0x0C
    Ref** items;  // 0x10
};

struct Holder60 {
    u8 pad00[0x60];
    void* f60;  // 0x60
};

struct Node {
    u8 pad00[0x1C];
    List* list1C;  // 0x1C
    u8 pad20[8];
    List* list28;  // 0x28
    s32 f2C;       // 0x2C
    s32 f30;       // 0x30
    s32 f34;       // 0x34
};

// Decrement the reference count and free the object when it reaches the
// low-nine-bit zero the retail allocator checks.
static inline void release(Ref* r) {
    if (r != 0) {
        r->count--;
        if ((r->count & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
}

extern "C" void fn_1_1D6508(void* arg0) {
    void* self = arg0;

    fn_1_1DA200();
    if (lbl_1_bss_53938 == 0) {
        void* source = 0;
        if (lbl_1_bss_53944 == 1) {
            source = ((Holder60*) (*(void**) &lbl_1_bss_730))->f60;
        }
        List* tmp;
        if (fn_1_1DA200() == 1) {
            tmp = (List*) fn_8005C2D4(source);
        } else {
            tmp = (List*) fn_8005C2D4(0);
        }
        if (tmp != 0) {
            tmp->refcount++;
        }
        release((Ref*) lbl_1_bss_53938);
        lbl_1_bss_53938 = (s32) tmp;
        release((Ref*) tmp);
    }

    {
        List* list = (List*) lbl_1_bss_53938;
        s32 i;
        s32 n = list->count;
        for (i = 0; i < n; i++) {
            Ref* o = list->items[i];
            if (o != 0) {
                release(o);
            }
        }
        for (i = 0; i < n; i++) {
            list->items[i] = 0;
        }
        list->count = 0;
    }

    if (fn_1_1D8044() == -1) {
        return;
    }
    fn_1_1DA200();
    {
        s32 idx = fn_1_1D8044();
        Node* node = (Node*) ((List*) ((Node*) self)->list1C)->items[idx];
        Node* cur = node;
        s32 i = 0;
        s32 off = 0;
        for (;;) {
            if (cur != 0) {
                List* l = cur->list1C;
                s32 start = cur->f2C + cur->f30 + cur->f34;
                s32 end = l->count;
                fn_1_1DA200();
                for (; start < end; start++) {
                    fn_8005BE88((void*) lbl_1_bss_53938, l->items[start]);
                }
                if (i >= node->list28->count) {
                    break;
                }
            }
            cur = (Node*) node->list28->items[off / 4];
            fn_1_1DA200();
            i++;
            off += 4;
        }
    }
}
