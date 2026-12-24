// REL unit .text 0xA23F8-0xA2590: fn_1_A23F8 (reset the entries, then apply
// the one named lbl_1_data_10168), fn_1_A24D0 (forward an argument to every
// entry), fn_1_A2534 (release every entry).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))

struct A3778Arg {
    u8 flag;
    u32 w4;
    u32 w8;
};

extern "C" {
extern char lbl_1_data_10168[];

void fn_1_A3644(void* ent);
void fn_1_A3778(void* group, A3778Arg* arg, u8 force);
void fn_1_A36FC(void* ent, void* arg);
void fn_1_A39D8(void* ent);
int strcmp(const char* a, const char* b);
}

extern "C" void fn_1_A23F8(void* self) {
    u32 n = FIELD(u32, self, 4);
    u32 off = 0;
    for (u32 i = 0; i < n; i++, off += 0x58) {
        fn_1_A3644((u8*)FIELD(void*, self, 8) + off);
    }
    void* found = 0;
    off = 0;
    for (u32 i = 0; i < n; i++, off += 0x58) {
        if (strcmp((char*)FIELD(void*, self, 8) + off + 0x14, lbl_1_data_10168) == 0) {
            found = (u8*)FIELD(void*, self, 8) + off;
            break;
        }
    }
    if (found != 0) {
        A3778Arg a;
        a.flag = 1;
        a.w4 = 0;
        a.w8 = 0;
        fn_1_A3778(found, &a, 1);
    }
}

extern "C" void fn_1_A24D0(void* self, void* arg) {
    u32 off = 0;
    for (u32 i = 0; i < FIELD(u32, self, 4); i++, off += 0x58) {
        fn_1_A36FC((u8*)FIELD(void*, self, 8) + off, arg);
    }
}

extern "C" void fn_1_A2534(void* self) {
    u32 off = 0;
    for (u32 i = 0; i < FIELD(u32, self, 4); i++, off += 0x58) {
        fn_1_A39D8((u8*)FIELD(void*, self, 8) + off);
    }
}
