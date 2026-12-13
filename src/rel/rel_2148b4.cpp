// REL unit .text 0x2148B4..0x214D3C: list helpers over the container
// at arg0+0xC (count +8, capacity +0xC, items +0x10) and the
// recursive scale propagation fn_1_214A84 with fabs helper
// fn_1_214D18.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern float lbl_1_rodata_17790;

extern "C" {
void fn_800281F0(void* vec, s32 n, s32 elem);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800288A4(void* vec, s32 n);
void* fn_1_E9428(void* list, s32 idx);
void* fn_1_214D3C(void* list, s32 idx);
void* fn_1_214D4C(void** listField);
s32 fn_1_E9374(void* list);
f32 fn_1_214D18(f32 v);
}

static inline f32 fabs_(f32 v) {
    u32 bits = *(u32*)&v;
    bits &= 0x7FFFFFFF;
    return *(f32*)&bits;
}

static inline u8 overThreshold(f32 delta) {
    return fabs_(delta) > lbl_1_rodata_17790;
}

struct List {
    u8 pad0[8];
    s32 count;      // +0x08
    s32 cap;        // +0x0C
    void** items;   // +0x10
};

struct Node {
    u8 pad0[0xC];
    u8 dirty;       // +0x0C
    u8 padD[3];
    f32 scale;      // +0x10
    f32 f14;        // +0x14
    List* list;     // +0x18
    f32 f1C;        // +0x1C
    f32 f20;        // +0x20
};

extern "C" void fn_1_2148B4(void* arg0, s32 arg1) {
    List* list = *(List**)((char*)arg0 + 0xC);
    if (arg1 >= list->count) {
        fn_800281F0(list, arg1, 4);
    }
    list = *(List**)((char*)arg0 + 0xC);
    if (list->cap >= 0) {
        list->count = 0;
        return;
    }
    fn_800282F4(list, 0, 4);
}

extern "C" s32 fn_1_21491C(void* arg0, u32 arg1) {
    List* list = *(List**)((char*)arg0 + 0xC);
    s32 count = list->count;
    if (list->cap - count <= 0) {
        return 0;
    }
    s32 found = -1;
    for (s32 i = 0; i < count; i++) {
        if (arg1 == (u32)list->items[i]) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        if (count < list->cap) {
            list->count++;
        } else {
            fn_800282F4(list, count + 1, 4);
        }
        list->items[count] = (void*)arg1;
    }
    return 1;
}

extern "C" void fn_1_2149E4(void* arg0, u32 arg1) {
    List* list = *(List**)((char*)arg0 + 0xC);
    s32 count = list->count;
    s32 found = -1;
    for (s32 i = 0; i < count; i++) {
        if (arg1 == (u32)list->items[i]) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        fn_800288A4(list, found);
    }
}

extern "C" void fn_1_214A54(void* arg0, f32 v) {
    *(f32*)((char*)arg0 + 0x10) = v;
    u32* flags = (u32*)((char*)arg0 + 0xC);
    *flags = (*flags & ~1u) | 1u;
}

extern "C" void fn_1_214A6C(void* arg0, f32 v) {
    *(f32*)((char*)arg0 + 0x14) = v;
    u32* flags = (u32*)((char*)arg0 + 0xC);
    *flags = (*flags & ~2u) | 2u;
}

extern "C" void fn_1_214A84(void* arg0_, f32 farg0) {
    Node* self = (Node*)arg0_;
    f32 prod = farg0 * (self->f1C * self->f20);
    self->dirty = overThreshold(self->scale - prod);
    self->scale = prod;
    s32 count1 = self->list->count;
    for (s32 i1 = 0; i1 < count1; i1++) {
        Node* child = (Node*)self->list->items[i1];
        f32 prod1 = self->scale * (child->f1C * child->f20);
        child->dirty = overThreshold(child->scale - prod1);
        child->scale = prod1;
        s32 count2 = child->list->count;
        for (s32 i2 = 0; i2 < count2; i2++) {
            Node* grand = (Node*)child->list->items[i2];
            f32 prod2 = child->scale * (grand->f1C * grand->f20);
            grand->dirty = overThreshold(grand->scale - prod2);
            grand->scale = prod2;
            s32 count3 = grand->list->count;
            for (s32 i3 = 0; i3 < count3; i3++) {
                Node* item = (Node*)fn_1_E9428(grand->list, i3);
                f32 prod3 = grand->scale * (item->f1C * item->f20);
                item->dirty = overThreshold(item->scale - prod3);
                item->scale = prod3;
                s32 count4 = item->list->count;
                for (s32 i4 = 0; i4 < count4; i4++) {
                    Node* node = (Node*)fn_1_214D3C(fn_1_214D4C((void**)&item->list), i4);
                    f32 prod4 = item->scale * (node->f1C * node->f20);
                    node->dirty = fn_1_214D18(node->scale - prod4) > lbl_1_rodata_17790;
                    node->scale = prod4;
                    fn_1_214D4C((void**)&node->list);
                    s32 count5 = fn_1_E9374(node->list);
                    for (s32 i5 = 0; i5 < count5; i5++) {
                        Node* child2 = (Node*)fn_1_214D3C(fn_1_214D4C((void**)&node->list), i5);
                        fn_1_214A84(child2, node->scale);
                    }
                }
            }
        }
    }
}

extern "C" f32 fn_1_214D18(f32 v) {
    return fabs_(v);
}
