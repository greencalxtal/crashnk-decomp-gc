// Cut from the unit at 0x2667C0: only .text 0x266C00..0x266C80; the rest of that
// range is owned by other units.
// REL unit .text 0x2667C0..0x266C80: fn_1_2667C0
// lower_bound over the +4 tree by lexicographic key
// (node (+0x10,+0x14,+0xC) vs arg2 (+4,+8,+0)) with
// the MWCC cntlzw unsigned-compare idiom, candidate
// = last left turn (sentinel arg1+4); fn_1_2668D4
// vector<u16> insert of arg2 copies of *arg3 with
// length_error throw (fn_1_258AA8 buffer, fn_800081C4
// with fn_1_2588C4), fast-path memmove or grow via
// fn_1_236CD0 + two memcpys; fn_1_266C00 resize via
// fn_1_2673D8 grow / fn_1_2672D8 shrink (12-byte items).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1A808[];
extern char lbl_1_rodata_1A824[];

extern "C" {
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void* memcpy(void* dst, const void* src, u32 n);
void* memmove(void* dst, const void* src, u32 n);
void fn_1_2667C0(void** out, void* arg1_, void* arg2_);
void fn_1_2668D4(void* arg0_, u16* arg1, u32 arg2, u16* arg3);
void fn_1_266C00(void* arg0, u32 arg1);
void* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* ptr);
void fn_1_258AA8(void** out, void* buf);
void* fn_80006D70(u32 size);
void fn_800081C4(const char* str, void** exc, void* fn);
void fn_1_2672D8(void* arg0, void* begin, void* end);
void fn_1_2673D8(void* arg0, void* endPtr, u32 diff, void* list, int zero);
void fn_1_2588C4(void);
}

extern "C" void fn_1_2667C0(void** out, void* arg1_, void* arg2_);

extern "C" void fn_1_2668D4(void* arg0_, u16* pos, u32 count, u16* src);

extern "C" void fn_1_266C00(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        struct List {
            s32 f0;
            s32 count2;
            u32 data;
        };
        struct List list;
        list.f0 = 0;
        list.count2 = 0;
        list.data = 0;
        fn_1_2673D8(arg0_, *(char**)(arg0 + 8) + count * 12, arg1 - count,
                    &list, 0);
        if (list.data != 0) {
            fn_1_236D24((void*)list.data);
        }
    } else if (arg1 < count) {
        fn_1_2672D8(arg0_, *(char**)(arg0 + 8) + arg1 * 12,
                    *(char**)(arg0 + 8) + count * 12);
    }
}
