// main_rel unit .text 0x77B54-0x77C64
// Advances self+0x14 by self+0x1C, then walks the list: each entry's object
// gets the float self[idx] (idx from the entry's object count, 1..8) and,
// unless its flag byte is set, the vtable-free call fn_1_6554C.
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    void* object;           // 0x08
};

struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
};

extern "C" NodeRef fn_1_77848(void* list);
extern "C" NodeRef fn_1_77854(void* list);
extern "C" s32 fn_1_57474(void* o);
extern "C" void fn_1_6554C(void* o);



extern "C" void fn_1_77B54(char* self, void* list) {
    *(u32*)(self + 0x14) = *(u32*)(self + 0x14) + *(u32*)(self + 0x1C);
    Node* cur = fn_1_77854(list).node;
    while (cur != fn_1_77848(list).node) {
        void* obj = cur->object;
        s32 n = fn_1_57474(obj);
        n = n < 8 ? fn_1_57474(obj) : 8;
        s32 idx = 1;
        if (n > 1) {
            s32 m = fn_1_57474(obj);
            idx = m < 8 ? fn_1_57474(obj) : 8;
        }
        *(f32*)((char*)obj + 0x1D8) = *(f32*)(self + 0x1C + idx * 4);
        if (*(u8*)((char*)obj + 0x205) == 0) {
            fn_1_6554C(obj);
        }
        cur = cur->next;
    }
}
