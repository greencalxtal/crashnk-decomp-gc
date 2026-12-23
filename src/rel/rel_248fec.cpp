// REL unit .text 0x248FEC..0x2491D4 region (through
// fn_1_2491D4): fn_1_248FEC serializes inline geometry
// (BEGIN_GEOMETRY/Inline pair, vertex count + vec4 loop,
// index count + u16 triple loop via fn_1_256970,
// END_GEOMETRY); fn_1_2491D4 parses it back (vertex array
// via fn_1_236CD0/fn_800071D4, fn_1_255C2C reads, index
// array via fn_1_255C78 triples, fn_1_2ED7D4/fn_1_2ED510
// upload, fn_80006EF0 register). Arguments checked against
// the retail registers (return-chained fn_1_2561E8 self).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern char lbl_1_rodata_18988[];
extern char lbl_1_rodata_18998[];
extern char lbl_1_rodata_189A0[];
extern "C" {
void fn_1_2493F0();
void fn_1_2493EC();
void fn_1_231E0C();
void fn_1_2493CC();
}

extern "C" {
void fn_1_248FEC(void* arg0, void* arg1);
void fn_1_2491D4(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256CC0(void* self, s32 count);
void fn_1_256920(void* self, void* vec, void* vertex);
void fn_1_256970(void* self, u16 value);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_255F44(void* a, s32* out);
void* fn_1_236CD0(s32 size, int align);
void* fn_800071D4(void* self, void* a, void* b, s32 c, s32 d);
void fn_1_255C2C(void* a, void* vec);
void* fn_1_236D64(int size, int align);
void* fn_1_2EDBD8(void* arg0);
void fn_1_2ED7D4(void* self, void* buf, s32 n);
void fn_1_255C78(void* a, u16* out);
void fn_1_2ED510(void* self, void* buf, s32 n);
void fn_80006EF0(void* a, void* b, void* c, int zero);
void fn_1_23A71C(void* list, void* obj);
void fn_1_236D24(void* p);
void fn_1_25585C(void* a, void* b);
}

extern "C" void fn_1_248FEC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf28[3];
    u32 buf1C[3];
    fn_1_252930(buf28, lbl_1_rodata_18988, 0);
    fn_1_252930(buf1C, lbl_1_rodata_18998, 0);
    void* p = fn_1_2561E8(arg1, buf28);
    p = fn_1_2561E8(p, buf1C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf1C, -1);
    fn_1_2528AC(buf28, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    char* objF4 = *(char**)(arg0 + 0xF4);
    s32 temp_r28 = *(s32*)(objF4 + 0x14);
    s32 temp_r27 = *(s32*)(objF4 + 0x20);
    fn_1_256CC0(arg1, temp_r28);
    fn_1_256A7C(arg1, 0);
    s32 var_r26 = 0;
    s32 var_r29 = 0;
    while (var_r26 < temp_r28) {
        char* vertBase = *(char**)(*(char**)(arg0 + 0xF4) + 0x18);
        char* vert = vertBase + var_r29;
        f32 vec[4];
        vec[0] = *(f32*)(vert + 0);
        vec[1] = *(f32*)(vert + 4);
        vec[2] = *(f32*)(vert + 8);
        vec[3] = *(f32*)(vert + 0xC);
        fn_1_256920(arg1, vec, vert);
        fn_1_256A7C(arg1, 0);
        var_r26 += 1;
        var_r29 += 0x10;
    }
    fn_1_256CC0(arg1, temp_r27);
    fn_1_256A7C(arg1, 0);
    s32 var_r26_2 = 0;
    s32 var_r29_2 = 0;
    while (var_r26_2 < temp_r27) {
        s32 var_r25 = 0;
        char* idxBase = *(char**)(*(char**)(arg0 + 0xF4) + 0x24) + var_r29_2;
        do {
            fn_1_256970(arg1, *(u16*)(idxBase + ((var_r25 * 2) & 0x1FE)));
            var_r25 += 1;
        } while (var_r25 < 3);
        fn_1_256A7C(arg1, 0);
        var_r26_2 += 1;
        var_r29_2 += 6;
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_189A0, 1);
    fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_2491D4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    s32 sp14;
    fn_1_255F44(arg1, &sp14);
    void* alloc1 = fn_1_236CD0(sp14 * 0x10 + 0x10, 0xF);
    void* temp_r3 = fn_800071D4(alloc1, (void*)fn_1_2493F0, 0, 0x10, sp14);
    s32 var_r27 = 0;
    void* var_r28 = temp_r3;
    while (var_r27 < sp14) {
        fn_1_255C2C(arg1, var_r28);
        var_r28 = (char*)var_r28 + 0x10;
        var_r27 += 1;
    }
    s32 sp10;
    fn_1_255F44(arg1, &sp10);
    char* made = (char*)fn_1_236D64(0x2C, 0x12);
    *(s32*)(made + 4) = 0x2C;
    void* res = made;
    if (made != 0) {
        res = fn_1_2EDBD8(made);
    }
    *(void**)(arg0 + 0xF4) = res;
    fn_1_2ED7D4(*(void**)(arg0 + 0xF4), temp_r3, sp14);
    void* alloc2 = fn_1_236CD0(sp10 * 6 + 0x10, 0x12);
    void* temp_r3_3 =
        fn_800071D4(alloc2, (void*)fn_1_2493EC, (void*)fn_1_231E0C, 6, sp10);
    s32 var_r26 = 0;
    void* var_r27_2 = temp_r3_3;
    while (var_r26 < sp10) {
        u16 spC;
        u16 spA;
        u16 sp8v;
        fn_1_255C78(arg1, &spC);
        fn_1_255C78(arg1, &spA);
        fn_1_255C78(arg1, &sp8v);
        var_r26 += 1;
        *(u16*)((char*)var_r27_2 + 0) = sp8v;
        *(u16*)((char*)var_r27_2 + 2) = spA;
        *(u16*)((char*)var_r27_2 + 4) = spC;
        var_r27_2 = (char*)var_r27_2 + 6;
    }
    fn_1_2ED510(*(void**)(arg0 + 0xF4), temp_r3_3, sp10);
    fn_80006EF0(temp_r3_3, (void*)fn_1_231E0C, (void*)fn_1_2493CC, 0);
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    if (temp_r3 != 0) {
        fn_1_236D24((char*)temp_r3 - 0x10);
    }
    u32 buf18[3];
    fn_1_252930(buf18, lbl_1_rodata_189A0, 0);
    fn_1_25585C(arg1, buf18);
    fn_1_2528AC(buf18, -1);
}
