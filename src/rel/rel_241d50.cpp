// REL unit .text 0x241D50..0x24245C: fn_1_241D50 frees the
// +0x0 word and the object; fn_1_241DB4 parses collision
// groups (GROUP/COLLISIONS_ENABLED loop); fn_1_241ED4 stamps
// lbl_1_data_349DC and destroys the +0xF4 subtree through
// the recursive fn_1_241FEC (242590/242534/24252C/242508 at
// leaves, 242484/242464 mid, 242460/24245C/fn_1_236D24 at
// roots); fn_1_241F74 stamps and registers via
// fn_1_242594/fn_1_2419F0. Arguments checked against the
// retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern s32 lbl_1_data_349D8;
extern char lbl_1_data_349DC[];
extern char lbl_1_rodata_17E6C[];
extern char lbl_1_rodata_17E80[];
extern char lbl_1_rodata_17E88[];
extern char lbl_1_rodata_17EA8[];

extern "C" {
void* fn_1_241D50(void* arg0, s16 arg1);
void fn_1_241DB4(void* arg0, void* arg1);
void* fn_1_241ED4(void* arg0, s16 arg1);
void* fn_1_241F74(void* arg0, void* arg1);
void fn_1_241FEC(void* arg0, void* arg1);
void fn_1_236D24(void* p);
void fn_1_236F64(void* arg0, void* sizeWord, int align);
void fn_1_2528AC(void* a, int n);
void fn_1_252930(void* out, void* str, int n);
void fn_1_25585C(void* a, void* b);
void fn_1_255CC0(void* a, s32* out);
void fn_1_2559BC(void* a, void* b);
u8 fn_1_2526B8(void* a, void* b);
u8 fn_1_252604(void* a, void* b);
void fn_1_27B294(void* a, s32 b, s32 c);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_2417DC(void* msg);
void fn_1_241A70(void* arg0, int zero);
void fn_1_241B54(void* arg0);
void fn_1_242594(void* a, void* b, void* c);
void fn_1_2419F0(void* arg0);
void fn_1_242590(void* arg0);
void fn_1_242534(void* arg0, void* name);
void fn_1_24252C(void* arg0);
void fn_1_242508(void* arg0, void* node, int one);
void fn_1_242484(void* node, int n);
void fn_1_242464(void* node);
void fn_1_242460(void* arg0);
void fn_1_24245C(void* arg0);
}

extern "C" void* fn_1_241D50(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        if (*(void**)(arg0 + 0) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0));
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, (void*)8, 0xD);
        }
    }
    return arg0_;
}

extern "C" void fn_1_241DB4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    void* temp_r29 = *(void**)(*(char**)(*(char**)(arg0 + 0xF0) + 0x124) + 0x70);
    for (;;) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_17E6C) == 0) {
            break;
        }
        u32 buf1C[3];
        fn_1_252930(buf1C, lbl_1_rodata_17E80, 0);
        fn_1_25585C(arg1, buf1C);
        fn_1_2528AC(buf1C, -1);
        s32 spC;
        fn_1_255CC0(arg1, &spC);
        u32 buf10[3];
        fn_1_252930(buf10, lbl_1_rodata_17E80, 0);
        fn_1_25585C(arg1, buf10);
        fn_1_2528AC(buf10, -1);
        s32 sp8;
        fn_1_255CC0(arg1, &sp8);
        fn_1_27B294(temp_r29, spC, sp8);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_17E88) != 0) {
        fn_1_2417DC(lbl_1_rodata_17EA8);
    }
}

extern "C" void* fn_1_241ED4(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_349DC;
        if ((arg0 + 0xF4) != 0 && (arg0 + 0xF4) != 0 && (arg0 + 0xF4) != 0 &&
            (arg0 + 0xF4) != 0 && *(void**)(arg0 + 0xF8) != 0) {
            fn_1_241FEC(arg0 + 0xF4, *(void**)(arg0 + 0xF8));
        }
        fn_1_241A70(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_241F74(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_349DC;
    void* sp8;
    void* spC;
    fn_1_242594(arg0 + 0xF4, &sp8, &spC);
    fn_1_2419F0(arg0_);
    *(void**)(arg0 + 0xF0) = arg1;
    lbl_1_data_349D8 += 1;
    return arg0_;
}

#define FEC_CHILD(arg0_, node)                                                 \
    do {                                                                       \
        if (*(void**)((char*)(node) + 0) != 0) {                               \
            fn_1_241FEC(arg0_, *(void**)((char*)(node) + 0));                  \
        }                                                                      \
        if (*(void**)((char*)(node) + 4) != 0) {                               \
            fn_1_241FEC(arg0_, *(void**)((char*)(node) + 4));                  \
        }                                                                      \
        fn_1_242590(arg0_);                                                    \
        fn_1_242534(arg0_, (char*)(node) + 0xC);                               \
        fn_1_24252C(arg0_);                                                    \
        fn_1_242508(arg0_, node, 1);                                           \
    } while (0)

#define FEC_MID(arg0_, node)                                                   \
    do {                                                                       \
        fn_1_242590(arg0_);                                                    \
        fn_1_242484((char*)(node) + 0xC, -1);                                  \
        fn_1_24252C(arg0_);                                                    \
        fn_1_242464(node);                                                     \
    } while (0)

extern "C" void fn_1_241FEC(void* arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    void* temp_r29 = *(void**)(arg1 + 0);
    if (temp_r29 != 0) {
        void* temp_r28 = *(void**)((char*)temp_r29 + 0);
        if (temp_r28 != 0) {
            void* temp_r27 = *(void**)((char*)temp_r28 + 0);
            if (temp_r27 != 0) {
                FEC_CHILD(arg0, temp_r27);
            }
            void* temp_r27_2 = *(void**)((char*)temp_r28 + 4);
            if (temp_r27_2 != 0) {
                FEC_CHILD(arg0, temp_r27_2);
            }
            FEC_MID(arg0, temp_r28);
        }
        void* temp_r27_3 = *(void**)((char*)temp_r29 + 4);
        if (temp_r27_3 != 0) {
            void* temp_r28_2 = *(void**)((char*)temp_r27_3 + 0);
            if (temp_r28_2 != 0) {
                FEC_CHILD(arg0, temp_r28_2);
            }
            void* temp_r28_3 = *(void**)((char*)temp_r27_3 + 4);
            if (temp_r28_3 != 0) {
                FEC_CHILD(arg0, temp_r28_3);
            }
            FEC_MID(arg0, temp_r27_3);
        }
        fn_1_242460(arg0);
        if ((char*)temp_r29 + 0xC != 0) {
            fn_1_241D50((char*)temp_r29 + 0x14, -1);
            fn_1_241D50((char*)temp_r29 + 0xC, -1);
        }
        fn_1_24245C((char*)arg0 + 4);
        fn_1_236D24(temp_r29);
    }
    void* temp_r27_4 = *(void**)(arg1 + 4);
    if (temp_r27_4 != 0) {
        void* temp_r28_4 = *(void**)((char*)temp_r27_4 + 0);
        if (temp_r28_4 != 0) {
            void* temp_r29_2 = *(void**)((char*)temp_r28_4 + 0);
            if (temp_r29_2 != 0) {
                FEC_CHILD(arg0, temp_r29_2);
            }
            void* temp_r29_3 = *(void**)((char*)temp_r28_4 + 4);
            if (temp_r29_3 != 0) {
                FEC_CHILD(arg0, temp_r29_3);
            }
            FEC_MID(arg0, temp_r28_4);
        }
        void* temp_r28_5 = *(void**)((char*)temp_r27_4 + 4);
        if (temp_r28_5 != 0) {
            void* temp_r29_4 = *(void**)((char*)temp_r28_5 + 0);
            if (temp_r29_4 != 0) {
                FEC_CHILD(arg0, temp_r29_4);
            }
            void* temp_r29_5 = *(void**)((char*)temp_r28_5 + 4);
            if (temp_r29_5 != 0) {
                FEC_CHILD(arg0, temp_r29_5);
            }
            FEC_MID(arg0, temp_r28_5);
        }
        fn_1_242460(arg0);
        if ((char*)temp_r27_4 + 0xC != 0) {
            fn_1_241D50((char*)temp_r27_4 + 0x14, -1);
            fn_1_241D50((char*)temp_r27_4 + 0xC, -1);
        }
        fn_1_24245C((char*)arg0 + 4);
        fn_1_236D24(temp_r27_4);
    }
    if ((arg1 + 0xC) != 0) {
        if ((arg1 + 0x14) != 0 && *(void**)(arg1 + 0x14) != 0) {
            fn_1_236D24(*(void**)(arg1 + 0x14));
        }
        if ((arg1 + 0xC) != 0 && *(void**)(arg1 + 0xC) != 0) {
            fn_1_236D24(*(void**)(arg1 + 0xC));
        }
    }
    fn_1_236D24(arg1_);
}
