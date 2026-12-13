// REL unit .text 0x236568..0x236D64: fn_1_236568 duplicate-name
// assert with the lazy singleton at lbl_1_bss_60EF0 inlined at
// four sites (allocating 0x14 through fn_1_236D64),
// fn_1_23693C the same assert tail, fn_1_2369CC a teardown
// chain, fn_1_236A84 the list grow, fn_1_236B04 the pool
// initialiser, fn_1_236C2C the chunk free loop and fn_1_236CD0
// the header-stamping allocator wrapper.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;

extern void* lbl_1_bss_60EF0;
extern u8 lbl_1_bss_60EF4;
extern char lbl_1_bss_60EF8[];
extern char lbl_1_data_34068[];
extern char lbl_1_data_34078[];
extern char lbl_1_data_34094[];
extern char lbl_1_data_340A0[];
extern char lbl_1_data_3CF0[];

extern "C" {
void fn_1_236568(void* arg0, void* arg1, char* path, s32 arg3);
void fn_1_23693C(void* arg0, void* arg1, char* path, s32 arg3);
void* fn_1_2369CC(void* arg0, s16 arg1);
void fn_1_236A84(void* arg0, s32 n, s32 elem);
s32 fn_1_236B04();
s32 fn_1_236C2C();
void* fn_1_236CD0(s32 size, s32 align);
void* fn_1_236D64(int size, int align);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_2372CC(void* obj);
void* fn_1_23624C();
void* fn_1_237F48(void* ctx, void* str);
void* fn_1_237F08(void* ctx, int ch);
void* fn_1_238008(void* ctx, s32 val);
void fn_1_2381E8(void* ctx);
void* fn_1_2395EC(char* str, int ch);
s32 fn_1_239468(char* a, char* b);
void fn_1_2396A0(void* dst, void* src, s32 size);
}

#define LAZY_SINGLETON()                                                        \
    do {                                                                        \
        if (lbl_1_bss_60EF4 == 0) {                                             \
            lbl_1_bss_60EF4 = 1;                                                \
            lbl_1_bss_60EF0 = 0;                                                \
        }                                                                       \
        if (lbl_1_bss_60EF0 == 0) {                                             \
            char* created = (char*)fn_1_236D64(0x14, 0xB);                      \
            *(s32*)(created + 4) = 0x14;                                        \
            if (created != 0) {                                                 \
                *(void**)(created + 0) = lbl_1_data_3CF0;                      \
                *(void**)(created + 0) = lbl_1_data_34068;                     \
                *(void**)(created + 0) = lbl_1_data_340A0;                     \
                *(void**)(created + 0) = lbl_1_data_34094;                     \
                *(void**)(created + 8) = 0;                                     \
                *(s32*)(created + 0xC) = 0;                                     \
                *(u32*)(created + 0x10) = 0x80000000;                           \
            }                                                                   \
            lbl_1_bss_60EF0 = created;                                          \
            fn_1_2372CC(created);                                               \
        }                                                                       \
    } while (0)

static inline void assertTail(void* logger, char* path, s32 arg3, void* arg0,
                              void* arg1) {
    void* ctx = fn_1_237F48(logger, path);
    ctx = fn_1_237F08(ctx, 0x3A);
    ctx = fn_1_238008(ctx, arg3);
    ctx = fn_1_237F48(ctx, lbl_1_data_34078);
    ctx = fn_1_237F48(ctx, arg0);
    ctx = fn_1_237F48(ctx, lbl_1_data_34078 + 4);
    ctx = fn_1_237F48(ctx, arg1);
    ctx = fn_1_237F48(ctx, lbl_1_data_34078 + 0xC);
    fn_1_2381E8(ctx);
}

extern "C" void fn_1_236568(void* arg0, void* arg1, char* path, s32 arg3) {
    LAZY_SINGLETON();
    if (*(s32*)((char*)lbl_1_bss_60EF0 + 0xC) != 0) {
        char* name = path;
        void* found = fn_1_2395EC(name, 0x5C);
        if (found != 0) {
            name = (char*)found + 1;
        }
        void* found2 = fn_1_2395EC(name, 0x2F);
        if (found2 != 0) {
            name = (char*)found2 + 1;
        }
        s32 i = 0;
        s32 off = 0;
        for (;;) {
            LAZY_SINGLETON();
            if (i >= *(s32*)((char*)lbl_1_bss_60EF0 + 0xC)) {
                break;
            }
            LAZY_SINGLETON();
            char* singleton = (char*)lbl_1_bss_60EF0;
            char* entryName = *(char**)(*(char**)(singleton + 8) + off);
            if (fn_1_239468(name, entryName) == 0) {
                LAZY_SINGLETON();
                singleton = (char*)lbl_1_bss_60EF0;
                if (arg3 == *(s32*)(*(char**)(singleton + 8) + off + 4)) {
                    void* logger = (char*)fn_1_23624C() + 0x18;
                    assertTail(logger, path, arg3, arg0, arg1);
                    *(s32*)0 = 0;
                    return;
                }
            }
            i++;
            off += 8;
        }
    }
    void* logger = (char*)fn_1_23624C() + 0x18;
    assertTail(logger, path, arg3, arg0, arg1);
    *(s32*)0 = 0;
}

extern "C" void fn_1_23693C(void* arg0, void* arg1, char* path, s32 arg3) {
    void* logger = (char*)fn_1_23624C() + 0x18;
    assertTail(logger, path, arg3, arg0, arg1);
}

extern "C" void* fn_1_2369CC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34094;
        if (arg0 + 8 != 0) {
            u32 cap = *(u32*)(arg0 + 0x10);
            if ((cap & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(arg0 + 8), cap * 8, 4);
            }
        }
        *(void**)(arg0 + 0) = lbl_1_data_340A0;
        *(void**)(arg0 + 0) = lbl_1_data_34068;
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0xB);
        }
    }
    return arg0_;
}

extern "C" void fn_1_236A84(void* arg0_, s32 n, s32 elem) {
    char* arg0 = (char*)arg0_;
    void* newBuf = fn_1_236D64(n * elem, 4);
    fn_1_2396A0(newBuf, *(void**)(arg0 + 0), *(s32*)(arg0 + 4) * elem);
    u32 capWord = *(u32*)(arg0 + 8);
    if ((capWord & 0x80000000) == 0) {
        fn_1_236F64(*(void**)(arg0 + 0), (capWord & 0x7FFFFFFF) * elem, 4);
    }
    *(void**)(arg0 + 0) = newBuf;
    *(s32*)(arg0 + 8) = n;
}

extern "C" s32 fn_1_236B04() {
    char* pool = lbl_1_bss_60EF8;
    *(s32*)(pool + 0xC) = 0;
    *(s32*)(pool + 0x10) = 0;
    *(s32*)(pool + 0x14) = 0;
    *(s32*)(pool + 8) = 0;
    s32 off = 0x2C;
    s32 ctr = 0xC;
    do {
        *(s32*)(pool + 0x18 + off) = 0;
        off -= 4;
        ctr--;
    } while (ctr != 0);
    signed char* clsByte = (signed char*)(pool + 0x78);
    s32 size = 0;
    s32 ctr2 = 0x201;
    do {
        s32 cls;
        if (size <= 8) {
            cls = 1;
        } else if (size <= 0x10) {
            cls = 2;
        } else if (size <= 0x20) {
            cls = 3;
        } else if (size <= 0x30) {
            cls = 4;
        } else if (size <= 0x40) {
            cls = 5;
        } else if (size <= 0x60) {
            cls = 6;
        } else if (size <= 0x80) {
            cls = 7;
        } else if (size <= 0xA0) {
            cls = 8;
        } else if (size <= 0xC0) {
            cls = 9;
        } else if (size <= 0x100) {
            cls = 0xA;
        } else if (size <= 0x200) {
            cls = 0xB;
        } else {
            cls = -1;
            *(s32*)0 = 0;
        }
        *clsByte = (signed char)cls;
        clsByte++;
        *(s32*)(pool + 0x48 + cls * 4) = size;
        size++;
        ctr2--;
    } while (ctr2 != 0);
    return 0;
}

extern "C" s32 fn_1_236C2C() {
    char* pool = lbl_1_bss_60EF8;
    for (;;) {
        char* chunk = *(char**)(pool + 8);
        if (chunk == 0) {
            break;
        }
        *(void**)(pool + 8) = *(void**)chunk;
        void* pool0 = *(void**)(pool + 0);
        u32 r = ((u32 (**)(void*, void*))*(void**)pool0)[0x10 / 4](pool0, chunk);
        if ((r & 0xFF) != 0) {
            ((void (**)(void*, void*))*(void**)pool0)[0xC / 4](pool0, chunk);
        } else {
            void* pool4 = *(void**)(pool + 4);
            ((void (**)(void*, void*))*(void**)pool4)[0xC / 4](pool4, chunk);
        }
    }
    return 0;
}

extern "C" void* fn_1_236CD0(s32 size, s32 align) {
    char* buf = (char*)fn_1_236D64(size + 0x10, align);
    *(u32*)(buf + 0) = 0x02345656;
    *(s32*)(buf + 4) = size;
    *(s32*)(buf + 8) = align;
    return buf + 0x10;
}
