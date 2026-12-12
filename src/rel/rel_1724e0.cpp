// REL unit .text 0x1724E0..0x172D54: fn_1_1724E0 is the second
// sound-object constructor (like fn_1_16A300 but with the 0x9C blob
// through fn_1_1782E0, a 0x14 pool with stack-arg count, the
// fn_1_176E10 path when the stack pair equals lbl_1_bss_490A8, both
// 0x80 config copies when non-equal, and a second pool). fn_1_1729AC
// is its teardown: slot-driven drains of both lists, fn_1_16AD88
// releases, fn_1_178390 on the blob, singleton clears.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

extern "C" {
extern void fn_1_169A60(void** out, void* list);
extern void fn_1_169A54(void** out, void* list);
extern void fn_1_169C58(void** out, void* list);
extern void fn_1_169C4C(void** out, void* list);
extern void* fn_1_16A794(void* holder, void* obj, s32 a, s32 b);
extern void fn_1_16AD88(void* obj);
extern void fn_1_175C7C(void* self, void* node, s32 arg);
extern void fn_1_1760E8(void* obj);
extern void* fn_1_176E10(void* a, void* b, void* pair);
extern void* fn_1_1782E0(void* a, void* b, s32 flag);
extern void fn_1_178390(void* obj, s32 arg);
extern void fn_80006E00(void* obj);
extern void* memcpy(void* dst, const void* src, u32 n);
extern char lbl_1_data_1E204;
extern char lbl_1_data_1E228;
}

struct Rel1724E0Pair {
    s32 f0;
    u16 f4;
};

extern "C" Rel1724E0Pair lbl_1_bss_490A8;

struct Rel1724E0Big {
    u8 pad0[8];
    void* f8;
    void* fC;
    s32 f10;
};

extern "C" Rel1724E0Big* lbl_1_bss_49064;

struct Rel1724E0Pool {
    void* f0;
    void* f4;
    void* f8;
    void* fC;
    void* f10;
    s32 f14;
    s32 f18;
};

struct Rel1724E0Wrap {
    void* f0;
    Rel1724E0Pool* f4;
    void* f8;
};

struct Rel1724E0Obj {
    void* f0;
    s32 f4;
    s32 f8;
    Rel1724E0Wrap* fC;
    s32 f10;
    void* f14;
    void* f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    f32 f28;
    u8 f2C;
    u8 f2D;
    u8 pad2E[2];
    void* f30;
    void* f34;
    u32 f38;
    s32 f3C;
    void* f40;
    s32 f44;
    s32 f48;
    void* f4C;
};

struct Rel1724E0CfgTarget {
    u8 pad0[8];
    u8 f8;
};

typedef void* (*Rel1724E0Alloc)(void* holder, u32 size);
typedef void (*Rel1724E0Free2C)(void* holder, void* arg);
typedef u8 (*Rel1724E0Slot10)(void* obj);
#define REL1724E0_ALLOC(holder, size) \
    ((Rel1724E0Alloc)(*(void***)holder)[0x1C / 4])(holder, size)
#define REL1724E0_FREE2C(holder, arg) \
    ((Rel1724E0Free2C)(*(void***)holder)[0x2C / 4])(holder, arg)

static void Rel1724E0BuildPool(Rel1724E0Pool* pool, void* holder, s32 count) {
    char* base;
    char* node;
    s32 i;
    s32 off;
    pool->f0 = holder;
    pool->f18 = count;
    pool->f14 = 0;
    pool->f4 = REL1724E0_ALLOC(holder, (count + 2) * 0xC);
    base = (char*)pool->f4;
    pool->f10 = base;
    *(void**)base = base;
    *(void**)(base + 4) = base;
    pool->f8 = base;
    i = 1;
    off = 0xC;
    for (;;) {
        if (!(i < count + 2)) {
            break;
        }
        i++;
        node = base + off;
        *(void**)node = node + 0xC;
        off += 0xC;
        *(void**)(node + 4) = node - 0xC;
    }
    *(void**)(base + 0x10) = base + count * 0xC + 0xC;
    *(void**)(base + count * 0xC + 0xC) = base + 0xC;
    pool->fC = base + 0xC;
}

extern "C" void* fn_1_1724E0(Rel1724E0Obj* self, void* holder, s32 arg2, s32 arg3, s32 arg4,
                             s32 arg5, s32 arg6, s32 arg7, s32 stack8, Rel1724E0Pair* pair, u8 stack10) {
    Rel1724E0Big* big = lbl_1_bss_49064;
    s32 flag = 1;
    void* r;
    Rel1724E0Wrap* wrap;
    self->f0 = holder;
    self->f4 = 1;
    self->f8 = arg5;
    self->f10 = arg4;
    self->f1C = 0x14;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0.1f;
    self->f2C = stack10;
    self->f2D = 0;
    self->f38 = 0;
    self->f3C = arg2;
    self->f44 = 0;
    self->f48 = arg3;
    big->fC = self;
    if (pair->f0 == lbl_1_bss_490A8.f0 && pair->f4 == lbl_1_bss_490A8.f4) {
        flag = 0;
    }
    r = REL1724E0_ALLOC(holder, 0x9C);
    if (r != 0) {
        r = fn_1_1782E0(holder, holder, flag);
    }
    self->f4C = r;
    wrap = (Rel1724E0Wrap*)REL1724E0_ALLOC(holder, 0xC);
    if (wrap != 0) {
        Rel1724E0Pool* pool1;
        wrap->f0 = holder;
        wrap->f8 = 0;
        pool1 = (Rel1724E0Pool*)REL1724E0_ALLOC(holder, 0x1C);
        if (pool1 != 0) {
            Rel1724E0BuildPool(pool1, holder, stack8);
            wrap->f4 = pool1;
        }
    }
    self->fC = wrap;
    if (pair->f0 != lbl_1_bss_490A8.f0 || pair->f4 != lbl_1_bss_490A8.f4) {
        void* o = REL1724E0_ALLOC(holder, 0x8C);
        void* cfgSrc;
        void* cfgDst;
        if (o != 0) {
            *(void**)o = 0;
            *(void**)((char*)o + 4) = &lbl_1_data_1E228;
            *(void**)((char*)o + 4) = &lbl_1_data_1E204;
        }
        self->f14 = fn_1_16A794(holder, o, arg6, arg7);
        big->f10 = (s32)self->f14;
        cfgSrc = (char*)self->f4C + 0x1C;
        cfgDst = *(void**)((char*)self->f14 + 4);
        if (cfgSrc != 0) {
            memcpy((char*)cfgDst + 8, cfgSrc, 0x80);
            *(u8*)((char*)cfgDst + 0x88) = 1;
        } else {
            *(u8*)((char*)cfgDst + 0x88) = 0;
        }
    } else {
        self->f14 = 0;
    }
    r = REL1724E0_ALLOC(holder, 0x98);
    if (r != 0) {
        r = fn_1_176E10(r, holder, &lbl_1_bss_490A8);
    }
    self->f18 = fn_1_16A794(holder, r, arg6, arg7);
    {
        void* cfgSrc = (char*)self->f4C + 0x1C;
        void* cfgDst = *(void**)((char*)self->f18 + 4);
        if (cfgSrc != 0) {
            memcpy((char*)cfgDst + 8, cfgSrc, 0x80);
            *(u8*)((char*)cfgDst + 0x88) = 1;
        } else {
            *(u8*)((char*)cfgDst + 0x88) = 0;
        }
    }
    {
        Rel1724E0Pool* pool2 = (Rel1724E0Pool*)REL1724E0_ALLOC(holder, 0x1C);
        if (pool2 != 0) {
            Rel1724E0BuildPool(pool2, holder, arg2);
        }
        self->f30 = pool2;
    }
    self->f34 = REL1724E0_ALLOC(holder, arg2 * 2);
    self->f40 = REL1724E0_ALLOC(holder, arg3 * 0xC);
    return self;
}

struct Rel1729ACNode {
    Rel1729ACNode* next;
    Rel1729ACNode* prev;
    void* f8;
};

extern "C" void* fn_1_1729AC(Rel1724E0Obj* self, s16 arg1) {
    Rel1724E0Big* big;
    void* var;
    if (self != 0) {
        void* first;
        void* end;
        Rel1729ACNode* cur;
        fn_1_1760E8(self);
        {
            Rel1724E0Wrap* wrap = self->fC;
            void* first;
            void* end;
            void* cur;
            fn_1_169A60(&first, wrap->f4);
            wrap->f8 = first;
            fn_1_169A54(&end, wrap->f4);
            cur = wrap->f8;
            var = (cur == end) ? 0 : *(void**)((char*)cur + 8);
            while (var != 0) {
                fn_1_175C7C(self, var, 3);
                fn_1_169A60(&first, wrap->f4);
                wrap->f8 = first;
                fn_1_169A54(&end, wrap->f4);
                cur = wrap->f8;
                var = (cur == end) ? 0 : *(void**)((char*)cur + 8);
            }
        }
        big = lbl_1_bss_49064;
        REL1724E0_FREE2C(self->f0, self->f40);
        REL1724E0_FREE2C(self->f0, self->f34);
        {
            Rel1724E0Pool* pool = (Rel1724E0Pool*)self->f30;
            if (pool != 0) {
                void* pfirst;
                void* pend;
                void* pend2;
                Rel1729ACNode* pcur;
                fn_1_169C58(&pfirst, pool);
                pcur = (Rel1729ACNode*)pfirst;
                for (;;) {
                    fn_1_169C4C(&pend, pool);
                    if (pcur == (Rel1729ACNode*)pend) {
                        break;
                    }
                    {
                        Rel1729ACNode* tmp;
                        fn_1_169C4C(&pend2, pool);
                        tmp = pcur;
                        if (tmp != (Rel1729ACNode*)pend2) {
                            Rel1729ACNode* next = tmp->next;
                            if (tmp == *(Rel1729ACNode**)((char*)pool + 8)) {
                                *(Rel1729ACNode**)((char*)pool + 8) = next;
                            }
                            tmp->next->prev = tmp->prev;
                            tmp->prev->next = tmp->next;
                            tmp->next = *(Rel1729ACNode**)((char*)pool + 0xC);
                            tmp->prev = (*(Rel1729ACNode**)((char*)pool + 0xC))->prev;
                            (*(Rel1729ACNode**)((char*)pool + 0xC))->prev->next = tmp;
                            (*(Rel1729ACNode**)((char*)pool + 0xC))->prev = tmp;
                            *(Rel1729ACNode**)((char*)pool + 0xC) = tmp;
                            *(s32*)((char*)pool + 0x14) -= 1;
                            pcur = next;
                        }
                    }
                }
                REL1724E0_FREE2C(pool->f0, pool->f4);
            }
            REL1724E0_FREE2C(pool->f0, pool);
        }
        fn_1_16AD88(self->f18);
        if (self->f14 != 0) {
            fn_1_16AD88(self->f14);
            if ((void*)big->f10 == self->f14) {
                big->f10 = 0;
            }
        }
        if (self->fC != 0) {
            void* wrap = *(void**)((char*)self->fC + 4);
            if (wrap != 0) {
                void* wfirst;
                void* wend;
                void* wend2;
                Rel1729ACNode* wcur;
                fn_1_169A60(&wfirst, wrap);
                wcur = (Rel1729ACNode*)wfirst;
                for (;;) {
                    fn_1_169A54(&wend, wrap);
                    if (wcur == (Rel1729ACNode*)wend) {
                        break;
                    }
                    {
                        Rel1729ACNode* tmp;
                        fn_1_169A54(&wend2, wrap);
                        tmp = wcur;
                        if (tmp != (Rel1729ACNode*)wend2) {
                            Rel1729ACNode* next = tmp->next;
                            if (tmp == *(Rel1729ACNode**)((char*)wrap + 8)) {
                                *(Rel1729ACNode**)((char*)wrap + 8) = next;
                            }
                            tmp->next->prev = tmp->prev;
                            tmp->prev->next = tmp->next;
                            tmp->next = *(Rel1729ACNode**)((char*)wrap + 0xC);
                            tmp->prev = (*(Rel1729ACNode**)((char*)wrap + 0xC))->prev;
                            (*(Rel1729ACNode**)((char*)wrap + 0xC))->prev->next = tmp;
                            (*(Rel1729ACNode**)((char*)wrap + 0xC))->prev = tmp;
                            *(Rel1729ACNode**)((char*)wrap + 0xC) = tmp;
                            *(s32*)((char*)wrap + 0x14) -= 1;
                            wcur = next;
                        }
                    }
                }
                REL1724E0_FREE2C(*(void**)wrap, *(void**)((char*)wrap + 4));
            }
            REL1724E0_FREE2C(*(void**)self->fC, self->fC);
        }
        fn_1_178390(self->f4C, -1);
        REL1724E0_FREE2C(*(void**)self->f4C, self->f4C);
        if (big->fC == self) {
            big->fC = 0;
        }
        if (arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
