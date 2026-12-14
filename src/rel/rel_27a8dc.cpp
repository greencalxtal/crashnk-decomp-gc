// REL unit .text 0x27A8DC..0x27AF10 region:
// fn_1_27A8DC(vec,begin,end): n=(end-begin)/0x60;
// length_error guard when the vec size at +4
// exceeds 0x02AAAAAA (message lbl_1_rodata_1AA8C);
// when n!=0 allocate n*0x60 via fn_1_236CD0(_,0xE),
// store at +8/+0 capacity, and copy each 0x60
// element (16 floats, byte at +0x40, 5 floats,
// 2 words), incrementing the size at +4 per
// element (skipping the copy when the destination
// pointer is null).
// fn_1_27AAC8 is the vector assign: when n fits
// the capacity, copy min(size,n) elements, then
// shrink (size=n) or append the rest; otherwise
// clear via fn_1_27329C, free the buffer, grow,
// and copy.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1AA38[];
extern char lbl_1_rodata_1AA8C[];
extern char lbl_1_rodata_1AA1C[];

struct Guard {
    void* vt;
    char* str;
};

static inline void copyElem60(char* dst, char* src) {
    s32 i;
    for (i = 0; i < 16; i++) {
        *(f32*)(dst + i * 4) = *(f32*)(src + i * 4);
    }
    *(u8*)(dst + 0x40) = *(u8*)(src + 0x40);
    for (i = 0; i < 5; i++) {
        *(f32*)(dst + 0x44 + i * 4) = *(f32*)(src + 0x44 + i * 4);
    }
    *(s32*)(dst + 0x58) = *(s32*)(src + 0x58);
    *(s32*)(dst + 0x5C) = *(s32*)(src + 0x5C);
}

extern "C" {
void fn_1_27A8DC(void* vec, void* begin, void* end);
void fn_1_27AAC8(void* vec, void* begin, void* end);
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* ptr);
void fn_1_27329C(void* vec);
void* fn_80006D70(u32 size);
void fn_1_258AA8(char** str, void* buf);
void fn_800081C4(char* msg, Guard* g, void* dtor);
extern void fn_1_2588C4(void*);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
}

extern "C" void fn_1_27A8DC(void* vec_, void* begin_, void* end) {
    char* vec = (char*)vec_;
    char* src = (char*)begin_;
    u32 n = (u32)((char*)end - src) / 0x60;
    if (*(u32*)(vec + 4) > 0x02AAAAAAu) {
        Guard g;
        char* buf;
        g.vt = lbl_1_data_35578;
        g.vt = lbl_1_data_35568;
        buf = (char*)fn_80006D70(
            (u32)strlen(lbl_1_rodata_1AA8C) + 1);
        fn_1_258AA8(&g.str, buf);
        strcpy(g.str, lbl_1_rodata_1AA8C);
        g.vt = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1AA38, &g,
                    (void*)fn_1_2588C4);
    }
    if (n != 0) {
        char* dst;
        *(void**)(vec + 8) = fn_1_236CD0(n * 0x60, 0xE);
        *(u32*)vec = n;
        dst = *(char**)(vec + 8);
        while (src != (char*)end) {
            if (dst != 0) {
                copyElem60(dst, src);
            }
            dst += 0x60;
            src += 0x60;
            *(u32*)(vec + 4) = *(u32*)(vec + 4) + 1;
        }
    }
}

extern "C" void fn_1_27AAC8(void* vec_, void* begin_, void* end) {
    char* vec = (char*)vec_;
    char* src = (char*)begin_;
    u32 n = (u32)((char*)end - src) / 0x60;
    if (n <= *(u32*)vec) {
        u32 size = *(u32*)(vec + 4);
        u32 copyCount = size < n ? size : n;
        char* dst = *(char**)(vec + 8);
        u32 i;
        for (i = 0; i < copyCount; i++) {
            copyElem60(dst, src);
            dst += 0x60;
            src += 0x60;
        }
        if (n < size) {
            *(u32*)(vec + 4) = n;
            return;
        }
        while (src != (char*)end) {
            if (dst != 0) {
                copyElem60(dst, src);
            }
            dst += 0x60;
            src += 0x60;
            *(u32*)(vec + 4) = *(u32*)(vec + 4) + 1;
        }
        return;
    }
    if (n > 0x02AAAAAAu) {
        Guard g;
        char* buf;
        g.vt = lbl_1_data_35578;
        g.vt = lbl_1_data_35568;
        buf = (char*)fn_80006D70(
            (u32)strlen(lbl_1_rodata_1AA1C) + 1);
        fn_1_258AA8(&g.str, buf);
        strcpy(g.str, lbl_1_rodata_1AA1C);
        g.vt = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1AA38, &g,
                    (void*)fn_1_2588C4);
    }
    fn_1_27329C(vec_);
    if (*(void**)(vec + 8) != 0) {
        fn_1_236D24(*(void**)(vec + 8));
        *(void**)(vec + 8) = 0;
        *(u32*)vec = 0;
    }
    *(void**)(vec + 8) = fn_1_236CD0(n * 0x60, 0xE);
    *(u32*)vec = n;
    {
        char* dst = *(char**)(vec + 8);
        while (src != (char*)end) {
            if (dst != 0) {
                copyElem60(dst, src);
            }
            dst += 0x60;
            src += 0x60;
            *(u32*)(vec + 4) = *(u32*)(vec + 4) + 1;
        }
    }
}
