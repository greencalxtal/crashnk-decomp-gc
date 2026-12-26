// REL unit .text 0x244568..0x244918: fn_1_244568 parses a
// display body (NUM_GEOMETRY_VERTICES/NUM_VERTICES/
// NUM_FACES ints, VERTEX_COLORS gate >=0x517, vertex loop
// via fn_1_255C2C/fn_1_1DA4C4, face loop allocating 0x30
// records with optional color vec4, index loop allocating
// 0x14 records with fn_1_255CC0 tail gated >=0x516);
// fn_1_244918 zeroes nine words. Arguments checked against
// the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_182E4;
extern char lbl_1_rodata_1828C[];
extern char lbl_1_rodata_182A4[];
extern char lbl_1_rodata_182B4[];
extern char lbl_1_rodata_182C0[];
extern char lbl_1_rodata_182D0[];

extern "C" {
void fn_1_244568(void* arg0, void* arg1);
void* fn_1_244918(void* arg0);
void* fn_1_236D64(int size, int align);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n);
void fn_1_25585C(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void fn_1_255F44(void* a, s32* out);
void fn_1_255EA8(void* a, f32* out);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255CC0(void* a, s32* out);
void fn_1_1DA8F8(void* a, s32 n);
void fn_1_244A1C(void* list, s32 n);
void fn_1_1DA4C4(void* obj, void* entry, int one, void* vec);
void fn_1_23A1C8(void* list, void* entry, int one, void** out);
}

extern "C" void fn_1_244568(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* made = fn_1_236D64(0x28, 0x18);
    if (made != 0) {
        fn_1_244918(made);
    }
    *(void**)(arg0 + 0xF4) = made;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf54[3];
    fn_1_252930(buf54, lbl_1_rodata_1828C, 0);
    fn_1_25585C(arg1, buf54);
    fn_1_2528AC(buf54, -1);
    s32 numGeoVerts;
    fn_1_255F44(arg1, &numGeoVerts);
    u32 buf48[3];
    fn_1_252930(buf48, lbl_1_rodata_182A4, 0);
    fn_1_25585C(arg1, buf48);
    fn_1_2528AC(buf48, -1);
    s32 numVerts;
    fn_1_255F44(arg1, &numVerts);
    u32 buf3C[3];
    fn_1_252930(buf3C, lbl_1_rodata_182B4, 0);
    fn_1_25585C(arg1, buf3C);
    fn_1_2528AC(buf3C, -1);
    s32 numFaces;
    fn_1_255F44(arg1, &numFaces);
    if (*(s32*)((char*)arg1 + 8) >= 0x517) {
        u32 buf30[3];
        fn_1_252930(buf30, lbl_1_rodata_182C0, 0);
        fn_1_25585C(arg1, buf30);
        fn_1_2528AC(buf30, -1);
        fn_1_2557A8(arg1, (u8*)((char*)*(void**)(arg0 + 0xF4) + 0x24));
    } else {
        *(u8*)((char*)*(void**)(arg0 + 0xF4) + 0x24) = 0;
    }
    fn_1_1DA8F8(*(void**)(arg0 + 0xF4), numGeoVerts);
    fn_1_244A1C((char*)*(void**)(arg0 + 0xF4) + 0xC, numVerts);
    fn_1_244A1C((char*)*(void**)(arg0 + 0xF4) + 0x18, numFaces);
    s32 i = 0;
    while (i < numGeoVerts) {
        char vec[16];
        fn_1_255C2C(arg1, vec);
        char* obj = *(char**)(arg0 + 0xF4);
        fn_1_1DA4C4(obj,
                   (void*)((char*)*(void**)(obj + 8) +
                           *(s32*)(obj + 4) * 0x10),
                   1, vec);
        i++;
    }
    i = 0;
    while (i < numVerts) {
        char* rec = (char*)fn_1_236D64(0x30, 0x18);
        fn_1_255F44(arg1, (s32*)rec);
        fn_1_255EA8(arg1, (f32*)(rec + 4));
        fn_1_255EA8(arg1, (f32*)(rec + 8));
        fn_1_255C2C(arg1, rec + 0x20);
        if (*(u8*)((char*)*(void**)(arg0 + 0xF4) + 0x24) != 0) {
            fn_1_255C2C(arg1, rec + 0x10);
        } else {
            *(f32*)(rec + 0x10) = lbl_1_rodata_182E4;
            *(f32*)(rec + 0x14) = lbl_1_rodata_182E4;
            *(f32*)(rec + 0x18) = lbl_1_rodata_182E4;
            *(f32*)(rec + 0x1C) = lbl_1_rodata_182E4;
        }
        char* list = (char*)*(void**)(arg0 + 0xF4) + 0xC;
        void* localPtr = rec;
        fn_1_23A1C8(list,
                    (void*)((char*)*(void**)(list + 8) +
                            *(s32*)(list + 4) * 4),
                    1, &localPtr);
        i++;
    }
    i = 0;
    while (i < numFaces) {
        char* rec = (char*)fn_1_236D64(0x14, 0x18);
        fn_1_255F44(arg1, (s32*)(rec + 0));
        fn_1_255F44(arg1, (s32*)(rec + 4));
        fn_1_255F44(arg1, (s32*)(rec + 8));
        fn_1_255F44(arg1, (s32*)(rec + 0xC));
        if (*(s32*)((char*)arg1 + 8) >= 0x516) {
            fn_1_255CC0(arg1, (s32*)(rec + 0x10));
        } else {
            *(s32*)(rec + 0x10) = 0;
        }
        char* list = (char*)*(void**)(arg0 + 0xF4) + 0x18;
        void* localPtr = rec;
        fn_1_23A1C8(list,
                    (void*)((char*)*(void**)(list + 8) +
                            *(s32*)(list + 4) * 4),
                    1, &localPtr);
        i++;
    }
    u32 buf24[3];
    fn_1_252930(buf24, lbl_1_rodata_182D0, 0);
    fn_1_25585C(arg1, buf24);
    fn_1_2528AC(buf24, -1);
}

extern "C" void* fn_1_244918(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 0x00) = 0;
    *(s32*)(arg0 + 0x04) = 0;
    *(s32*)(arg0 + 0x08) = 0;
    *(s32*)(arg0 + 0x0C) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    return arg0_;
}
