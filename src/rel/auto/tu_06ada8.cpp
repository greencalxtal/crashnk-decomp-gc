// REL unit .text 0x6ADA8..0x6B3CC: queue the race resources on the loader
// (fn_1_68BBC: name, key, kind 2, bias), and add the racers of a team by name.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef int s32;
typedef unsigned char u8;

extern "C" {
extern char lbl_1_data_D130[];
extern char lbl_1_data_DAF8[];
extern char lbl_1_data_DB04[];
extern char* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_B834;
s32 fn_1_68BBC(void* self, const char* name, const char* key, s32 a, s32 b, s32 c, s32 d, void* cb, s32 e);
void* fn_1_39360(void* a, s32 i);
u8 fn_1_59B60(void* a);
void* fn_1_831A8(void* obj);
s32 fn_8003D81C(const void* a, const void* b);
void fn_1_6B550(void* self, void* arg);
}

#define ADD(name, key, bias) fn_1_68BBC(self, name, data + key, 2, bias, 0, 0, 0, 0)

extern "C" void fn_1_6ADA8(void* self) {
    char* data = lbl_1_data_D130;
    char* track = *(char**)(lbl_1_bss_1ED2C + 0x34);
    s32 n = *(s32*)(track + 0x14);
    for (s32 i = 0; i < n; i++) {
        ADD(*(const char**)(*(char**)(track + 0x10) + i * 8 + 4), 0x20C, 0);
    }
    if (fn_1_59B60(*(void**)fn_1_39360(lbl_1_bss_B834, 0))) {
        ADD(data + 0x80C, 0x818, 0);
    } else {
        ADD(data + 0x824, 0x818, 0);
    }
    ADD(data + 0x830, 0x264, 0);
    ADD(data + 0x83c, 0x848, 0);
    ADD(data + 0x850, 0x20c, -32);
    ADD(data + 0x864, 0x848, 0);
    ADD(data + 0x878, 0x848, 0);
    ADD(data + 0x890, 0x848, 0);
    ADD(data + 0x8ac, 0x848, 0);
    ADD(data + 0x8bc, 0x848, 0);
    ADD(data + 0x8d0, 0x848, -32);
    ADD(data + 0x8e0, 0x20c, 0);
    ADD(data + 0x8f4, 0x20c, 0);
    ADD(data + 0x900, 0x20c, 0);
    ADD(data + 0x90c, 0x20c, 0);
    ADD(data + 0x918, 0x20c, 0);
    ADD(data + 0x924, 0x20c, 0);
    ADD(data + 0x930, 0x20c, 0);
    ADD(data + 0x93c, 0x20c, 0);
    ADD(data + 0x948, 0x20c, 0);
    ADD(data + 0x954, 0x20c, 0);
    ADD(data + 0x960, 0x20c, 0);
    ADD(data + 0x96c, 0x20c, 0);
    ADD(data + 0x978, 0x20c, 0);
    ADD(data + 0x98c, 0x20c, 0);
    ADD(data + 0x9a0, 0x20c, 0);
    ADD(data + 0x9b4, 0x20c, 0);
}

extern "C" void fn_1_6B310(void* self) {
    void* name = fn_1_831A8(lbl_1_bss_1ED2C);
    if (fn_8003D81C(name, lbl_1_data_DAF8) == 0) {
        fn_1_6B550(self, (void*)1);
        fn_1_6B550(self, (void*)2);
        fn_1_6B550(self, (void*)3);
    } else if (fn_8003D81C(name, lbl_1_data_DB04) == 0) {
        fn_1_6B550(self, (void*)4);
        fn_1_6B550(self, (void*)5);
        fn_1_6B550(self, (void*)6);
    }
}
