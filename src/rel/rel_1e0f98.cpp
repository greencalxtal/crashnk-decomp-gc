// Only .text 0x1E0F98..0x1E10A8; the neighbours live in other units.
// REL unit .text 0x1E0B24..0x1E16A4: alpha-interpolator per-frame update
// and its scene-graph walk.
// fn_1_1E0B24(self, arg1): flushes the pending lists when +0x24 is set
// (fn_1_1E10A8 when +0x34==1, then fn_1_1E0F98), forwards to
// fn_801362B8 when lbl_1_bss_5551C is set, evaluates the +0x38 curve at
// the arg1 stamp (fn_1_1E1A90, rodata 17344), tracks stamp changes in
// +0x48/+0x4C and the frame counter at +0x54 (fn_1_1E18B4 at the list
// limit, fn_1_1E17E0 every frame), writes +0x28 into the masked targets
// (fn_800AE3C0 + slot74), then pushes self+0x20 and lbl_1_bss_55518 onto
// arg1+0x34's vectors around fn_801362B8, popping both with their +0x1C
// callbacks. fn_1_1E0F98 rebuilds the lists (fn_1_1E11D8 walk,
// fn_8005A8B4 brackets, fn_8005B9F8 appends, identity slot74).
// fn_1_1E10A8 clears both lists. fn_1_1E1650 swaps two list items.
// fn_1_1E11D8(arg0, arg1) is the recursive walk from the m2c draft,
// verified call-by-call against the retail asm; helper signatures in the
// 0xE9xxx range are placeholders. Type/member names are placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

struct HolderTable {
    u8 pad00[0x10];
    void** items;     // +0x10
};

struct Vec {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
    u8 pad14[8];
    u32 (*cb1C)(void* a, void* b);  // +0x1C
};

struct Holder34 {
    u8 pad00[0x10];
    HolderTable* table10;  // +0x10
    u8 pad14[0x30 - 0x14];
    void* field30;    // +0x30
    u8 pad34[0x44 - 0x34];
    s32* array44;     // +0x44
};

struct IdObj {
    u8 pad00[8];
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct Self {
    u8 pad00[0x20];
    IdObj* field20;   // +0x20
    u8 byte24;        // +0x24
    u8 pad25[3];
    f32 field28;      // +0x28
    List* list2C;     // +0x2C
    List* list30;     // +0x30
    u8 byte34;        // +0x34
    u8 pad35[3];
    void* field38;    // +0x38
    u32 field3C;      // +0x3C
    u8 byte40;        // +0x40
    u8 pad41[4];
    u32 stamp48;      // +0x48
    u32 stamp4C;      // +0x4C
    u8 pad50[4];
    s32 counter54;    // +0x54
};

struct StampVt {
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
    virtual u64 slot5C();  // +0x5C
};

struct Arg1E0B : StampVt {
    u8 pad04[0x30];
    Holder34* holder34;  // +0x34
};

struct MaskNode {
    u8 pad00[0x1C];
    void* field1C;    // +0x1C
    u8 pad20[0x74 - 0x20];
    void* slot74self;
};

struct MaskVt {
    u8 pad00[0x74];
    void (*slot74)(void* self, Vec4* v);  // +0x74
};

struct WalkNode {
    void** vt;
    u8 pad04[0x1C - 4];
    List* list1C;     // +0x1C
    u8 pad20[0x64 - 0x20];
    void* slot64self;
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800F7BCC(void* holder, void* vec, s32 idx);
s32 fn_801362B8(void* a, void* b);
f32 __cvt_sll_flt(s64 v);
f32 fn_1_1E1A90(void* curve, f32 t);
void fn_1_1E18B4(void* self);
void fn_1_1E17E0(void* self, s32 idx);
void fn_800AE3C0(Vec4* out, s32 arg, void* src);
void* fn_8005A8B4(void* self);
Rt* fn_800F5AD0(int pool);
void fn_8005B9F8(void* list, void* item);
Rt* fn_1_1DFB34(int pool);
void fn_1_1E172C(void* self, s32 arg);
void fn_1_1E1724(void* addr);
List* fn_1_1E171C(void* obj);
void** fn_1_1E1714();
void fn_1_1E16A4(void* obj);
u32 fn_1_1E16C4(void* object);
void* fn_1_182428();
void* fn_1_E9438();
void* fn_1_E9364();
void fn_1_E9400(void* obj);
s32 fn_1_E9374();
void* fn_1_E9428(void* obj, s32 idx);
u32 fn_1_E9188(void* obj);
void fn_1_E9180(void* obj);
void* fn_1_E9350(void* obj, s32 idx);
void* fn_1_E9300();
s32 fn_1_E91FC(void* self);
void fn_1_E92EC(void* obj, s32 idx);
void* fn_1_E91AC(void* obj);
s32 fn_1_E9190(void* g);
extern IdObj* lbl_1_bss_55518;
extern u8 lbl_1_bss_5551C;
extern StampVt* lbl_80233CF8;
extern void* lbl_80239380;
extern void* lbl_8023EBE8;
extern void* lbl_802408D8;
extern f32 lbl_1_rodata_17344;
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void clearList(List* l) {
    s32 n = l->count;
    for (int i = 0; i < n; i++)
        releaseRef((Rt*)l->items[i]);
    for (int i = 0; i < l->count; i++)
        l->items[i] = 0;
    l->count = 0;
}

extern "C" void fn_1_1E0F98(Self* arg0);
extern "C" void fn_1_1E10A8(Self* arg0);
extern "C" void fn_1_1E11D8(Self* arg0, void* arg1);
extern "C" void fn_1_1E1650(List* list, s32 i, s32 j);

extern "C" void fn_1_1E0B24(Self* arg0, Arg1E0B* arg1);

extern "C" void fn_1_1E0F98(Self* arg0) {
    fn_1_1E11D8(arg0, arg0);
    Rt* spC = fn_800F5AD0((int)fn_8005A8B4(arg0));
    Vec4 ones;
    ones.x = 1.0f;
    ones.y = 1.0f;
    ones.z = 1.0f;
    ones.w = 1.0f;
    IdObj* holder20 = arg0->field20;
    ((MaskVt*)(*(void**)holder20))->slot74(holder20, &ones);
    fn_8005B9F8(*(void**)((char*)spC + 0x20), arg0->field20);
    fn_8005B9F8(arg0->list2C, spC);
    arg0->byte34 = 1;
    Rt* sp8 = fn_1_1DFB34((int)fn_8005A8B4(arg0));
    fn_8005B9F8(arg0->list30, sp8);
    fn_1_1E172C(arg0, 0);
    releaseRef(sp8);
    releaseRef(spC);
}


extern "C" void fn_1_1E10A8(Self* arg0);


extern "C" void fn_1_1E11D8(Self* arg0, void* arg1);


extern "C" void fn_1_1E1650(List* list, s32 i, s32 j);

extern "C" void fn_1_1E11D8(Self* arg0, void* arg1);

