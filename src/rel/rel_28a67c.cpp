// REL unit .text 0x28A67C..0x28A86C region:
// fn_1_28A67C assigns src vector arg1 into dest
// arg0 when they differ, through fn_1_28A6D0(dest,
// srcBegin, srcEnd, &garbageFlagByte).
// fn_1_28A6D0 is the vector assign: grow the dest
// buffer (capacity at +0, size at +4, data at +8)
// when the source count exceeds it (length_error
// guard with lbl_1_rodata_1AE18), copy elements,
// and set the size.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1ADE0[];
extern char lbl_1_rodata_1AE18[];

struct Guard {
    void* vt;
    char* str;
};

extern "C" {
void* fn_1_28A67C(void* dest, void* src);
void fn_1_28A6D0(void* dest, s32* begin, s32* end, u8* flag);
void fn_1_236D24(void* ptr);
void* fn_1_236CD0(u32 size, int align);
void* fn_80006D70(u32 size);
void fn_1_258AA8(char** str, void* buf);
void fn_800081C4(char* msg, Guard* g, void* dtor);
extern void fn_1_2588C4(void*);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
}

extern "C" void* fn_1_28A67C(void* dest, void* src_) {
    char* src = (char*)src_;
    if (dest != src_) {
        u8 flag;
        u8 flagCopy;
        s32* data;
        flagCopy = flag;
        data = *(s32**)(src + 8);
        fn_1_28A6D0(dest, data,
                    data + *(s32*)(src + 4), &flagCopy);
    }
    return dest;
}

extern "C" void fn_1_28A6D0(void* dest_, s32* begin, s32* end,
                            u8* flag) {
    char* dest = (char*)dest_;
    s32 n = (s32)(end - begin);
    s32 i;
    s32* dst;
    (void)flag;
    if ((u32)n > *(u32*)dest) {
        if ((u32)n > 0x3FFFFFFFu) {
            Guard g;
            char* buf;
            g.vt = lbl_1_data_35578;
            g.vt = lbl_1_data_35568;
            buf = (char*)fn_80006D70(
                (u32)strlen(lbl_1_rodata_1AE18) + 1);
            fn_1_258AA8(&g.str, buf);
            strcpy(g.str, lbl_1_rodata_1AE18);
            g.vt = lbl_1_data_35558;
            fn_800081C4(lbl_1_rodata_1ADE0, &g,
                        (void*)fn_1_2588C4);
        }
        *(s32*)(dest + 4) = 0;
        if (*(void**)(dest + 8) != 0) {
            fn_1_236D24(*(void**)(dest + 8));
            *(void**)(dest + 8) = 0;
            *(u32*)dest = 0;
        }
        *(void**)(dest + 8) = fn_1_236CD0(n * 4, 0xE);
        *(u32*)dest = (u32)n;
    }
    dst = *(s32**)(dest + 8);
    for (i = 0; i < n; i++) {
        dst[i] = begin[i];
    }
    *(s32*)(dest + 4) = n;
}
