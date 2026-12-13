// REL unit .text 0x215128..0x2152B0: while the shutdown byte at
// lbl_1_bss_5D568 is clear, refresh every entry of the container at
// *(ctx+0x38) via fn_1_215FF8, then poll the ring at ctx+0x3C
// (fn_1_216D08) dispatching command types 0-4, then fetch the
// playback object via slot +0x50 and slot +0x58. On shutdown, call
// slot +0x5C(0) and return 0.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern void* lbl_1_bss_5D550;
extern u8 lbl_1_bss_5D568;
extern void* lbl_80233C80;

extern "C" {
void fn_1_215FF8(void* item, void* ctx2);
u8 fn_1_216D08(void* queue, void* cmd);
void fn_1_2161DC(void* item, void* data, void* word2, void* ctx2);
void fn_1_216860();
void fn_1_21690C(void* item, void* arg);
void fn_1_2169C4();
void fn_1_216AE8(void* item, void* arg);
}

struct Cmd {
    s32 type;       // +0x00
    s32 arg;        // +0x04
    void* word2;    // +0x08
    char rest[0x400];
};

extern "C" s32 fn_1_215128() {
    char* ctx = (char*)lbl_1_bss_5D550;
    char* sub = *(char**)(ctx + 0x38);
    while (lbl_1_bss_5D568 == 0) {
        s32 count = *(s32*)(sub + 8);
        for (s32 i = 0; i < count; i++) {
            fn_1_215FF8(*(char**)(sub + 0x10) + i * 0x17C, ctx + 0x2C);
        }
        Cmd cmd;
        while (fn_1_216D08(ctx + 0x3C, &cmd) != 0) {
            void* item = *(char**)(sub + 0x10) + cmd.arg * 0x17C;
            switch (cmd.type) {
            case 0:
                fn_1_2161DC(item, cmd.rest, cmd.word2, ctx + 0x2C);
                break;
            case 1:
                fn_1_216860();
                break;
            case 2:
                fn_1_21690C(item, cmd.word2);
                break;
            case 3:
                fn_1_2169C4();
                break;
            case 4:
                fn_1_216AE8(item, cmd.word2);
                break;
            }
        }
        void* obj = lbl_80233C80;
        void** vt1 = *(void***)obj;
        void* obj2 = ((void* (*)(void*))vt1[0x50 / 4])(obj);
        char local[8];
        void** vt2 = *(void***)obj2;
        ((void (*)(void*, void*, int, int))vt2[0x58 / 4])(local, obj2, 0, 100000000);
    }
    void* obj = lbl_80233C80;
    void** vt1 = *(void***)obj;
    void* obj2 = ((void* (*)(void*))vt1[0x50 / 4])(obj);
    void** vt2 = *(void***)obj2;
    ((void (*)(void*, int))vt2[0x5C / 4])(obj2, 0);
    return 0;
}
