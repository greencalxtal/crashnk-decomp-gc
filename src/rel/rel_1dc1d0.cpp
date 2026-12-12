// REL unit .text 0x1DC1D0..0x1DC6FC: transform a smoke object's position
// through its node matrix, register that callback, and load/release the
// two smoke textures.
// fn_1_1DC1D0(arg0, arg1) returns 0 when arg1+0x120 is clear; otherwise it
// builds the node matrix at sp8 (fn_800A66FC/fn_800A67F4 over the node
// resolved through arg0+0x34), transforms arg1+0x7C in place
// (fn_800AD8E4), sets +0xC bit 2 of arg0+0x44-object around the
// arg1->slot88(arg0, that object) call, restores the saved position and
// returns the call result. fn_1_1DC334 registers it through
// fn_801361BC. fn_1_1DC39C loads gfx/sfx/carsmoke.png and carsmokeb.png
// into lbl_1_bss_54620/54624 (slots 0x74/0x78/0x7C/0x80, fields +0x2C/+0x3C,
// fn_80097578). fn_1_1DC678 releases and nulls both globals.
// Type and member names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

extern "C" {
void fn_800590E4(void* p);
void fn_800A66FC(void* m);
void fn_800A67F4(void* m, void* a, void* b);
void fn_800AD8E4(void* dst, void* src, void* m);
void* fn_8004E1C0();
void* fn_80100948();
void fn_801361BC(void* a, void* b, void* c, void** d);
void* fn_800CC6E4(void* pool);
void* fn_80097A64(void* pool);
void fn_80097578(void* g, void* tmp, int zero);
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

struct Table10 {
    u8 pad00[0x10];
    void** items;     // +0x10
};

struct Node {
    u8 pad00[8];
    s32 count8;       // +0x08
    u8 pad0C[4];
    void** items10;   // +0x10
    void* field14;    // +0x14
    s32 index18;      // +0x18
};

struct Holder34 {
    u8 pad00[0x10];
    Table10* field10;  // +0x10
    u8 pad14[0x44 - 0x14];
    s32* array44;      // +0x44
};

struct SlotHolder {
    u8 pad00[0x0C];
    u32 fieldC;        // +0x0C
};

struct Obj34 {
    u8 pad00[0x34];
    Holder34* holder;  // +0x34
    u8 pad38[0x44 - 0x38];
    SlotHolder* slotHolder;  // +0x44
    u8 pad48[0xA4 - 0x48];
    f32 fieldA4[16];   // +0xA4
};

struct Slot90 {
    u8 pad00[8];
    s32 field8;        // +0x08
};
extern Slot90* lbl_80239590;

struct Arg1C1D0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual s32 slot88(void* a, void* b);  // +0x88
    u8 pad04[0x78];
    f32* vec7C;       // +0x7C
};

extern "C" s32 fn_1_1DC1D0(Obj34* arg0, Arg1C1D0* arg1) {
    if (((u8*)arg1)[0x120] == 0)
        return 0;
    f32 sp8[16];
    fn_800A66FC(sp8);
    Holder34* holder = arg0->holder;
    s32 slot = lbl_80239590->field8;
    Table10* t10 = holder->field10;
    s32 nodeIndex = holder->array44[slot];
    Node* node = (Node*)t10->items[nodeIndex];
    void* elem;
    if (node->index18 >= 0) {
        elem = node->items10[node->index18];
    } else {
        s32 n = node->count8;
        if (n != 0) {
            elem = node->items10[n - 1];
        } else {
            elem = node->field14;
        }
    }
    fn_800A67F4(sp8, (char*)elem + 0xC, arg0->fieldA4);
    f32* vec = arg1->vec7C;
    f32 saved0 = vec[0];
    f32 saved1 = vec[1];
    f32 saved2 = vec[2];
    fn_800AD8E4(vec, vec, sp8);
    SlotHolder* sh = arg0->slotHolder;
    sh->fieldC = sh->fieldC | 4;
    s32 result = arg1->slot88(arg0, sh);
    sh->fieldC = sh->fieldC & ~4;
    vec[0] = saved0;
    vec[1] = saved1;
    vec[2] = saved2;
    return result;
}

extern Rt* lbl_1_bss_54288;

extern "C" s32 fn_1_1DC1D0(Obj34* arg0, Arg1C1D0* arg1);

extern "C" void fn_1_1DC334() {
    fn_8004E1C0();
    Rt* t = (Rt*)fn_80100948();
    fn_801361BC(t, lbl_1_bss_54288, (void*)(int)fn_1_1DC1D0, (void**)&lbl_1_bss_54288);
    releaseRef(t);
}

struct TexObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void slot74(s32 a, void* b);        // +0x74
    virtual u8 slot78(void* a);                 // +0x78
    virtual void slot7C(s32 a);                 // +0x7C
    virtual void slot80(s32 a);                 // +0x80
    u32 rc;                 // +0x04
    u8 pad08[0x2C - 8];
    s32 field2C;            // +0x2C
    u8 pad30[0x3C - 0x30];
    s32 field3C;            // +0x3C
};

struct Pool730 {
    u8 pad00[0x64];
    void* field64;          // +0x64
};

extern Pool730* lbl_1_bss_730;
extern TexObj* lbl_1_bss_54620;
extern TexObj* lbl_1_bss_54624;
extern char lbl_1_data_28590[];
extern char lbl_1_data_285A8[];

extern "C" void fn_1_1DC39C() {
    TexObj* tmp1 = (TexObj*)fn_800CC6E4(lbl_1_bss_730->field64);
    if (tmp1->slot78(lbl_1_data_28590) != 0) {
        TexObj* g = (TexObj*)fn_80097A64(lbl_1_bss_730->field64);
        lbl_1_bss_54620 = g;
        g->slot74(0, &lbl_1_bss_54620);
        lbl_1_bss_54620->slot78((void*)2);
        lbl_1_bss_54620->slot7C(0);
        lbl_1_bss_54620->slot80(0);
        lbl_1_bss_54620->field2C = 0;
        lbl_1_bss_54620->slot74(1, &lbl_1_bss_54620);
        lbl_1_bss_54620->slot78((void*)1);
        lbl_1_bss_54620->field3C = 1;
        fn_80097578(lbl_1_bss_54620, tmp1, 0);
    }
    TexObj* tmp2 = (TexObj*)fn_800CC6E4(lbl_1_bss_730->field64);
    if (tmp2->slot78(lbl_1_data_285A8) != 0) {
        TexObj* g = (TexObj*)fn_80097A64(lbl_1_bss_730->field64);
        lbl_1_bss_54624 = g;
        g->slot74(0, &lbl_1_bss_54624);
        lbl_1_bss_54624->slot78((void*)2);
        lbl_1_bss_54624->slot7C(0);
        lbl_1_bss_54624->slot80(0);
        lbl_1_bss_54624->field2C = 0;
        lbl_1_bss_54624->slot74(1, &lbl_1_bss_54624);
        lbl_1_bss_54624->slot78((void*)1);
        lbl_1_bss_54624->field3C = 1;
        fn_80097578(lbl_1_bss_54624, tmp2, 0);
    }
    releaseRef((Rt*)tmp2);
    releaseRef((Rt*)tmp1);
}

extern "C" void fn_1_1DC678() {
    Rt* p = (Rt*)lbl_1_bss_54620;
    u32 n = p->rc - 1;
    p->rc = n;
    if ((n & 0x7FFFFF) == 0)
        fn_800590E4(p);
    lbl_1_bss_54620 = 0;
    p = (Rt*)lbl_1_bss_54624;
    n = p->rc - 1;
    p->rc = n;
    if ((n & 0x7FFFFF) == 0)
        fn_800590E4(p);
    lbl_1_bss_54624 = 0;
}
