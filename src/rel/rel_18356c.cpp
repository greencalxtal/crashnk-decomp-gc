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
extern "C" void fn_800EF5A4(void* obj, void* a, s32 b, s32 c, s32 d, void* e, s32 f, void* g, float h, float i);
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
    Node* node28;     // +0x28
    Sub* cont2C;      // +0x2C
    u8 pad30[0x50 - 0x30];
    void* f50obj;     // +0x50 (has f18 Node*)
};

struct Arg56C {
    u8 pad00[0x54];
    s32 f54;          // +0x54
};

extern "C" void fn_1_18356C(Obj56C* obj, Arg56C* arg1) {
    if (obj->f50obj != 0) {
        Node* node = *(Node**)((char*)obj->f50obj + 0x18);
        stampNode(node, arg1->f54);
    }
    Sub* cont20 = obj->cont20;
    for (s32 i = 0; i < cont20->count; i++) {
        Node* node = (Node*)cont20->items[i];
        stampNode(node, arg1->f54);
    }
    Sub* cont2C = obj->cont2C;
    for (s32 i = 0; i < cont2C->count; i++) {
        void* elem = cont2C->items[i];
        if (elem == arg1) {
            rtRelease((Rt*)elem);
            fn_800288A4(cont2C, i);
            cont2C->items[cont2C->count] = 0;
        }
    }
    if (obj->node28 != 0) {
        stampNode(obj->node28, arg1->f54);
    }
}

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
    s32 f08;          // +0x08
    u8 pad0C[0x38 - 0x10];
    float f38;        // +0x38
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
    u64 res = __cvt_dbl_usll((double)(u32)(pair << 14) * (double)entry->f38);
    s64 neg = -(s64)(res << 18);
    entry->f40 = (s32)(neg >> 32);
    entry->f44 = (s32)neg;
}

extern "C" s32 fn_1_183CCC(void* arg0, s32 arg1, s32 arg2, s32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 flag);

extern "C" void fn_1_1837BC(Obj37BC* arg0, Arg37BC* arg1, s32 arg2, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 flag) {
    storeTimePair(arg0, arg1, arg2, arg4, arg5);
    if (flag != 0) {
        Holder50* holder = (Holder50*)arg0->f50obj;
        if (holder != 0) {
            Sub* cont58 = arg0->cont58;
            s32 idx = arg2 >= cont58->count ? arg2 : ((s32*)cont58->items)[arg2];
            Sub* cont1C = holder->list1C;
            if (idx < cont1C->count) {
                void* target = cont1C->items[idx];
                if (target != 0) {
                    Node* node18 = holder->node18;
                    void* entryObj = ((void**)node18->sub20->items)[arg1->f54];
                    Rt* resolved = (Rt*)(*(void**)((char*)entryObj + 0x20));
                    if (resolved != 0 && fn_8005A5AC(resolved, lbl_8023E668) != 0) {
                    } else {
                        resolved = 0;
                    }
                    fn_800EF004(resolved);
                    fn_800EF6B8(resolved, cont1C->items[idx], arg6, arg7, 0);
                    Sub* sub18 = *(Sub**)((char*)resolved + 0x18);
                    SearchEntry* found = 0;
                    for (s32 i = 0; i < sub18->count; i++) {
                        SearchEntry* cand = (SearchEntry*)sub18->items[i];
                        if (cand->f08 == *(s32*)cont1C->items[idx]) {
                            found = cand;
                            break;
                        }
                    }
                    if (found != 0) {
                        scaledStore(found, arg1->f38, arg1->f3C);
                    }
                }
            }
            Sub* cont58b = arg0->cont58;
            s32 idx2 = arg2 >= cont58b->count ? arg2 : ((s32*)cont58b->items)[arg2];
            Sub* cont1Cb = holder->list1C;
            s32 v170 = 0;
            s32 v174 = 0;
            if (idx2 < cont1Cb->count) {
                void* e = cont1Cb->items[idx2];
                if (e != 0) {
                    v170 = *(s32*)((char*)e + 0x30);
                    v174 = *(s32*)((char*)e + 0x34);
                }
            }
            arg1->f174 = v174;
            arg1->f170 = v170;
            arg1->f16C = arg1->f3C + arg1->f174;
            arg1->f168 = arg1->f38 + arg1->f170;
            arg1->f160 = 0;
            arg1->f178 = arg2;
        }
    }
}

extern "C" void fn_1_183A48(Obj37BC* arg0, Arg37BC* arg1, s32 arg2, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 flag) {
    storeTimePair(arg0, arg1, arg2, arg4, arg5);
    if (flag != 0) {
        Holder50* holder = (Holder50*)arg0->f50obj;
        if (holder != 0) {
            if (arg1->f58 == 2) {
                u64 pairA8 = ((u64)(u32)arg1->fA8 << 32) | (u32)arg1->fAC;
                u64 pair168 = ((u64)(u32)arg1->f168 << 32) | (u32)arg1->f16C;
                if (pairA8 != 0 && pair168 != 0) {
                    if ((s32)arg1->f168 < 0) {
                        Node* node18 = holder->node18;
                        void* entryObj = ((void**)node18->sub20->items)[arg1->f54];
                        Sub* sub18 = *(Sub**)((char*)(*(void**)((char*)entryObj + 0x20)) + 0x18);
                        for (s32 i = 0; i < sub18->count; i++) {
                            SearchEntry* e = (SearchEntry*)sub18->items[i];
                            u64 pair = ((u64)(u32)arg1->f38 << 32) | (u32)arg1->f3C;
                            u64 res = __cvt_dbl_usll((double)(u32)(pair << 14) * (double)e->f38);
                            s64 neg = (s64)(res << 18);
                            e->f44 = arg1->f174 - (s32)(res << 18);
                            e->f40 = arg1->f170 - (s32)(((res << 18) & ~0x3FFFFULL) | ((u32)res >> 14));
                            (void)neg;
                        }
                    }
                }
            }
            Sub* cont58 = arg0->cont58;
            s32 idx = arg2 >= cont58->count ? arg2 : ((s32*)cont58->items)[arg2];
            fn_1_183CCC(holder, arg1->f54, idx, arg4, (u32)arg5, arg6, arg7, flag);
            Sub* cont58b = arg0->cont58;
            s32 idx2 = arg2 >= cont58b->count ? arg2 : ((s32*)cont58b->items)[arg2];
            Sub* cont1C = holder->list1C;
            s32 v170 = 0;
            s32 v174 = 0;
            if (idx2 < cont1C->count) {
                void* e = cont1C->items[idx2];
                if (e != 0) {
                    v170 = *(s32*)((char*)e + 0x30);
                    v174 = *(s32*)((char*)e + 0x34);
                }
            }
            arg1->f174 = v174;
            arg1->f170 = v170;
            arg1->f16C = arg1->f3C + arg1->f174;
            arg1->f168 = arg1->f38 + arg1->f170;
            arg1->f160 = 0;
            arg1->f178 = arg2;
        }
    }
}

struct ObjCCC {
    u8 pad00[0x18];
    Node* node18;     // +0x18
    Sub* list1C;      // +0x1C
};

extern "C" s32 fn_1_183CCC(void* arg0v, s32 arg1, s32 arg2, s32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 flag) {
    ObjCCC* arg0 = (ObjCCC*)arg0v;
    Sub* list1C = arg0->list1C;
    if (arg2 >= list1C->count) {
        return 0;
    }
    u32 offset = arg2 * 4;
    void* target = list1C->items[arg2];
    if (target == 0) {
        return 0;
    }
    Node* node18 = arg0->node18;
    void* resolvedPtr = ((void**)node18->sub20->items)[arg1];
    Rt* var31 = (Rt*)(*(void**)((char*)resolvedPtr + 0x20));
    if (var31 != 0 && fn_8005A5AC(var31, lbl_8023E668) != 0) {
    } else {
        var31 = 0;
    }
    Sub* sub18 = *(Sub**)((char*)var31 + 0x18);
    SearchEntry* found = 0;
    for (s32 i = 0; i < sub18->count; i++) {
        SearchEntry* cand = (SearchEntry*)sub18->items[i];
        if (cand->f08 == *(s32*)target) {
            found = cand;
            break;
        }
    }
    if (found != 0) {
        s32 foundFlag = 0;
        for (s32 i = 0; i < sub18->count; i++) {
            SearchEntry* cand = (SearchEntry*)sub18->items[i];
            if ((void*)cand->f08 == found) {
                fn_800EF004(var31);
                fn_800EF6B8(var31, (void*)cand->f08, 0, arg7, 0);
                foundFlag = 1;
            }
            (void)i;
        }
        if (foundFlag == 0) {
            fn_800EF004(var31);
        }
    }
    void* entryObj = list1C->items[arg2];
    SearchEntry* tailEntry = 0;
    for (s32 i = 0; i < sub18->count; i++) {
        SearchEntry* cand = (SearchEntry*)sub18->items[i];
        if (cand->f08 == *(s32*)entryObj) {
            tailEntry = cand;
            break;
        }
    }
    if (sub18->count > 0 && tailEntry == 0) {
        s64 q = (((s64)*(s32*)((char*)entryObj + 0x30) << 32) | (u32)*(s32*)((char*)entryObj + 0x34)) / 3;
        struct Sp88 {
            s32 hi;
            s32 lo;
            s32 zero10;
            s32 zero14;
            s32 entryF;
        };
        Sp88 sp;
        sp.hi = (s32)(q >> 32);
        sp.lo = (s32)q;
        sp.zero10 = 0;
        sp.zero14 = 0;
        sp.entryF = *(s32*)((char*)entryObj + 0xC);
        fn_800EF5A4(var31, entryObj, arg6, arg7, 0, &sp.entryF, 0, entryObj, lbl_1_rodata_17000, lbl_1_rodata_16FF0);
    } else {
        fn_800EF6B8(var31, entryObj, arg6, arg7, 0);
    }
    SearchEntry* found2 = 0;
    for (s32 i = 0; i < sub18->count; i++) {
        SearchEntry* cand = (SearchEntry*)sub18->items[i];
        if (cand->f08 == *(s32*)entryObj) {
            found2 = cand;
            break;
        }
    }
    if (found2 != 0) {
        scaledStore(found2, (s32)(arg5 >> 32), (s32)arg5);
    }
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
