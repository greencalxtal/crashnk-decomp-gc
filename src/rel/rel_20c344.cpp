// REL unit .text 0x20C344..0x20C4B4: releases two held handles, a render
// callback that runs with lbl_1_data_2EAD8 cleared, and the pass that installs it.
// Names are placeholders: only offsets and call targets are verified.
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned long u32;
typedef float f32;

struct Node {
    void** vt;  // 0x0
    u32 rc;     // 0x4
};

extern "C" void fn_800590E4(void* object);

static inline void release(Node* o) {
    if (o != 0) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct Object {
    u8 pad00[0x24];
    u32 flags;  // 0x24
};

extern "C" {
extern Node* lbl_1_bss_5CD74;
extern Node* lbl_1_bss_5CD84;
extern Object* lbl_1_bss_5C9F0;
extern u8 lbl_1_data_2EAD8;
s32 fn_801362B8(void* a, void* b);
void* fn_8004E1C0();
Node* fn_80100948(void* pool);
void fn_1_20A614();
void fn_801361BC(void* view, void* object, void* callback);
}

struct Ref {
    Node* p;
    Ref(Node* n) : p(n) {}
    ~Ref() { release(p); }
};

extern "C" void fn_1_20C344() {
    release(lbl_1_bss_5CD74);
    lbl_1_bss_5CD74 = 0;
    release(lbl_1_bss_5CD84);
    lbl_1_bss_5CD84 = 0;
}

extern "C" s32 fn_1_20C3D8(void* a, void* b) {
    u8 saved = lbl_1_data_2EAD8;
    lbl_1_data_2EAD8 = 0;
    s32 result = fn_801362B8(a, b);
    lbl_1_data_2EAD8 = saved;
    return result;
}

extern "C" void fn_1_20C418() {
    Ref view(fn_80100948(fn_8004E1C0()));
    Node* v = view.p;
    if (lbl_1_bss_5C9F0 == 0 || !(lbl_1_bss_5C9F0->flags & 4)) fn_1_20A614();
    fn_801361BC(v, lbl_1_bss_5C9F0, (void*)fn_1_20C3D8);
}
