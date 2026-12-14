// REL unit .text 0x251D74..0x252354: fn_1_251D74 serializes
// the StiffSpring constraint (BEGIN_CONSTRAINT/StiffSpring,
// TWO_BODIED bool from +0xF8!=0, RIGID_BODY_A id,
// LOCAL_POINT_A vec at joint+0x30, RIGID_BODY_B id when
// two-bodied, LOCAL_POINT_B vec at joint+0x40,
// SPRING_LENGTH float at joint+0x2C, END_CONSTRAINT);
// fn_1_252018 parses it (version>=0x532 TWO_BODIED read
// into flag byte, bodies via fn_1_2531E4 on
// *( *(arg0+0xF0)+0xF0 ), point vecs via fn_1_255C2C,
// joint 0x50 through fn_1_2614B4(made,bodyA100,bodyB100/0),
// field stores into joint +0x2C/+0x30/+0x40, fn_1_258F78,
// fn_1_23A71C on the global list).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_194F0[];
extern char lbl_1_rodata_194FC[];
extern char lbl_1_rodata_19510[];
extern char lbl_1_rodata_1951C[];
extern char lbl_1_rodata_1952C[];
extern char lbl_1_rodata_1953C[];
extern char lbl_1_rodata_1954C[];
extern char lbl_1_rodata_1955C[];
extern char lbl_1_rodata_1956C[];
extern char lbl_1_rodata_1957C[];
extern char lbl_1_rodata_195AC[];
extern void* lbl_1_bss_66474;

extern "C" {
void fn_1_251D74(void* arg0, void* arg1);
void fn_1_252018(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void* fn_1_256920(void* self, void* vec);
void* fn_1_256AE4(void* self, u32 val);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2417DC(const char* msg);
void* fn_1_2531E4(void* coll, void* nameObj);
void fn_1_255C2C(void* self, void* vec);
void fn_1_2557A8(void* self, u8* out);
void fn_1_255EA8(void* self, f32* out);
void* fn_1_236D64(int size, int align);
void* fn_1_2614B4(void* made, void* bodyA100, void* bodyB100);
void fn_1_258F78(void* self);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" void fn_1_251D74(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 hasTwo = *(void**)(arg0 + 0xF8) != 0;
    u32 buf68[3];
    u32 buf5C[3];
    fn_1_252930(buf68, lbl_1_rodata_194FC, 0);
    fn_1_252930(buf5C, lbl_1_rodata_194F0, 0);
    void* p = fn_1_2561E8(arg1, buf68);
    p = fn_1_2561E8(p, buf5C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf5C, -1);
    fn_1_2528AC(buf68, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_19510, 0);
    p = fn_1_2561E8(arg1, buf50);
    fn_1_256AE4(p, hasTwo);
    fn_1_2528AC(buf50, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_1951C, 0);
    p = fn_1_2561E8(arg1, buf44);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF4) + 0x14));
    fn_1_2528AC(buf44, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf38[3];
    fn_1_252930(buf38, lbl_1_rodata_1952C, 0);
    p = fn_1_2561E8(arg1, buf38);
    fn_1_256920(p, *(char**)(arg0 + 0xFC) + 0x30);
    fn_1_2528AC(buf38, -1);
    fn_1_256A7C(arg1, 0);
    if (hasTwo != 0) {
        u32 buf2C[3];
        fn_1_252930(buf2C, lbl_1_rodata_1953C, 0);
        p = fn_1_2561E8(arg1, buf2C);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
        fn_1_2528AC(buf2C, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_1954C, 0);
    p = fn_1_2561E8(arg1, buf20);
    fn_1_256920(p, *(char**)(arg0 + 0xFC) + 0x40);
    fn_1_2528AC(buf20, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_1955C, 0);
    p = fn_1_2561E8(arg1, buf14);
    p = fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0xFC) + 0x2C));
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_1956C, 0);
    p = fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_252018(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 flagTwo;
    f32 vecA[4] __attribute__((aligned(16)));
    f32 vecB[4] __attribute__((aligned(16)));
    f32 springLength;
    flagTwo = 1;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        u32 buf60[3];
        fn_1_252930(buf60, lbl_1_rodata_19510, 0);
        fn_1_25585C(arg1, buf60);
        fn_1_2528AC(buf60, -1);
        fn_1_2557A8(arg1, &flagTwo);
    }
    u32 buf54[3];
    fn_1_252930(buf54, lbl_1_rodata_1951C, 0);
    fn_1_25585C(arg1, buf54);
    fn_1_2528AC(buf54, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF4) =
        fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF4) == 0) {
        fn_1_2417DC(lbl_1_rodata_1957C);
    }
    u32 buf48[3];
    fn_1_252930(buf48, lbl_1_rodata_1952C, 0);
    fn_1_25585C(arg1, buf48);
    fn_1_2528AC(buf48, -1);
    fn_1_255C2C(arg1, vecA);
    if (flagTwo != 0) {
        u32 buf3C[3];
        fn_1_252930(buf3C, lbl_1_rodata_1953C, 0);
        fn_1_25585C(arg1, buf3C);
        fn_1_2528AC(buf3C, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0xF8) =
            fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0),
                        arg0 + 0x18);
        if (*(void**)(arg0 + 0xF8) == 0) {
            fn_1_2417DC(lbl_1_rodata_195AC);
        }
    }
    u32 buf30[3];
    fn_1_252930(buf30, lbl_1_rodata_1954C, 0);
    fn_1_25585C(arg1, buf30);
    fn_1_2528AC(buf30, -1);
    fn_1_255C2C(arg1, vecB);
    u32 buf24[3];
    fn_1_252930(buf24, lbl_1_rodata_1955C, 0);
    fn_1_25585C(arg1, buf24);
    fn_1_2528AC(buf24, -1);
    fn_1_255EA8(arg1, &springLength);
    if (flagTwo != 0) {
        char* made = (char*)fn_1_236D64(0x50, 0x11);
        *(s32*)(made + 4) = 0x50;
        void* var = made;
        if (var != 0) {
            var = fn_1_2614B4(var,
                              *(void**)(*(char**)(arg0 + 0xF4) + 0x100),
                              *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = var;
    } else {
        char* made = (char*)fn_1_236D64(0x50, 0x11);
        *(s32*)(made + 4) = 0x50;
        void* var = made;
        if (var != 0) {
            var = fn_1_2614B4(var,
                              *(void**)(*(char**)(arg0 + 0xF4) + 0x100), 0);
        }
        *(void**)(arg0 + 0xFC) = var;
    }
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x2C) = springLength;
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x30) = vecA[0];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x34) = vecA[1];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x38) = vecA[2];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x3C) = vecA[3];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x40) = vecB[0];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x44) = vecB[1];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x48) = vecB[2];
    *(f32*)(*(char**)(arg0 + 0xFC) + 0x4C) = vecB[3];
    fn_1_258F78(*(void**)(arg0 + 0xFC));
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xFC));
    u32 buf18[3];
    fn_1_252930(buf18, lbl_1_rodata_1956C, 0);
    fn_1_25585C(arg1, buf18);
    fn_1_2528AC(buf18, -1);
}
