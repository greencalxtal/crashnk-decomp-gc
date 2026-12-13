// REL unit .text 0x2440F8..0x24441C: fn_1_2440F8 parses
// NO_COLLISION pairs (RIGID_BODY/PRIMITIVE lookup through
// fn_1_25274C, resolution via fn_1_254BEC slot 0x28,
// fn_1_27B1D4 link); fn_1_244314 stamps lbl_1_data_34B74,
// destroys the +0xF4 subtree via fn_1_24441C and the base
// via fn_1_241A70; fn_1_2443A4 stamps, zeroes +0xF4..FC,
// registers via fn_1_2419F0 and bumps lbl_1_data_34B70.
// Arguments checked against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern s32 lbl_1_data_34B70;
extern char lbl_1_data_34B74[];
extern char lbl_1_rodata_181D0[];
extern char lbl_1_rodata_181DC[];
extern char lbl_1_rodata_18204[];
extern char lbl_1_rodata_18214[];
extern char lbl_1_rodata_18234[];

extern "C" {
void fn_1_2440F8(void* arg0, void* arg1);
void* fn_1_244314(void* arg0, s16 arg1);
void* fn_1_2443A4(void* arg0, void* arg1);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
u8 fn_1_2526B8(void* a, void* b);
u8 fn_1_252604(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n, ...);
u8 fn_1_25274C(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void* fn_1_254BEC(void* a, void* b);
void fn_1_27B1D4(void* a, void* b, void* c);
void fn_1_2417DC(void* msg);
void fn_1_241A70(void* arg0, int zero);
void fn_1_236F64(void* arg0, void* sizeWord, int align);
void fn_1_24441C(void* a, int zero);
void fn_1_241B54(void* arg0);
void fn_1_2419F0(void* arg0);
}

static inline void* resolveBody(void* arg0, void* arg1, void* baseF0,
                                void* found) {
    u32 buf[3];
    fn_1_252930(buf, lbl_1_rodata_181D0, 0, baseF0);
    u8 flag = fn_1_25274C((char*)arg0 + 0xE0, buf);
    fn_1_2528AC(buf, -1);
    if (flag == 0) {
        u32 buf2[3];
        fn_1_252930(buf2, lbl_1_rodata_181DC, 0);
        flag = fn_1_25274C((char*)arg0 + 0xE0, buf2);
        fn_1_2528AC(buf2, -1);
        if (flag == 0) {
            return 0;
        }
    }
    void* obj = fn_1_254BEC(found, (char*)arg0 + 0x18);
    (void)arg1;
    return ((void* (**)(void*))*(void**)obj)[0x28 / 4](obj);
}

extern "C" void fn_1_2440F8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    void* temp_r30 =
        *(void**)(*(char**)(*(char**)(arg0 + 0xF0) + 0x124) + 0x70);
    for (;;) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18204) == 0) {
            break;
        }
        fn_1_255FD4(arg1, arg0 + 0x18);
        fn_1_2559BC(arg1, arg0 + 0xE0);
        void* baseF0 = *(void**)(arg0 + 0xF0);
        void* foundA = *(void**)((char*)baseF0 + 0xF0);
        void* varA = resolveBody(arg0_, arg1, baseF0, foundA);
        fn_1_255FD4(arg1, arg0 + 0x18);
        fn_1_2559BC(arg1, arg0 + 0xE0);
        void* baseF0_2 = *(void**)(arg0 + 0xF0);
        void* foundB = *(void**)((char*)baseF0_2 + 0xF0);
        void* varB = resolveBody(arg0_, arg1, baseF0_2, foundB);
        fn_1_27B1D4(temp_r30, varA, varB);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_18214) != 0) {
        fn_1_2417DC(lbl_1_rodata_18234);
    }
}

extern "C" void* fn_1_244314(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34B74;
        if ((arg0 + 0xF4) != 0 && (arg0 + 0xF4) != 0 && (arg0 + 0xF4) != 0) {
            fn_1_24441C(arg0 + 0xF4, 0);
        }
        fn_1_241A70(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2443A4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_34B74;
    *(void**)(arg0 + 0xF4) = 0;
    *(void**)(arg0 + 0xF8) = 0;
    *(void**)(arg0 + 0xFC) = 0;
    fn_1_2419F0(arg0_);
    *(void**)(arg0 + 0xF0) = arg1;
    lbl_1_data_34B70 += 1;
    return arg0_;
}
