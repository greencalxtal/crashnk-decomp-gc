// Only .text 0x183CCC..0x184040; the neighbours live in other units.
// REL unit .text 0x18356C..0x184040: scene entry maintenance.
//   fn_1_18356C stamps arg1's index (arg1+0x54) into the +0x50/+0x20/
//     +0x28 nodes (slot 0x8C, bit clear in their +0x2C bitmasks),
//     removes arg1 from the +0x2C container, and stamps +0x28.
//   fn_1_1837BC/fn_1_183A48 store the time pair (arg4:arg5)*1000000
//     and fn_1_18419C(arg2) into arg1, then (when the stack flag byte
//     is set) resolve the arg0+0x50 entry's float fields through the
//     +0x58 index table, through fn_800EF004/fn_800EF6B8 (or the
//     fn_1_183CCC search), and store the summed pair at +0x168.
//   fn_1_183CCC searches a node's +0x18 list for the entry matching
//     arg0's +0x1C slot, applies fn_800EF004/fn_800EF6B8 or the
//     fn_800EF5A4 registration, and stores the scaled pair.
//   fn_1_183FE0 returns the +0xC field of a resolved entry or 0.
//
// EQUIVALENT: same calls and stores; GC/2.7 scheduling differs in the
// float-pair conversions and list searches.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed long s32;
typedef long long s64;
typedef unsigned long long u64;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_800288A4(void* cont, s32 index);
extern "C" u8 fn_8005A5AC(void* obj, void* klass);
extern "C" void fn_800EF004(void* obj);
extern "C" void fn_800EF6B8(void* obj, void* a, s32 b, s32 c, s32 d);
extern "C" void fn_800EF5A4(void* obj, void* a, s32 b, s32 c, s32 d, void* e, s32 f, float start, float end, u64 v58, u64 len);
extern "C" u64 __cvt_dbl_usll(double v);
extern "C" s64 fn_1_18419C(void* obj, s32 arg);
extern void* lbl_8023E668;
extern float lbl_1_rodata_16FF0;
extern float lbl_1_rodata_17000;

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct BitCont {
    u8 pad00[8];
    s32 wordCount;    // +0x08
    u8 pad0C[4];
    u32* words;       // +0x10
    s32 bitCount;     // +0x14
};

struct Rt {
    void** vt;
    u32 rc;
};

static inline void rtRelease(Rt* p) {
    if (p != 0) {
        p->rc = p->rc - 1;
        if ((p->rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

typedef void (*Slot8CFn)(void* self, void* arg);

struct Node {
    void** vt;        // +0x00
    u8 pad04[0x20 - 0x04];
    Sub* sub20;       // +0x20
    u8 pad24[4];
    s32 f28;          // +0x28
    BitCont* bits;    // +0x2C
};

static inline void stampNode(Node* node, s32 idx) {
    node->f28 = idx;
    ((Slot8CFn*)node->vt)[0x8C / 4](node, node->sub20->items[idx]);
    BitCont* bits = node->bits;
    u32 byteOff = ((u32)idx >> 3) & 0x1FFFFFFC;
    s32 wordIdx = (u32)idx >> 5;
    if (bits->wordCount != 0 && wordIdx >= 0 && wordIdx < bits->wordCount) {
        *(u32*)((char*)bits->words + byteOff) &= ~(1 << (idx & 0x1F));
    }
}

struct Obj56C {
    u8 pad00[0x20];
    Sub* cont20;      // +0x20
    u8 pad24[4];
    Node* node28;     // +0x28
    Sub* cont2C;      // +0x2C
    u8 pad30[0x50 - 0x30];
    void* f50obj;     // +0x50 (has f18 Node*)
};

struct Arg56C {
    u8 pad00[0x54];
    s32 f54;          // +0x54
};

extern "C" void fn_1_18356C(Obj56C* obj, Arg56C* arg1);

struct Arg37BC {
    u8 pad00[0x20];
    s32 f20;          // +0x20
    u8 pad24[0x38 - 0x24];
    s32 f38;          // +0x38
    s32 f3C;          // +0x3C
    s32 f40;          // +0x40
    s32 f44;          // +0x44
    u8 pad48[0x54 - 0x48];
    s32 f54;          // +0x54
    s32 f58;          // +0x58
    u8 pad5C[0xA8 - 0x5C];
    s32 fA8;          // +0xA8
    s32 fAC;          // +0xAC
    u8 padB0[0x160 - 0xB0];
    s32 f160;         // +0x160
    u8 pad164[0x168 - 0x164];
    s32 f168;         // +0x168
    s32 f16C;         // +0x16C
    s32 f170;         // +0x170
    s32 f174;         // +0x174
    s32 f178;         // +0x178
};

struct Obj37BC {
    u8 pad00[0x50];
    void* f50obj;     // +0x50
    u8 pad54[0x58 - 0x54];
    Sub* cont58;      // +0x58
};

struct Holder50 {
    u8 pad00[0x18];
    Node* node18;     // +0x18
    Sub* list1C;      // +0x1C
};

struct SearchEntry {
    u8 pad00[8];
    void* f08;        // +0x08
    u8 pad0C[0x18 - 0x0C];
    void* f18;        // +0x18
    u8 pad1C[0x38 - 0x1C];
    float f38;        // +0x38
    u8 pad3C[4];
    s32 f40;          // +0x40
    s32 f44;          // +0x44
};

static inline void storeTimePair(Obj37BC* arg0, Arg37BC* arg1, s32 arg2, s32 arg4, s32 arg5) {
    arg1->f20 = arg2;
    u64 t = (u64)fn_1_18419C(arg0, arg2);
    arg1->fAC = (s32)t;
    arg1->fA8 = (s32)t;
    u64 prod = (((u64)(u32)arg4 << 32) | (u32)arg5) * 1000000ULL;
    arg1->f3C = (s32)prod;
    arg1->f38 = (s32)(prod >> 32);
    arg1->f44 = 0;
    arg1->f40 = 0;
}

static inline void scaledStore(SearchEntry* entry, s32 hi, s32 lo) {
    u64 pair = ((u64)(u32)hi << 32) | (u32)lo;
    u64 res = __cvt_dbl_usll((float)(u32)(pair >> 18) * entry->f38);
    s64 neg = -(s64)(res << 18);
    entry->f40 = (s32)(neg >> 32);
    entry->f44 = (s32)neg;
}

extern "C" s32 fn_1_183CCC(void* arg0, s32 arg1, s32 arg2, s32 arg4, s32 hi, s32 lo, s32 a, s32 b);

extern "C" void fn_1_1837BC(Obj37BC* arg0, Arg37BC* arg1, s32 arg2, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 flag);

extern "C" void fn_1_183A48(Obj37BC* arg0, Arg37BC* arg1, s32 arg2, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 flag);

struct ObjCCC {
    u8 pad00[0x18];
    Node* node18;     // +0x18
    Sub* list1C;      // +0x1C
};

struct TargetEntry {
    u8 pad00[0xC];
    s32 f0C;          // +0x0C
    u8 pad10[0x18 - 0x10];
    Sub* f18;         // +0x18
    u8 pad1C[0x30 - 0x1C];
    s32 f30;          // +0x30, high word of a 64-bit duration
    u32 f34;          // +0x34, low word
};

static inline SearchEntry* findEntry(Sub* list, void* key) {
    for (s32 i = 0; i < list->count; i++) {
        SearchEntry* e = (SearchEntry*)list->items[i];
        if (e->f08 == key) {
            return e;
        }
    }
    return 0;
}

extern "C" s32 fn_1_183CCC(void* arg0v, s32 arg1, s32 arg2, s32 arg4, s32 hi, s32 lo, s32 a, s32 b) {
    ObjCCC* arg0 = (ObjCCC*)arg0v;
    if (arg2 >= arg0->list1C->count) {
        return 0;
    }
    if (arg0->list1C->items[arg2] == 0) {
        return 0;
    }
    void* node = arg0->node18->sub20->items[arg1];
    void* rt = *(void**)((char*)node + 0x20);
    if (rt == 0 || fn_8005A5AC(rt, lbl_8023E668) == 0) {
        rt = 0;
    }
    Sub* list = *(Sub**)((char*)rt + 0x18);
    SearchEntry* found = findEntry(list, arg0->list1C->items[arg2]);
    if (found != 0) {
        u8 readded = 0;
        for (s32 i = 0; i < list->count; i++) {
            SearchEntry* e = (SearchEntry*)list->items[i];
            if (e->f18 == found) {
                void* key = e->f08;
                fn_800EF004(rt);
                fn_800EF6B8(rt, key, 0, b, 0);
                readded = 1;
                break;
            }
        }
        if (readded == 0) {
            fn_800EF004(rt);
        }
    }
    TargetEntry* target = (TargetEntry*)arg0->list1C->items[arg2];
    if (list->count > 0 &&
        findEntry(target->f18, ((SearchEntry*)list->items[list->count - 1])->f08) == 0) {
        s64 third = (((s64)target->f30 << 32) | target->f34) / 3;
        s32 tmp = target->f0C;
        fn_800EF5A4(rt, target, a, b, 0, &tmp, 0, lbl_1_rodata_17000, lbl_1_rodata_16FF0, third, 0);
    } else {
        fn_800EF6B8(rt, arg0->list1C->items[arg2], a, b, 0);
    }
    scaledStore(findEntry(*(Sub**)((char*)rt + 0x18), arg0->list1C->items[arg2]), hi, lo);
    return 1;
}

extern "C" s32 fn_1_183FE0(Obj37BC* arg0, Arg37BC* arg1, s32 arg2) {
    Holder50* holder = (Holder50*)arg0->f50obj;
    if (holder == 0) {
        return 0;
    }
    Node* node18 = holder->node18;
    void* entryObj = ((void**)node18->sub20->items)[arg1->f54];
    Sub* sub34 = *(Sub**)((char*)entryObj + 0x34);
    if (sub34 != 0 && arg2 <= sub34->count) {
        return *(s32*)((char*)sub34->items[arg2] + 0xC);
    }
    return 0;
}
