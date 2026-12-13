// REL unit .text 0x23D764..0x23E048: video frame pump over
// the lbl_1_bss_65944 singleton. fn_1_23D764/fn_1_23D7B4 call
// fn_1_13B7E8/fn_1_13B864 on lbl_1_bss_48BE0 and vtable slot
// 0x28 of **lbl_1_bss_65944; fn_1_23D804 swaps the +0x18B0
// source, derives +0x18AC/+0x18B4 through
// fn_8009768C/fn_80097578 and slot 0x50/0x64; fn_1_23D9AC is
// its teardown half; fn_1_23DA64 converts the current frame
// (mwPlyFxSetOutBufSize/mwPlyFxCnvFrmYUV422 or the manual
// block-copy loop) and releases it; fn_1_23DD50/fn_1_23DD74/
// fn_1_23DEC0 are the base ctor, derived ctor and teardown.
// Call arguments checked against the retail registers (the
// singleton is passed by value, *lbl_1_bss_65944).

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern void* lbl_1_bss_48BE0;
extern void** lbl_1_bss_65944;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_4604;
extern char lbl_1_data_346C8[];
extern char lbl_1_data_3471C[];

struct RefObj {
    void** vt;
    u32 refs;
};

extern "C" {
s32 fn_1_23D764();
s32 fn_1_23D7B4();
s32 fn_1_23D804(void* arg0, void* arg1);
s32 fn_1_23D9AC(void* arg0);
s32 fn_1_23DA64(void* arg0);
void fn_1_23DD50(void* arg0, s32 arg1);
void* fn_1_23DD74(void* arg0, s32 arg1);
void* fn_1_23DEC0(void* arg0, s16 arg1);
void fn_1_13B7E8(void* arg);
void fn_1_13B864(void* arg);
void fn_800590E4(void* p);
void fn_80097578(void* a, void* b, int zero);
void* fn_8009768C(void* a, int zero);
void* fn_800CC6E4(void* arg);
void fn_1_10598(void** out, void* boot);
void fn_801A5CEC();
void fn_801A5CCC();
void fn_801DE9E8(void* arg, s32** out);
void mwPlyFxSetOutBufSize(void* arg, u32 a, s32 b);
void mwPlyFxCnvFrmYUV422(void* arg, s32** frame, void* buf);
void mwPlyRelCurFrm(void* arg);
void* fn_1_136A10(void* pool, int idx);
void fn_1_23E4C0(void* arg0, void* buf, u32 a, u32 b, u32 c);
void fn_800C916C(void* arg, int zero);
void fn_1_23E048(void* arg0, int zero);
void fn_80006E00(void* arg0);
}

static inline void addRef(RefObj* p) {
    if (p != 0) {
        p->refs++;
    }
}
static inline void releaseRef(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}
static inline void slot64(void* obj) {
    ((void (**)(void*))*(void**)obj)[0x64 / 4](obj);
}

extern "C" s32 fn_1_23D764() {
    fn_1_13B7E8(lbl_1_bss_48BE0);
    void* temp = *(void**)*lbl_1_bss_65944;
    ((void (**)(void*, int, void*))*(void**)temp)[0x28 / 4](
        *lbl_1_bss_65944, 0, temp);
    return 1;
}

extern "C" s32 fn_1_23D7B4() {
    void* temp = *(void**)*lbl_1_bss_65944;
    ((void (**)(void*, int, void*))*(void**)temp)[0x28 / 4](
        *lbl_1_bss_65944, 1, temp);
    fn_1_13B864(lbl_1_bss_48BE0);
    return 1;
}

extern "C" s32 fn_1_23D804(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(void**)(arg0 + 0x18AC) != 0) {
        fn_80097578(*(void**)(arg0 + 0x18AC), *(void**)(arg0 + 0x18B4), 0);
        slot64(*(void**)(arg0 + 0x18AC));
        releaseRef((RefObj*)*(void**)(arg0 + 0x18AC));
        *(void**)(arg0 + 0x18AC) = 0;
    }
    addRef((RefObj*)arg1);
    releaseRef((RefObj*)*(void**)(arg0 + 0x18B0));
    *(void**)(arg0 + 0x18B0) = arg1;
    void* temp30 = *(void**)(*(char**)(arg0 + 0x18B0) + 0xC);
    addRef((RefObj*)temp30);
    releaseRef((RefObj*)*(void**)(arg0 + 0x18AC));
    *(void**)(arg0 + 0x18AC) = temp30;
    temp30 = fn_8009768C(*(void**)(arg0 + 0x18AC), 0);
    addRef((RefObj*)temp30);
    releaseRef((RefObj*)*(void**)(arg0 + 0x18B4));
    *(void**)(arg0 + 0x18B4) = temp30;
    ((void (**)(void*, void*, int))*(void**)*(void**)(arg0 + 0x18B8))[0x50 / 4](
        *(void**)(arg0 + 0x18B8), *(void**)(arg0 + 0x18B4), 1);
    fn_80097578(*(void**)(arg0 + 0x18AC), *(void**)(arg0 + 0x18B8), 0);
    slot64(*(void**)(arg0 + 0x18AC));
    return 1;
}

extern "C" s32 fn_1_23D9AC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* temp = *(void**)*lbl_1_bss_65944;
    ((void (**)(void*, int, void*))*(void**)temp)[0x28 / 4](
        *lbl_1_bss_65944, 1, temp);
    fn_1_13B864(lbl_1_bss_48BE0);
    if (*(void**)(arg0 + 0x18AC) != 0) {
        fn_80097578(*(void**)(arg0 + 0x18AC), *(void**)(arg0 + 0x18B4), 0);
        slot64(*(void**)(arg0 + 0x18AC));
        releaseRef((RefObj*)*(void**)(arg0 + 0x18AC));
        *(void**)(arg0 + 0x18AC) = 0;
    }
    return 1;
}

struct FrameInfo {
    s32* buf;
    s32 mode;
};

extern "C" s32 fn_1_23DA64(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(void**)(arg0 + 0x18AC) == 0) {
        return 0;
    }
    RefObj* sp8;
    fn_1_10598((void**)&sp8, lbl_1_bss_4604);
    void* temp31 = ((void* (**)(void*))*(void**)sp8)[0x8C / 4](sp8);
    releaseRef(sp8);
    if (*(void**)(arg0 + 0x18B8) == 0) {
        return 0;
    }
    if (*(u32*)(*(char**)(arg0 + 0x18B8) + 0x34) == 0) {
        return 0;
    }
    fn_801A5CEC();
    fn_801A5CCC();
    FrameInfo frame;
    fn_801DE9E8(*lbl_1_bss_65944, &frame.buf);
    void* singleObj = *(void**)*lbl_1_bss_65944;
    *(s32*)(arg0 + 0xA8) =
        ((s32 (**)(void*, void*))*(void**)singleObj)[0x20 / 4](
            *lbl_1_bss_65944, singleObj);
    if (frame.buf != 0) {
        if (*(s32*)(arg0 + 0xA8) == 2) {
            mwPlyFxSetOutBufSize(*lbl_1_bss_65944,
                                 *(u32*)(*(char**)(arg0 + 0x18B8) + 8),
                                 *(s32*)(*(char**)(arg0 + 0x18B8) + 0xC));
            if (frame.mode != 2) {
                char* objB8 = *(char**)(arg0 + 0x18B8);
                u32 width = *(u32*)(objB8 + 8);
                s32 height = *(s32*)(objB8 + 0xC);
                void* pool = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
                void* res = ((void* (**)(void*, s32))*(void**)pool)[0x1C / 4](
                    pool, height * (s32)(width * 2));
                mwPlyFxCnvFrmYUV422(*lbl_1_bss_65944, &frame.buf, res);
                fn_1_23E4C0(arg0_, res, *(u32*)(objB8 + 0x34), *(u32*)(objB8 + 8),
                            *(u32*)(objB8 + 0xC));
                void* pool2 = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
                ((void (**)(void*, void*))*(void**)pool2)[0x2C / 4](pool2, res);
            } else {
                char* objB8 = *(char**)(arg0 + 0x18B8);
                u32 width = *(u32*)(objB8 + 8);
                s32 total = (s32)width * *(s32*)(objB8 + 0xC);
                char* dst = *(char**)(objB8 + 0x34);
                u32 step = ((u32)total >> 4 & 0x0FFFFFF0u) / width;
                s32 rowLimit = total >> 8;
                s32* src = frame.buf;
                s32 i = 0;
                while (i < rowLimit) {
                    s32 q = i / (s32)step;
                    s32 base = q * 0x10 + (s32)width * ((i - q * (s32)step) * 0x10);
                    s32 j = 0;
                    while (j < 0x10) {
                        s32 rowOff = base + j * (s32)width;
                        s32 k = 0;
                        while (k < 0x10) {
                            *(s32*)(dst + (rowOff + k) * 4) = *src;
                            src++;
                            k++;
                        }
                        j++;
                    }
                    i++;
                }
            }
            fn_800C916C(*(void**)(arg0 + 0x18B8), 0);
            s32 gate = *(s32*)(*(char**)(arg0 + 0x18AC) + 0x24);
            if (gate != -1) {
                ((void (**)(void*, s32, void*))*(void**)temp31)[0x200 / 4](
                    temp31, gate, *(void**)(arg0 + 0x18B8));
            }
        }
        mwPlyRelCurFrm(*lbl_1_bss_65944);
    }
    void* singleObj2 = *(void**)*lbl_1_bss_65944;
    if (((s32 (**)(void*, void*))*(void**)singleObj2)[0x20 / 4](
            *lbl_1_bss_65944, singleObj2) == 3) {
        return 0;
    }
    return 1;
}

extern "C" void fn_1_23DD50(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = (void*)(s32)arg1;
    *(void**)(arg0 + 4) = lbl_1_data_3471C;
    *lbl_1_bss_65944 = 0;
    *(void**)(arg0 + 0xA8) = 0;
}

extern "C" void* fn_1_23DD74(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = (void*)(s32)arg1;
    *(void**)(arg0 + 4) = lbl_1_data_3471C;
    *lbl_1_bss_65944 = 0;
    *(void**)(arg0 + 0xA8) = 0;
    *(void**)(arg0 + 4) = lbl_1_data_346C8;
    *(void**)(arg0 + 0x18AC) = 0;
    *(void**)(arg0 + 0x18B0) = 0;
    *(void**)(arg0 + 0x18B4) = 0;
    *(void**)(arg0 + 0x18B8) = 0;
    releaseRef((RefObj*)*(void**)(arg0 + 0x18AC));
    *(void**)(arg0 + 0x18AC) = 0;
    releaseRef((RefObj*)*(void**)(arg0 + 0x18B0));
    *(void**)(arg0 + 0x18B0) = 0;
    releaseRef((RefObj*)*(void**)(arg0 + 0x18B4));
    *(void**)(arg0 + 0x18B4) = 0;
    void* pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);
    releaseRef((RefObj*)*(void**)(arg0 + 0x18B8));
    *(void**)(arg0 + 0x18B8) = fn_800CC6E4(pool58);
    return arg0_;
}

extern "C" void* fn_1_23DEC0(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 4) = lbl_1_data_346C8;
        if (*(void**)(arg0 + 0x18B4) != 0) {
            releaseRef((RefObj*)*(void**)(arg0 + 0x18B4));
            *(void**)(arg0 + 0x18B4) = 0;
        }
        releaseRef((RefObj*)*(void**)(arg0 + 0x18B8));
        *(void**)(arg0 + 0x18B8) = 0;
        if (arg0 + 0x18B8 != 0) {
            releaseRef((RefObj*)*(void**)(arg0 + 0x18B8));
        }
        if (arg0 + 0x18B4 != 0) {
            releaseRef((RefObj*)*(void**)(arg0 + 0x18B4));
        }
        if (arg0 + 0x18B0 != 0) {
            releaseRef((RefObj*)*(void**)(arg0 + 0x18B0));
        }
        if (arg0 + 0x18AC != 0) {
            releaseRef((RefObj*)*(void**)(arg0 + 0x18AC));
        }
        fn_1_23E048(arg0_, 0);
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}
