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
    u8 pad2C[4];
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
    u8 pad08[0x1C - 8];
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
void fn_8005A8B4(void* self);
Rt* fn_800F5AD0();
void fn_8005B9F8(void* list, void* item);
Rt* fn_1_1DFB34();
void fn_1_1E172C(void* self, s32 arg);
void fn_1_1E1724(void* addr);
List* fn_1_1E171C(void* obj);
void** fn_1_1E1714();
void fn_1_1E16A4(void* obj);
u32 fn_1_1E16C4();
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
s32 fn_1_E91FC();
void fn_1_E92EC(void* obj, s32 idx);
void* fn_1_E91AC(void* obj);
s32 fn_1_E9190();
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

extern "C" void fn_1_1E0B24(Self* arg0, Arg1E0B* arg1) {
    if (arg0->byte24 != 0) {
        if (arg0->byte34 == 1)
            fn_1_1E10A8(arg0);
        fn_1_1E0F98(arg0);
        arg0->byte24 = 0;
    }
    if (lbl_1_bss_5551C != 0) {
        fn_801362B8(arg1, arg0);
        return;
    }
    if (arg0->field38 != 0) {
        u64 stamp = arg1->slot5C();
        f32 t = lbl_1_rodata_17344 * __cvt_sll_flt((s64)stamp);
        f32 res = fn_1_1E1A90(arg0->field38, t);
        arg0->byte40 = (u8)(res != arg0->field28);
        arg0->field28 = res;
    }
    u64 stamp2 = arg1->slot5C();
    u32 lo = (u32)stamp2;
    u32 hi = (u32)(stamp2 >> 32);
    u8 changed = (u8)(((arg0->stamp4C ^ lo) | (arg0->stamp48 ^ hi)) != 0);
    if (changed != 0) {
        u64 cur = lbl_80233CF8->slot5C();
        arg0->stamp4C = (u32)cur;
        arg0->stamp48 = (u32)(cur >> 32);
    }
    if (changed != 0) {
        arg0->counter54 = 0;
    } else {
        arg0->counter54 = arg0->counter54 + 1;
        if (arg0->counter54 >= arg0->list30->count)
            fn_1_1E18B4(arg0);
    }
    fn_1_1E17E0(arg0, arg0->counter54);
    if (arg0->byte40 != 0) {
        for (int i = 0; i < arg0->list2C->count; i++) {
            void* e = arg0->list2C->items[i];
            void* obj20 = *(void**)((char*)e + 0x20);
            void* node = 0;
            if (obj20 && fn_8005A5AC(obj20, lbl_80239380) != 0)
                node = obj20;
            if (arg0->field3C & 0xF) {
                Vec4 v;
                fn_800AE3C0(&v, 1, *(void**)((char*)node + 0x1C));
                if (arg0->field3C & 2)
                    v.x = arg0->field28;
                if (arg0->field3C & 4)
                    v.y = arg0->field28;
                if (arg0->field3C & 8)
                    v.z = arg0->field28;
                if (arg0->field3C & 1)
                    v.w = arg0->field28;
                ((MaskVt*)(*(void**)node))->slot74(node, &v);
            }
        }
        arg0->byte40 = 0;
    }
    Holder34* holder = arg1->holder34;
    s32 idx = lbl_1_bss_55518->fA + holder->array44[lbl_1_bss_55518->f8];
    Vec* vec = (Vec*)holder->table10->items[idx];
    s32 cnt = vec->count;
    if (cnt < vec->cap) {
        vec->count = cnt + 1;
    } else {
        fn_800282F4(vec, cnt + 1, 4);
    }
    vec->items[cnt] = lbl_1_bss_55518;
    fn_800F7BCC(holder, vec, idx);
    s32 idx2 = arg0->field20->fA + holder->array44[arg0->field20->f8];
    Vec* vec2 = (Vec*)holder->table10->items[idx2];
    s32 cnt2 = vec2->count;
    if (cnt2 < vec2->cap) {
        vec2->count = cnt2 + 1;
    } else {
        fn_800282F4(vec2, cnt2 + 1, 4);
    }
    vec2->items[cnt2] = arg0->field20;
    fn_800F7BCC(holder, vec2, idx2);
    fn_801362B8(arg1, arg0);
    s32 idx3 = arg0->field20->fA + holder->array44[arg0->field20->f8];
    Vec* vec3 = (Vec*)holder->table10->items[idx3];
    if (vec3->cb1C != 0)
        vec3->cb1C(vec3->items[vec3->count - 1], holder->field30);
    vec3->count = vec3->count - 1;
    fn_800F7BCC(holder, vec3, idx3);
    s32 idx4 = lbl_1_bss_55518->fA + holder->array44[lbl_1_bss_55518->f8];
    Vec* vec4 = (Vec*)holder->table10->items[idx4];
    if (vec4->cb1C != 0)
        vec4->cb1C(vec4->items[vec4->count - 1], holder->field30);
    vec4->count = vec4->count - 1;
    fn_800F7BCC(holder, vec4, idx4);
}

extern "C" void fn_1_1E0F98(Self* arg0) {
    fn_1_1E11D8(arg0, arg0);
    fn_8005A8B4(arg0);
    Rt* spC = fn_800F5AD0();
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
    fn_8005A8B4(arg0);
    Rt* sp8 = fn_1_1DFB34();
    fn_8005B9F8(arg0->list30, sp8);
    fn_1_1E172C(arg0, 0);
    releaseRef(sp8);
    releaseRef(spC);
}


extern "C" void fn_1_1E10A8(Self* arg0) {
    clearList(arg0->list2C);
    clearList(arg0->list30);
    arg0->byte34 = 0;
}


extern "C" void fn_1_1E11D8(Self* arg0, void* arg1) {
    void* var24 = 0;
    if (arg1 && fn_8005A5AC(arg1, lbl_8023EBE8) != 0)
        var24 = arg1;
    if (var24) {
        u8 foundAny = 0;
        List* l20 = ((WalkNode*)var24)->list1C;
        // var24->field20 list for slots 0x74/78 path is unk20 in the draft:
        // the walk list hangs off +0x20 in the draft's unk20 accesses.
        List* walkList = *(List**)((char*)var24 + 0x20);
        for (int i = 0; i < walkList->count; i++) {
            void* e = walkList->items[i];
            if (e && fn_8005A5AC(e, lbl_80239380) != 0) {
                fn_8005B9F8(arg0->list2C, var24);
                if (i != 0) {
                    s32 cnt = walkList->count;
                    if (cnt != 0 && i >= 0 && i < cnt && cnt > 0) {
                        void* t = walkList->items[i];
                        walkList->items[i] = walkList->items[0];
                        walkList->items[0] = t;
                    }
                }
                foundAny = 1;
            }
            (void)l20;
        }
        if (foundAny)
            ((void (**)(void*, s32, s32))((void**)var24)[0])[0x64 / 4](var24, 0x40, 1);
    }
    if (((u8 (**)(void*))((void**)arg1)[0])[0x58 / 4](arg1) != 0) {
        void* var30 = 0;
        if (arg1 && fn_8005A5AC(arg1, lbl_802408D8) != 0)
            var30 = arg1;
        List* list1C = *(List**)((char*)var30 + 0x1C);
        s32 cnt29 = list1C ? list1C->count : 0;
        for (int idx = 0; idx < cnt29; idx++) {
            void* child = list1C->items[idx];
            void* var21 = 0;
            if (child && fn_8005A5AC(child, fn_1_E9438()) != 0)
                var21 = child;
            if (var21) {
                fn_1_E9400((char*)var21 + 0x20);
                u8 found2 = 0;
                s32 n2 = fn_1_E9374();
                for (int j = 0; j < n2; j++) {
                    void* e2 = fn_1_E9428(*(void**)((char*)var21 + 0x20), j);
                    if (e2 && fn_8005A5AC(e2, fn_1_182428()) != 0) {
                        fn_1_1E1724((char*)arg0 + 0x2C);
                        fn_8005B9F8((void*)((char*)arg0 + 0x2C), var21);
                        if (j != 0) {
                            List* ll = fn_1_1E171C(var21);
                            s32 cnt = ll->count;
                            if (cnt != 0 && j >= 0 && j < cnt && cnt > 0) {
                                void** items = (void**)fn_1_1E1714();
                                void* t = items[j];
                                items[j] = items[0];
                                items[0] = t;
                            }
                        }
                        found2 = 1;
                    }
                }
                if (found2)
                    ((void (**)(void*, s32, s32))((void**)var21)[0])[0x64 / 4](var21, 0x40, 1);
            }
            if (((u8 (**)(void*))((void**)child)[0])[0x58 / 4](child) != 0) {
                void* child2 = child;
                if (!(child2 && fn_8005A5AC(child2, fn_1_E9364()) != 0))
                    child2 = 0;
                s32 n3;
                if (fn_1_E9188((char*)child2 + 0x1C) != 0) {
                    fn_1_E9180((char*)child2 + 0x1C);
                    n3 = fn_1_E9374();
                } else {
                    n3 = 0;
                }
                for (int k = 0; k < n3; k++) {
                    void* e3 = fn_1_E9350(child2, k);
                    void* e4 = fn_1_E9300();
                    if (e4) {
                        u8 found3 = 0;
                        s32 n4 = fn_1_E91FC();
                        for (int m = 0; m < n4; m++) {
                            fn_1_E92EC(e4, m);
                            if (fn_1_1E16C4() != 0) {
                                fn_1_1E1724((char*)arg0 + 0x2C);
                                fn_1_1E16A4(e4);
                                if (m != 0) {
                                    List* ll = fn_1_1E171C(e4);
                                    fn_1_1E1650(ll, m, 0);
                                }
                                found3 = 1;
                            }
                        }
                        if (found3)
                            ((void (**)(void*, s32, s32))((void**)e4)[0])[0x64 / 4](e4, 0x40, 1);
                    }
                    if (((u8 (**)(void*))((void**)e3)[0])[0x58 / 4](e3) != 0) {
                        void* e5 = fn_1_E91AC(e3);
                        s32 n5 = fn_1_E9190();
                        for (int t = 0; t < n5; t++)
                            fn_1_1E11D8(arg0, fn_1_E9350(e5, t));
                    }
                }
            }
        }
    }
}


extern "C" void fn_1_1E1650(List* list, s32 i, s32 j) {
    s32 count = list->count;
    if (count != 0 && i >= 0) {
        if (i >= count)
            return;
        if (j >= 0) {
            if (j >= count)
                return;
            void* t = list->items[i];
            list->items[i] = list->items[j];
            list->items[j] = t;
        }
    }
}

extern "C" void fn_1_1E11D8(Self* arg0, void* arg1);

