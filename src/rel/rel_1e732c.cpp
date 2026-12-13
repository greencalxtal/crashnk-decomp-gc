// REL unit .text 0x1E732C..0x1E7CD8: the four-slot holder setup
// (fn_1_1E732C/fn_1_1E7484), the bitset spawn fn_1_1E7568, the
// queue transfer fn_1_1E77C4, and the lbl_1_bss_58FB8 accessors
// (fn_1_1E79E8/fn_1_1E7A18/fn_1_1E7A2C/fn_1_1E7AFC). Verified
// against the retail disassembly. Type and member names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct BitList {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    u32* words;       // +0x10
};

struct Holder2C {
    u8 pad000[0xC];
    Rt* fC;           // +0x0C
};

struct SlotObj {
    u8 pad000[8];
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct Holder34 {
    u8 pad000[0x10];
    List* f10;        // +0x10
    u8 pad14[0x30 - 0x14];
    void* f30;        // +0x30
    u8 pad34[0x44 - 0x34];
    s32* f44;         // +0x44
};

struct Pool340 {
    u8 pad000[0x4C0];
    f32 f4C0;         // +0x4C0
    f32 f4C4;         // +0x4C4
    f32 f4C8;         // +0x4C8
    f32 f4CC;         // +0x4CC
};

struct GlobFB {
    u8 pad000[0x10];
    s32 f10;          // +0x10
    u8 pad14[0x244 - 0x14];
    s32 f244;         // +0x244
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, u32* a, s32 b, s32 c, s32 d); // +0x54
};

struct Vt74S {
    u8 pad000[0x74];
    void (*slot74)(void* self, void* a);      // +0x74
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);       // +0x90
    void (*slot94)(void* self, s32 a, s32 b);              // +0x94
    void (*slot98)(void* self, s32 a, s32 b);              // +0x98
};

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, void* a);      // +0x58
};

struct Self732C {
    u8 pad000[9];
    u8 byte9;         // +0x09
    u8 pad0A[2];
    f32 floatsC[4];   // +0x0C
    void* arr1C[4];   // +0x1C
    void* arr2C[4];   // +0x2C
    Rt* arr3C[4];     // +0x3C
    u8 pad4C[0x50 - 0x4C];
    s32 f50;          // +0x50
    void* f54;        // +0x54 (list object)
    List* f58;        // +0x58
    BitList* f5C;     // +0x5C
};

struct HolderOnly {
    u8 pad000[0x20];
    void* f20;        // +0x20
};

extern "C" {
void fn_800590E4(void* p);
void fn_80058A38(void* a);
void fn_80058A3C(void* a);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
void fn_800282F4(void* self, s32 n, s32 sz);
Rt* fn_80093924(void* a);
void fn_800FA234(void* a, s32 b, s32 c);
void fn_800F7BCC(void* holder, void* list, s32 idx);
extern GlobFB* lbl_1_bss_58FB8;
extern u8 lbl_1_bss_566C8[];
extern float lbl_1_bss_56B90;
extern float lbl_1_bss_56B94;
extern void* lbl_1_bss_56B98;
extern void* lbl_80239590;
extern char lbl_802399F0[];
extern double lbl_1_rodata_17390;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline Rt* globSlot(s32 idx) {
    return *(Rt**)((char*)lbl_1_bss_58FB8 + idx * 4 + 0x14);
}

extern "C" void fn_1_1E732C(Self732C* arg0) {
    fn_80058A38(arg0);
    u32 sp8 = 0;
    u32 t = 1 | 4;
    sp8 = 1;
    sp8 = t;
    t = t & 0xFFF0FFFF;
    sp8 = t;
    sp8 = sp8 | 0x10000;
    for (int i = 0; i < 4; i++) {
        Rt* obj3C = arg0->arr3C[i];
        ((Vt54*)*(void***)obj3C)->slot54(obj3C, &sp8, 4, 0, 0);
        keepRef(obj3C);
        Holder2C* holder = (Holder2C*)arg0->arr2C[i];
        releaseRef(holder->fC);
        holder->fC = obj3C;
        ((Vt90*)*(void***)holder)->slot90(holder, 4, 1, 0);
        ((Vt90*)*(void***)holder)->slot94(holder, 0, 4);
        fn_8005B9F8(*(void**)((char*)arg0->arr1C[i] + 0x20), holder);
    }
    arg0->floatsC[0] = 1.0f;
    arg0->floatsC[1] = 1.0f;
    arg0->floatsC[2] = 1.0f;
    arg0->floatsC[3] = 1.0f;
    lbl_1_bss_56B98 = arg0;
}

extern "C" void fn_1_1E7484(Self732C* arg0) {
    for (int i = 0; i < 4; i++) {
        releaseRef(arg0->arr3C[i]);
        arg0->arr3C[i] = 0;
        releaseRef((Rt*)arg0->arr2C[i]);
        arg0->arr2C[i] = 0;
        releaseRef((Rt*)arg0->arr1C[i]);
        arg0->arr1C[i] = 0;
    }
    fn_80058A3C(arg0);
}

extern "C" void fn_1_1E7568(Self732C* arg0, Holder34* arg1, s32 arg2, u8 arg3) {
    if (arg0->f50 == arg0->f58->count) {
        void* created = fn_8005A8B4(arg0);
        Rt* sp8 = fn_80093924(created);
        fn_8005B9F8(arg0->f54, sp8);
        List* list = arg0->f58;
        s32 cnt = list->count;
        if (cnt < list->cap) {
            list->count = cnt + 1;
        } else {
            fn_800282F4(list, cnt + 1, 4);
        }
        list->items[cnt] = 0;
        fn_800FA234(arg0->f5C, 0, 0);
        releaseRef(sp8);
    }
    u32 idx = (u32)arg0->f50;
    BitList* bits = arg0->f5C;
    if (arg3 != 0) {
        s32 wordIdx = (s32)(idx >> 5);
        if (bits->count != 0 && wordIdx >= 0 && wordIdx < bits->count)
            bits->words[idx >> 5] = bits->words[idx >> 5] | (1u << (idx & 0x1F));
    } else {
        s32 wordIdx = (s32)(idx >> 5);
        if (bits->count != 0 && wordIdx >= 0 && wordIdx < bits->count)
            bits->words[idx >> 5] = bits->words[idx >> 5] & ~(1u << (idx & 0x1F));
    }
    if (arg3 != 0) {
        s32 gOff = *(s32*)((char*)lbl_80239590 + 8);
        Rt* found = (Rt*)*(void**)((char*)arg1->f10->items + *(s32*)((char*)arg1->f44 + gOff * 4) * 4);
        Rt* last = 0;
        s32 cnt = ((List*)found)->count;
        if (cnt != 0)
            last = (Rt*)((List*)found)->items[cnt - 1];
        Rt* target = (Rt*)((List*)arg0->f54)->items[arg0->f50];
        if (last != 0) {
            ((Vt74S*)*(void***)target)->slot74(target, (char*)last + 0xC);
        } else {
            ((Vt74S*)*(void***)target)->slot74(target, lbl_802399F0);
        }
    }
    if (arg0->f58->count != 0 && arg0->f50 >= 0 && arg0->f50 < arg0->f58->count)
        arg0->f58->items[arg0->f50] = (void*)arg2;
    arg0->f50 = arg0->f50 + 1;
}

struct MidObj77 {
    u8 pad000[8];
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct List77 {
    u8 pad000[0x18];
    s32 f18;          // +0x18 (head index, -1 = empty)
    void* (*cb1C)(void* a); // +0x1C (function pointer field)
};

struct Self77 {
    u8 pad000[9];
    u8 byte9;         // +0x09
    u8 pad0A[0x50 - 0x0A];
    s32 f50;          // +0x50
    void* f54;        // +0x54 (list object)
    List* f58;        // +0x58
    BitList* f5C;     // +0x5C
};

struct Arg34 {
    u8 pad000[0x34];
    Holder34* f34;    // +0x34
    u8 pad38[0xE4 - 0x38];
    u32 fE4;          // +0xE4
};

struct Vt58S {
    u8 pad000[0x58];
    void (*slot58)(void* self, void* a);      // +0x58
};

extern "C" void fn_1_1E77C4(Self77* arg0, Arg34* arg1) {
    u32 savedFlags = arg1->fE4;
    Holder34* holder = arg1->f34;
    arg1->fE4 = savedFlags & ~0x200u;
    arg0->byte9 = 1;
    for (s32 i = 0; i < arg0->f50; i++) {
        u32 bit = 1u << (i & 0x1F);
        if ((bit & arg0->f5C->words[i >> 5]) != 0) {
            MidObj77* mid = (MidObj77*)((List*)arg0->f54)->items[i];
            s32 idx = mid->fA + holder->f44[mid->f8];
            List77* list = (List77*)((List*)holder->f10)->items[idx];
            if (list->f18 < 0)
                list->f18 = ((List*)list)->count;
            Rt* node = (Rt*)mid;
            s32 cnt = ((List*)list)->count;
            if (cnt < ((List*)list)->cap) {
                ((List*)list)->count = cnt + 1;
            } else {
                fn_800282F4(list, cnt + 1, 4);
            }
            ((List*)list)->items[cnt] = node;
            fn_800F7BCC(holder, list, idx);
            ((Vt58S*)*(void***)arg1)->slot58(arg1, arg0->f58->items[i]);
            s32 idx2 = mid->fA + holder->f44[mid->f8];
            List77* list2 = (List77*)((List*)holder->f10)->items[idx2];
            void* (*cb)(void*) = list2->cb1C;
            if (cb != 0 && ((List*)list2)->items[((List*)list2)->count - 1] == node)
                cb(holder->f30);
            ((List*)list2)->count = ((List*)list2)->count - 1;
            if (((List*)list2)->count == list2->f18)
                list2->f18 = -1;
            fn_800F7BCC(holder, list2, idx2);
        } else {
            ((Vt58S*)*(void***)arg1)->slot58(arg1, arg0->f58->items[i]);
        }
    }
    arg0->byte9 = 0;
    if ((savedFlags & 0x200) != 0)
        arg1->fE4 = arg1->fE4 | 0x200;
    arg0->f50 = 0;
}

extern "C" void* fn_1_1E79E8(s32 arg1) {
    if (lbl_1_bss_58FB8->f10 > 0)
        return globSlot(arg1);
    return 0;
}

extern "C" s32 fn_1_1E7A18() {
    return lbl_1_bss_58FB8->f244;
}

struct Vt2D8 {
    u8 pad000[0x2D8];
    void (*slot2D8)(void* self, s32* a, s32* b, s32* c, s32* d); // +0x2D8
};

struct Vt64Out {
    u8 pad000[0x64];
    void (*slot64)(void* self, f32* out);     // +0x64
};

extern "C" void fn_1_1E7A2C(s32* arg1, s32* arg2, s32* arg3, s32* arg4, void* arg5) {
    if (lbl_1_bss_58FB8->f10 > 0) {
        Rt* var = globSlot(lbl_1_bss_58FB8->f244);
        if (var == 0) {
            ((Vt2D8*)*(void***)arg5)->slot2D8(arg5, arg1, arg2, arg3, arg4);
            return;
        }
        *arg1 = *(s32*)((char*)var + 0xC);
        *arg2 = *(s32*)((char*)var + 0x10);
        *arg3 = *(s32*)((char*)var + 0x14);
        *arg4 = *(s32*)((char*)var + 0x18);
        return;
    }
    *arg1 = 0;
    *arg2 = 0;
    *arg3 = (s32)lbl_1_bss_56B90;
    *arg4 = (s32)lbl_1_bss_56B94;
}

extern "C" void fn_1_1E7AFC(void* arg0, f32* arg1, f32* arg2, void* arg3) {
    s32 i0, i1, i2, i3;
    if (lbl_1_bss_58FB8->f10 > 0) {
        Rt* var = globSlot(lbl_1_bss_58FB8->f244);
        if (var == 0) {
            ((Vt2D8*)*(void***)arg3)->slot2D8(arg3, &i2, &i1, &i0, &i3);
            i2 = 0;
            i1 = 0;
            i0 = (s32)((Pool340*)lbl_1_bss_566C8)->f4C8;
            i3 = (s32)((Pool340*)lbl_1_bss_566C8)->f4CC;
        } else {
            i2 = *(s32*)((char*)var + 0xC);
            i1 = *(s32*)((char*)var + 0x10);
            i0 = *(s32*)((char*)var + 0x14);
            i3 = *(s32*)((char*)var + 0x18);
        }
    } else {
        i2 = 0;
        i1 = 0;
        i0 = *(s32*)(lbl_1_bss_566C8 + 0x4C8);
        i3 = *(s32*)(lbl_1_bss_566C8 + 0x4CC);
    }
    f32 out[2];
    ((Vt64Out*)*(void***)arg0)->slot64(arg0, out);
    Pool340* pool = (Pool340*)lbl_1_bss_566C8;
    f64 bias = lbl_1_rodata_17390;
    arg1[0] = pool->f4C0 * (out[0] * ((f32)i2 - (f32)bias));
    arg1[1] = pool->f4C4 * (out[1] * ((f32)i1 - (f32)bias));
    arg2[0] = pool->f4C0 * (out[0] * ((f32)(i2 + i0) - (f32)bias));
    arg2[1] = pool->f4C4 * (out[1] * ((f32)(i1 + i3) - (f32)bias));
}
