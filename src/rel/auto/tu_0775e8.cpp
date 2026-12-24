// main_rel unit .text 0x775E8-0x77848
// Picks the nearest tracked object (list walk, fn_1_77854/fn_1_77848), updates
// the counter at self+0x14 from a float estimate, and when the reader count
// test passes, binds self+0x1c to the chosen object and flags it at +0x208.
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
extern "C" void* fn_1_7786C(void* self);
extern "C" s32 fn_1_57480(void* self);
extern "C" f32 fn_1_57534(void* o);
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1E0A4;
extern "C" void* lbl_1_bss_967C;
extern "C" f32 fn_1_7C768(void* a);
extern "C" s32 fn_1_76EF0(void* a, void* b);
extern "C" void* fn_1_2D83C(void* obj, s32 index);
extern "C" u8 fn_1_AECE4(void* a, void* b);
extern "C" void fn_1_AED24(void* a, void* b, s32 c);
extern "C" f32 lbl_1_rodata_1492C;

extern "C" void fn_1_775E8(char* self, char* list, void* arg) {
    if (*(u32*)(list + 0x14) == 0) {
        return;
    }
    void* m = fn_1_7786C(self);
    if (m != 0) {
        void* g = lbl_1_bss_27C0;
        s32 k = *(s32*)((char*)g + 0x4C);
        if (!(k > fn_1_57480(m)) && !(*(f32*)(self + 0x34) <= fn_1_57534(m))) {
            *(u32*)(self + 0x14) += 0x3D0900;
            return;
        }
    }

    // Counter update from a float estimate of the reader.
    f32 f1 = fn_1_7C768(lbl_1_bss_1E0A4);
    f32 f2 = *(f32*)(self + 0x2C);
    f32 f0 = *(f32*)(self + 0x30) - f2;
    s32 val = (s32)(f1 * f0 + f2);
    *(u32*)(self + 0x14) = *(u32*)(self + 0x14) + ((u32)val / *(u32*)(list + 0x14));

    // Walk to the first entry whose object is not the current one.
    Node* cur = fn_1_77854(list).node;
    while (cur != fn_1_77848(list).node) {
        if (cur->object == *(void**)(self + 0x1C)) {
            cur = cur->next;
            break;
        }
        cur = cur->next;
    }
    if (cur == fn_1_77848(list).node) {
        cur = fn_1_77854(list).node;
    }

    void* obj = cur->object;
    *(void**)(self + 0x1C) = obj;
    void* o80 = *(void**)((char*)obj + 0x80);
    s32 r27 = fn_1_76EF0(arg, obj);

    bool skip = true;
    if (r27 >= 3 && r27 < 5) {
        void* mgr = lbl_1_bss_967C;
        for (s32 i = 0; i < 8; i++) {
            void* p = fn_1_2D83C(mgr, i);
            if (p != 0) {
                f32 dx = ((f32*)p)[5] - ((f32*)obj)[5];
                f32 dy = ((f32*)p)[4] - ((f32*)obj)[4];
                f32 dz = ((f32*)p)[6] - ((f32*)obj)[6];
                f32 dist = dz * dz + (dy * dy + dx * dx);
                if (lbl_1_rodata_1492C > dist) {
                    skip = false;
                }
            }
        }
    }
    if (skip) {
        return;
    }
    if (!fn_1_AECE4(o80, (void*)(u32)r27)) {
        return;
    }
    fn_1_AED24(o80, (void*)(u32)r27, 1);
    *(u8*)(*(char**)(self + 0x1C) + 0x208) = 1;
}
