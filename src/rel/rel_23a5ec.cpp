// REL unit .text 0x23A5EC..0x23AC08: fn_1_23A5EC teardown
// chain (34268 level calling fn_1_23A690, then fn_1_23A838 on
// the +8 list when +0xC is set, final 3CF0, fn_1_236F64 0xD);
// fn_1_23A690 drains the +0x10 list through fn_1_23A7E4;
// fn_1_23A71C/fn_1_23A750 forward to fn_1_23ACB0/fn_1_23A77C;
// fn_1_23A7E4 advances the masked-link cursor;
// fn_1_23A838 is the (retail-expanded) recursive tree teardown
// threading prev results into fn_1_23AC5C/fn_1_23AC30.

typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;

extern char lbl_1_data_34268[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_23A5EC(void* arg0, s16 arg1);
void fn_1_23A690(void* arg0);
void fn_1_23A71C(s32 arg0, s32 arg1);
void fn_1_23A750(s32 arg0, s32 arg1);
s32 fn_1_23A77C(s32 arg0, s32* arg1);
void fn_1_23A7E4(void** arg0);
void fn_1_23A838(void* arg0, void* arg1);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_2A6B1C(void* self, int one);
void fn_1_23AC64(void* arg0);
void fn_1_23ACB0(void* out, void* list, void* val, s32 arg0);
void fn_1_23AE4C(void* out, s32 arg0, s32* arg1);
void fn_1_23AD94(void* arg0, void* arg1);
void* fn_1_23AC60(void* arg0);
void fn_1_23AC5C(void* prev, void* nodeC);
void* fn_1_23AC54(void* arg0);
void fn_1_23AC30(void* prev, void* node, int one);
void fn_1_23AC10(void* node);
void fn_1_23AC0C(void* arg0);
void fn_1_23AC08(void* arg0);
void fn_1_236D24(void* p);
}

extern "C" void* fn_1_23A5EC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34268;
        fn_1_23A690(arg0_);
        if (arg0 + 8 != 0 && *(u32*)(arg0 + 0xC) != 0) {
            fn_1_23A838(arg0 + 8, *(void**)(arg0 + 0xC));
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0xD);
        }
    }
    return arg0_;
}

extern "C" void fn_1_23A690(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* sp8 = *(char**)(arg0 + 0x10);
    while (sp8 != arg0 + 0xC) {
        char* slotC = *(char**)(sp8 + 0xC);
        fn_1_2A6B1C(slotC, 1);
        if (slotC != 0) {
            ((void (**)(void*, int))*(void**)slotC)[8 / 4](slotC, 1);
        }
        fn_1_23A7E4((void**)&sp8);
    }
    fn_1_23AC64(arg0 + 8);
}

extern "C" void fn_1_23A71C(s32 arg0, s32 arg1) {
    s32 spC[2];
    s32 sp8 = arg1;
    fn_1_23ACB0(spC, (void*)(arg0 + 8), &sp8, arg0);
}

extern "C" void fn_1_23A750(s32 arg0, s32 arg1) {
    s32 sp8 = arg1;
    fn_1_23A77C(arg0 + 8, &sp8);
}

extern "C" s32 fn_1_23A77C(s32 arg0, s32* arg1) {
    u32 spC;
    fn_1_23AE4C(&spC, arg0, arg1);
    if (spC == (u32)(arg0 + 4)) {
        return 0;
    }
    u32 sp8 = spC;
    fn_1_23AD94((void*)arg0, &sp8);
    return 1;
}

extern "C" void fn_1_23A7E4(void** arg0) {
    void* varR4 = *(void**)((char*)*arg0 + 4);
    if (varR4 != 0) {
        for (;;) {
            void* nxt = *(void**)varR4;
            if (nxt == 0) {
                break;
            }
            varR4 = nxt;
        }
        *arg0 = varR4;
        return;
    }
    for (;;) {
        void* cur = *arg0;
        void* masked = (void*)((u32)*(void**)((char*)cur + 8) & 0xFFFFFFFEu);
        *arg0 = masked;
        if (cur == *(void**)masked) {
            break;
        }
    }
}

#define PROCESS_LEAF(X)                                                            \
    do {                                                                           \
        if (*(void**)((X) + 0) != 0) {                                             \
            fn_1_23A838(arg0, *(void**)((X) + 0));                                 \
        }                                                                          \
        if (*(void**)((X) + 4) != 0) {                                             \
            fn_1_23A838(arg0, *(void**)((X) + 4));                                 \
        }                                                                          \
        void* prev60 = fn_1_23AC60(arg0_);                                         \
        fn_1_23AC5C(prev60, (X) + 0xC);                                            \
        void* prev54 = fn_1_23AC54(arg0_);                                         \
        fn_1_23AC30(prev54, (X), 1);                                                  \
    } while (0)

extern "C" void fn_1_23A838(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    (void)arg0;
    char* node = (char*)arg1_;
    char* leftRoot = *(char**)(node + 0);
    if (leftRoot != 0) {
        char* L = *(char**)(leftRoot + 0);
        if (L != 0) {
            char* LL = *(char**)(L + 0);
            if (LL != 0) {
                PROCESS_LEAF(LL);
            }
            char* LR = *(char**)(L + 4);
            if (LR != 0) {
                PROCESS_LEAF(LR);
            }
            fn_1_23AC60(arg0_);
            fn_1_23AC54(arg0_);
            fn_1_23AC10(L);
        }
        char* R = *(char**)(leftRoot + 4);
        if (R != 0) {
            char* RL = *(char**)(R + 0);
            if (RL != 0) {
                PROCESS_LEAF(RL);
            }
            char* RR = *(char**)(R + 4);
            if (RR != 0) {
                PROCESS_LEAF(RR);
            }
            fn_1_23AC60(arg0_);
            fn_1_23AC54(arg0_);
            fn_1_23AC10(R);
        }
        fn_1_23AC0C(arg0_);
        fn_1_23AC08(arg0 + 4);
        fn_1_236D24(leftRoot);
    }
    char* rightRoot = *(char**)(node + 4);
    if (rightRoot != 0) {
        char* R = *(char**)(rightRoot + 0);
        if (R != 0) {
            char* RL = *(char**)(R + 0);
            if (RL != 0) {
                PROCESS_LEAF(RL);
            }
            char* RR = *(char**)(R + 4);
            if (RR != 0) {
                PROCESS_LEAF(RR);
            }
            fn_1_23AC60(arg0_);
            fn_1_23AC54(arg0_);
            fn_1_23AC10(R);
        }
        char* RR2 = *(char**)(rightRoot + 4);
        if (RR2 != 0) {
            char* RRL = *(char**)(RR2 + 0);
            if (RRL != 0) {
                PROCESS_LEAF(RRL);
            }
            char* RRR = *(char**)(RR2 + 4);
            if (RRR != 0) {
                PROCESS_LEAF(RRR);
            }
            fn_1_23AC60(arg0_);
            fn_1_23AC54(arg0_);
            fn_1_23AC10(RR2);
        }
        fn_1_23AC0C(arg0_);
        fn_1_23AC08(arg0 + 4);
        fn_1_236D24(rightRoot);
    }
    fn_1_236D24(node);
}
