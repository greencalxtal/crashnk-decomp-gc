// REL unit .text 0x278398..0x2787CC region: heap
// helpers over the s32 vector at vec+8 (count at
// +4, flag byte at +0xC): fn_1_278398 pop-min style
// removal, fn_1_2783EC push, fn_1_278450 build from
// fn_1_278570, fn_1_2784B8/fn_1_278514 last-element
// accessors after fn_1_278C98/fn_1_2787CC, and the
// sift helpers fn_1_2785CC (sift-up), fn_1_278654
// (pop adjust via fn_1_27A6BC), fn_1_2786C8 (heapify
// via fn_1_27A6BC). fn_1_27A6BC is declared with the
// extra registers retail leaves set at its call sites
// (flag pointer in r7, spare value in r8); the callee
// reads only its first four arguments.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void fn_1_278398(void* vec);
void fn_1_2783EC(void* vec, s32* value);
void* fn_1_278450(void* vec, u8* flag, void* src);
void* fn_1_2784B8(void* vec);
void* fn_1_278514(void* vec);
void* fn_1_278570(void* vec, void* src);
void fn_1_2785CC(s32* begin, s32* end, u8* flag);
void fn_1_278654(s32* begin, s32* end, u8* flag);
void fn_1_2786C8(s32* begin, s32* end, u8* flag);

void fn_1_23A1C8(void* vec, void* pos, u32 n, s32* value);
void fn_1_2787CC(void* begin, void* end, u8* flag);
void fn_1_278C98(void* begin, void* end, u8* flag);
void fn_1_279164(void* vec, void* begin, void* end,
                 u8* flag, u8 flagVal);
void fn_1_27A6BC(s32* base, s32 count, s32 idx, s32* value,
                 u8* flag, s32 spare);
}

extern "C" void fn_1_278398(void* vec_) {
    char* vec = (char*)vec_;
    u8 flag = *(u8*)(vec + 0xC);
    s32* data = *(s32**)(vec + 8);
    fn_1_278654(data, data + *(s32*)(vec + 4), &flag);
    *(s32*)(vec + 4) = *(s32*)(vec + 4) - 1;
}

extern "C" void fn_1_2783EC(void* vec_, s32* value) {
    char* vec = (char*)vec_;
    u8 flag;
    s32* data;
    fn_1_23A1C8(vec_, *(char**)(vec + 8) +
                         *(s32*)(vec + 4) * 4,
                1, value);
    flag = *(u8*)(vec + 0xC);
    data = *(s32**)(vec + 8);
    fn_1_2785CC(data, data + *(s32*)(vec + 4), &flag);
}

extern "C" void* fn_1_278450(void* vec_, u8* flagSrc, void* src) {
    char* vec = (char*)vec_;
    u8 flag;
    s32* data;
    fn_1_278570(vec_, src);
    *(u8*)(vec + 0xC) = *flagSrc;
    flag = *(u8*)(vec + 0xC);
    data = *(s32**)(vec + 8);
    fn_1_2786C8(data, data + *(s32*)(vec + 4), &flag);
    return vec_;
}

extern "C" void* fn_1_2784B8(void* vec_) {
    char* vec = (char*)vec_;
    u8 flag;
    u8 flagCopy;
    s32* data;
    flag = flagCopy;
    flagCopy = flag;
    data = *(s32**)(vec + 8);
    fn_1_278C98(data, (char*)data + *(s32*)(vec + 4) * 0x18,
                &flagCopy);
    return (char*)data + *(s32*)(vec + 4) * 0x18 - 0x18;
}

extern "C" void* fn_1_278514(void* vec_) {
    char* vec = (char*)vec_;
    u8 flag;
    u8 flagCopy;
    s32* data;
    flag = flagCopy;
    flagCopy = flag;
    data = *(s32**)(vec + 8);
    fn_1_2787CC(data, (char*)data + *(s32*)(vec + 4) * 0x18,
                &flagCopy);
    return (char*)data + *(s32*)(vec + 4) * 0x18 - 0x18;
}

extern "C" void* fn_1_278570(void* vec_, void* src_) {
    char* vec = (char*)vec_;
    char* src = (char*)src_;
    u8 flag;
    u8 flagCopy;
    s32* data;
    *(void**)vec = 0;
    *(void**)(vec + 4) = 0;
    *(void**)(vec + 8) = 0;
    flagCopy = flag;
    data = *(s32**)(src + 8);
    fn_1_279164(vec_, data, data + *(s32*)(src + 4),
                &flagCopy, flag);
    return vec_;
}

extern "C" void fn_1_2785CC(s32* begin, s32* end, u8* flag) {
    s32 n;
    s32* hole;
    s32 val;
    s32 parentIdx;
    s32* parent;
    (void)flag;
    n = (s32)(end - begin);
    if (n < 2) {
        return;
    }
    hole = &begin[n - 1];
    val = *hole;
    parentIdx = (n - 2) / 2;
    parent = &begin[parentIdx];
    if (!(val < *parent)) {
        return;
    }
    while (1) {
        *hole = *parent;
        hole = parent;
        if (parent == begin) {
            break;
        }
        parentIdx = (parentIdx - 1) / 2;
        parent = &begin[parentIdx];
        if (!(val < *parent)) {
            break;
        }
    }
    *hole = val;
}

extern "C" void fn_1_278654(s32* begin, s32* end, u8* flagPtr) {
    s32 n = (s32)(end - begin);
    s32 first;
    s32 last;
    u8 flag;
    if (n < 2) {
        return;
    }
    if (n == 2) {
        s32 tmp = begin[0];
        begin[0] = begin[1];
        begin[1] = tmp;
        return;
    }
    last = begin[n - 1];
    flag = *flagPtr;
    first = begin[0];
    begin[n - 1] = first;
    fn_1_27A6BC(begin, n - 1, 0, &last, &flag, first);
}

extern "C" void fn_1_2786C8(s32* begin, s32* end, u8* flagPtr) {
    s32 n = (s32)(end - begin);
    s32 i;
    if (n < 2) {
        return;
    }
    i = (n - 2) / 2;
    while (1) {
        s32 childIdx = (i + 1) * 2;
        s32* child;
        if (childIdx == n || begin[childIdx - 1] < begin[childIdx]) {
            childIdx -= 1;
        }
        child = &begin[childIdx];
        if (*child < begin[i]) {
            s32 val = begin[i];
            s32 childVal = *child;
            u8 flag = *flagPtr;
            begin[i] = childVal;
            fn_1_27A6BC(begin, n, childIdx, &val, &flag,
                        childVal);
        }
        if (i == 0) {
            break;
        }
        i -= 1;
    }
}
