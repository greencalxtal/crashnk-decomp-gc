// REL unit .text 0x24966C..0x249948 region (through
// fn_1_249948): fn_1_24966C serializes the KeyFrame action
// (BEGIN_ACTION/KeyFrame pair, RIGID_BODY, BEGIN_KEYFRAME
// loop over entries located through fn_1_249F9C chunks:
// TIME via fn_1_2566A8, POSITION via fn_1_256920,
// ORIENTATION via fn_1_256704, depth counter at +0x78);
// fn_1_249948 parses it back (RIGID_BODY lookup via
// fn_1_2531E4, first keyframe through fn_1_25BFC0 with a
// packed pos/matrix stack struct, then a BEGIN_KEYFRAME
// peek loop appending through fn_1_25C590, END_ACTION
// check via fn_1_252604). Arguments checked against the
// retail registers (return-chained fn_1_2561E8 self;
// alloc-first fn_1_25BFC0).

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern float lbl_1_rodata_189FC;
extern char lbl_1_rodata_189B0[];
extern char lbl_1_rodata_189BC[];
extern char lbl_1_rodata_189CC[];
extern char lbl_1_rodata_189D4[];
extern char lbl_1_rodata_189E0[];
extern char lbl_1_rodata_189EC[];
extern char lbl_1_rodata_18A00[];
extern char lbl_1_rodata_18A10[];
extern char lbl_1_rodata_18A1C[];
extern char lbl_1_rodata_18A28[];
extern char lbl_1_rodata_18A48[];

extern "C" {
void fn_1_24966C(void* arg0, void* arg1);
void fn_1_249948(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_2566A8(void* self, void* val);
void fn_1_256920(void* self, void* vec);
void fn_1_256704(void* self, void* quat);
void* fn_1_249F9C(void* base, u32 idx);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
unsigned char fn_1_2526B8(void* a, void* b);
unsigned char fn_1_252604(void* a, void* b);
void fn_1_2417DC(const char* msg);
void* fn_1_2531E4(void* a, void* b);
void fn_1_255A80(void* a, s32* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255B18(void* a, void* mat);
void* fn_1_236D64(int size, int align);
void* fn_1_25BFC0(void* self, void* body, void* timePair, void* pos, void* mat, int flag);
void fn_1_25C590(void* self, void* timePair, void* pos, void* mat);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2AA5AC(void* a, void* b);
}

struct TimePair {
    s32 time;
    f32 timeF;
};

extern "C" void fn_1_24966C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf68[3];
    u32 buf5C[3];
    fn_1_252930(buf68, lbl_1_rodata_18A00, 0);
    fn_1_252930(buf5C, lbl_1_rodata_189B0, 0);
    void* p = fn_1_2561E8(arg1, buf68);
    p = fn_1_2561E8(p, buf5C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf5C, -1);
    fn_1_2528AC(buf68, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_18A10, 0);
    p = fn_1_2561E8(arg1, buf50);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
    fn_1_2528AC(buf50, -1);
    fn_1_256A7C(arg1, 0);
    u32 i = 0;
    while ((s32)i < *(s32*)(*(char**)(arg0 + 0xF4) + 0x38) - 1) {
        char* f4 = *(char**)(arg0 + 0xF4);
        u32 idx = i + (u32)*(s32*)(f4 + 0x34);
        u32 perChunk = *(u32*)(f4 + 0x20);
        char* chunk = (char*)fn_1_249F9C(f4 + 0x24, idx / perChunk);
        char* entry = chunk + (idx % perChunk) * 0x60;
        u32 buf8[3];
        fn_1_252930(buf8, lbl_1_rodata_189BC, 0);
        p = fn_1_2561E8(arg1, buf8);
        fn_1_2528AC(buf8, -1);
        fn_1_256A7C(arg1, 0);
        *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
        u32 buf14[3];
        fn_1_252930(buf14, lbl_1_rodata_189CC, 0);
        p = fn_1_2561E8(arg1, buf14);
        fn_1_2566A8(p, entry);
        fn_1_2528AC(buf14, -1);
        fn_1_256A7C(arg1, 0);
        u32 buf20[3];
        fn_1_252930(buf20, lbl_1_rodata_189D4, 0);
        p = fn_1_2561E8(arg1, buf20);
        fn_1_256920(p, entry + 0x10);
        fn_1_2528AC(buf20, -1);
        fn_1_256A7C(arg1, 0);
        u32 buf2C[3];
        fn_1_252930(buf2C, lbl_1_rodata_189E0, 0);
        p = fn_1_2561E8(arg1, buf2C);
        fn_1_256704(p, entry + 0x20);
        fn_1_2528AC(buf2C, -1);
        fn_1_256A7C(arg1, 0);
        *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
        u32 buf38[3];
        fn_1_252930(buf38, lbl_1_rodata_189EC, 0);
        p = fn_1_2561E8(arg1, buf38);
        fn_1_2528AC(buf38, -1);
        fn_1_256A7C(arg1, 0);
        i += 1;
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_18A1C, 1);
    p = fn_1_2561E8(arg1, buf44);
    fn_1_2528AC(buf44, -1);
    fn_1_256A7C(arg1, 0);
}

static void packKeyFrame(f32* dst, f32* pos, f32* mat) {
    dst[0] = pos[0];
    dst[1] = pos[1];
    dst[2] = pos[2];
    dst[3] = pos[3];
    dst[4] = mat[0];
    dst[5] = mat[4];
    dst[6] = mat[5];
    dst[7] = mat[6];
    dst[8] = mat[7];
    dst[9] = mat[8];
    dst[10] = mat[9];
    dst[11] = mat[10];
    dst[12] = mat[11];
    dst[13] = mat[12];
    dst[14] = mat[13];
    dst[15] = mat[14];
    dst[16] = mat[15];
}

extern "C" void fn_1_249948(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf8C[3];
    fn_1_252930(buf8C, lbl_1_rodata_18A10, 0);
    fn_1_25585C(arg1, buf8C);
    fn_1_2528AC(buf8C, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF8) =
        fn_1_2531E4(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_18A28);
    }
    TimePair timePair;
    timePair.time = 0;
    timePair.timeF = lbl_1_rodata_189FC;
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_189BC, 0);
    fn_1_25585C(arg1, buf80);
    fn_1_2528AC(buf80, -1);
    TimePair timeRead;
    timeRead.time = 0;
    timeRead.timeF = lbl_1_rodata_189FC;
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_189CC, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    fn_1_255A80(arg1, &timeRead.time);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_189D4, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    f32 pos[4];
    fn_1_255C2C(arg1, pos);
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_189E0, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    f32 mat[16];
    fn_1_255B18(arg1, mat);
    u32 buf74[3];
    fn_1_252930(buf74, lbl_1_rodata_189EC, 0);
    fn_1_25585C(arg1, buf74);
    fn_1_2528AC(buf74, -1);
    timePair.time = timeRead.time;
    timePair.timeF = timeRead.timeF;
    f32 packed[20];
    packKeyFrame(packed, pos, mat);
    char* made = (char*)fn_1_236D64(0x4C, 0x11);
    *(s32*)(made + 4) = 0x4C;
    void* res = made;
    if (made != 0) {
        TimePair tp18;
        tp18.time = timePair.time;
        tp18.timeF = timePair.timeF;
        res = fn_1_25BFC0(made,
                           *(void**)(*(char**)(arg0 + 0xF8) + 0x100),
                           &tp18, packed, packed + 4, 1);
    }
    *(void**)(arg0 + 0xF4) = res;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    while (1) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_189BC) == 0) {
            break;
        }
        TimePair tpA0;
        tpA0.time = 0;
        tpA0.timeF = lbl_1_rodata_189FC;
        u32 buf20[3];
        fn_1_252930(buf20, lbl_1_rodata_189CC, 0);
        fn_1_25585C(arg1, buf20);
        fn_1_2528AC(buf20, -1);
        fn_1_255A80(arg1, &tpA0.time);
        u32 buf2C[3];
        fn_1_252930(buf2C, lbl_1_rodata_189D4, 0);
        fn_1_25585C(arg1, buf2C);
        fn_1_2528AC(buf2C, -1);
        f32 pos2[4];
        fn_1_255C2C(arg1, pos2);
        u32 buf38[3];
        fn_1_252930(buf38, lbl_1_rodata_189E0, 0);
        fn_1_25585C(arg1, buf38);
        fn_1_2528AC(buf38, -1);
        f32 mat2[16];
        fn_1_255B18(arg1, mat2);
        u32 buf44[3];
        fn_1_252930(buf44, lbl_1_rodata_189EC, 0);
        fn_1_25585C(arg1, buf44);
        fn_1_2528AC(buf44, -1);
        TimePair tp10;
        tp10.time = tpA0.time;
        tp10.timeF = tpA0.timeF;
        f32 packed2[20];
        packKeyFrame(packed2, pos2, mat2);
        fn_1_25C590(*(void**)(arg0 + 0xF4), &tp10, packed2, packed2 + 4);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_18A1C) != 0) {
        fn_1_2417DC(lbl_1_rodata_18A48);
    }
    fn_1_2AA5AC(*(void**)(*(char**)(arg0 + 0xF0) + 0x124),
                *(void**)(arg0 + 0xF4));
}
