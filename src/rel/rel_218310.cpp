// REL unit .text 0x218310..0x218604: buffered stream reader over
// the file object at arg0+8. fn_1_218310 opens it ("rb"), reads the
// 0x60-byte header, and sets the refill size at +0xC to
// (*(arg0+0x18)+1)/2 when the file is large enough; fn_1_218480
// calls slot +0x5C; fn_1_2184B0 reads with refill/alignment padding.
// Errors notify the callback at lbl_1_bss_5D554 (0 = open, 1 = read).

typedef unsigned int u32;
typedef unsigned char u8;
typedef signed long s32;

extern "C" void (*lbl_1_bss_5D554)(int);
extern char lbl_1_data_30AB0[];

static inline void notifyError(int code) {
    if (lbl_1_bss_5D554 != 0) {
        lbl_1_bss_5D554(code);
    }
}

extern "C" void fn_1_218480(void* arg0);

extern "C" s32 fn_1_218310(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* stream = *(void**)(arg0 + 8);
    u32 opened = ((u32 (**)(void*, const char*))*(void**)stream)[0x58 / 4](stream, lbl_1_data_30AB0);
    if (opened == 0) {
        notifyError(0);
        return 0;
    }
    ((void (**)(void*, int, int))*(void**)stream)[0x8C / 4](stream, 0, 2);
    u32 size = ((u32 (**)(void*))*(void**)stream)[0x90 / 4](stream);
    ((void (**)(void*, int, int))*(void**)stream)[0x8C / 4](stream, 0, 0);
    u32 got = ((u32 (**)(void*, void*, int, int))*(void**)stream)[0x60 / 4](stream, arg0 + 0x14, 1, 0x60);
    if (got != 0x60) {
        fn_1_218480(arg0_);
        notifyError(0);
        return 0;
    }
    u32 half = (*(u32*)(arg0 + 0x18) + 1) >> 1;
    if (half + 0x60 < size) {
        fn_1_218480(arg0_);
        notifyError(0);
        return 0;
    }
    *(u32*)(arg0 + 0xC) = half;
    *(u32*)(arg0 + 0x10) = 0;
    return 1;
}

extern "C" void fn_1_218480(void* arg0) {
    void* stream = *(void**)((char*)arg0 + 8);
    ((void (**)(void*))*(void**)stream)[0x5C / 4](stream);
}

extern "C" s32 fn_1_2184B0(void* arg0_, u8* arg1, u32 arg2, u8 arg3, s32 arg4) {
    char* arg0 = (char*)arg0_;
    s32 mask = arg4 - 1;
    u8* dst = arg1;
    u32 done = 0;
    for (;;) {
        if (done >= arg2) {
            return done;
        }
        u32 chunk = arg2 - done;
        u32 avail = *(u32*)(arg0 + 0xC) - *(u32*)(arg0 + 0x10);
        if (avail < chunk) {
            chunk = avail;
        }
        if (chunk != 0) {
            void* stream = *(void**)(arg0 + 8);
            u32 got = ((u32 (**)(void*, void*, int, u32))*(void**)stream)[0x60 / 4](stream, dst, 1, chunk);
            if (got != chunk) {
                notifyError(1);
                return -1;
            }
            dst += chunk;
            done += chunk;
            *(u32*)(arg0 + 0x10) += chunk;
        }
        if (*(u32*)(arg0 + 0x10) >= *(u32*)(arg0 + 0xC)) {
            u8* aligned = (u8*)((u32)(dst + (arg4 - 1)) & ~(u32)mask);
            if (dst < aligned) {
                u8* q = dst;
                s32 ctr = (s32)(aligned - dst);
                do {
                    *q = 0;
                    q++;
                    done++;
                    ctr--;
                } while (ctr != 0);
            }
            dst = aligned;
            if (arg3 != 0) {
                *(u32*)(arg0 + 0x10) = 0;
                void* stream = *(void**)(arg0 + 8);
                ((void (**)(void*, int, int))*(void**)stream)[0x8C / 4](stream, 0x60, 0);
                continue;
            }
            return done;
        }
    }
}
