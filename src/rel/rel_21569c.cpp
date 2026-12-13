// REL unit .text 0x21569C..0x216B60: AX/DVD/ARQ audio streaming.
// Stream setup/teardown (fn_1_2156E8/fn_1_21584C), the 4K-sector
// ring reader (fn_1_215B74/fn_1_215C64/fn_1_215D84 over the
// lbl_1_bss_5D56C buffer), voice acquire/free (fn_1_215E58/
// fn_1_215F38), the per-frame feed (fn_1_215FF8) and the file
// loader with AX voice setup (fn_1_2161DC). SDK call shapes were
// verified in retail registers: DVDReadPrio(fileInfo, addr, len,
// offset, prio), DVDOpen(name, fileInfo), ARQPostRequest with
// eight register args ending in the fn_1_2159F4 callback, and
// OSRestoreInterrupts taking the OSDisableInterrupts return.
// Names are local placeholders: only offsets, slots and call
// targets are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;
typedef signed char s8;
typedef signed short s16;
typedef float f32;

extern void* lbl_1_bss_5D550;
extern u8 lbl_1_bss_5D568;
extern u8 lbl_1_bss_5D569;
extern void* lbl_1_bss_5D56C;
extern void (*lbl_1_bss_5D554)(s32 arg);
extern s32 lbl_802339D8;
extern void* lbl_80233C80;
extern u32 lbl_1_data_308A0;
extern u32 lbl_1_data_308A4;
extern s32 lbl_1_data_308A8;
extern s32 lbl_1_data_308AC;

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void* memset(void* dst, s32 val, u32 n);
s32 strlen(const char* s);
s32 ARQPostRequest(void* req, s32 a, s32 b, s32 c, void* addr, s32 offset, s32 len, void* cb);
void DCFlushRange(void* addr, s32 len);
s32 DVDOpen(void* name, void* fileInfo);
void DVDClose(void* fileInfo);
s32 DVDReadPrio(void* fileInfo, void* addr, s32 len, s32 offset, s32 prio);
void* AXAcquireVoice(s32 a, s32 b, s32 c);
void AXFreeVoice(void* voice);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32 level);
void fn_800590E4(void* obj);
void* fn_8005A8B4(void* obj);
void* fn_80070574(s32 arg);
void fn_1_213B7C(void* arg);
void fn_1_215128(void);
void fn_1_216B60(void* arg);
void fn_1_216B84(void* arg);
void fn_1_216B88(void* arg);
u8 fn_1_216BCC(void* arg);
void fn_1_2159F4(void);
u8 fn_1_215E58(void* arg0, void* arg1, u32* arg2);
void fn_1_215F38(void* arg0, void* arg1, u32* arg2);
void fn_1_216860(void* arg0);
void fn_1_2169C4(void* arg0);
}

struct RefObj {
    void* vt;   // +0x00
    s32 refs;   // +0x04
};

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void* poolObj(void) {
    return *(void**)((char*)lbl_1_bss_5D550 + 0x20);
}

static inline void arqWait(void* req, void* addr, s32 offset, s32 len) {
    lbl_1_bss_5D569 = 0;
    ARQPostRequest(req, 0, 0, 1, addr, offset, len, (void*)&fn_1_2159F4);
    while (lbl_1_bss_5D569 == 0) {
    }
}

extern "C" void fn_1_2159F4(void) {
    lbl_1_bss_5D569 = 1;
}

extern "C" void fn_1_215AD0(void) {
    void* obj = poolObj();
    lbl_1_bss_5D56C = ((void* (**)(void*, s32, s32))*(void**)obj)[0xB8 / 4](obj, 0x1000, 0x20);
}

extern "C" void fn_1_215B1C(void) {
    if (lbl_1_bss_5D56C != 0) {
        void* obj = poolObj();
        ((void (**)(void*))*(void**)obj)[0xE4 / 4](obj);
        lbl_1_bss_5D56C = 0;
    }
}

extern "C" {
void fn_1_215C64(void* arg0, void* dst, u32 len);
void fn_1_215D84(void* arg0, u32 sector);
}

extern "C" u32 fn_1_215B74(void* arg0_, void* dst_, u32 len, u8 wrap) {
    char* arg0 = (char*)arg0_;
    u8* dst = (u8*)dst_;
    u32 written = 0;
    while (written < len) {
        u32 chunk = len - written;
        u32 space = *(u32*)(arg0 + 0x40) - *(u32*)(arg0 + 0x44);
        if (space < chunk) {
            chunk = space;
        }
        if (chunk != 0) {
            fn_1_215C64(arg0_, dst, chunk);
            dst += chunk;
            written += chunk;
            *(u32*)(arg0 + 0x44) = *(u32*)(arg0 + 0x44) + chunk;
        }
        if (*(u32*)(arg0 + 0x44) < *(u32*)(arg0 + 0x40)) {
            continue;
        }
        u8* aligned = (u8*)(((u32)dst + 7) & ~7u);
        while (dst < aligned) {
            *dst = 0;
            dst++;
            written++;
        }
        if (wrap == 0) {
            break;
        }
        *(u32*)(arg0 + 0x44) = 0;
        *(u32*)(arg0 + 0x3C) = 0;
    }
    return written;
}

extern "C" void fn_1_215C64(void* arg0_, void* dst_, u32 len) {
    char* arg0 = (char*)arg0_;
    u8* dst = (u8*)dst_;
    u32 remaining = len;
    u32 off = *(u32*)(arg0 + 0x3C) & 0xFFF;
    u32 sector = *(u32*)(arg0 + 0x3C) >> 12;
    if (off != 0) {
        fn_1_215D84(arg0_, sector);
        sector++;
        u32 n = 0x1000 - off;
        if (remaining < n) {
            n = remaining;
        }
        memcpy(dst, (char*)lbl_1_bss_5D56C + off, n);
        dst += n;
        remaining -= n;
        *(u32*)(arg0 + 0x3C) = *(u32*)(arg0 + 0x3C) + n;
    }
    u32 full = remaining >> 12;
    for (u32 i = 0; i < full; i++) {
        fn_1_215D84(arg0_, sector);
        sector++;
        memcpy(dst, lbl_1_bss_5D56C, 0x1000);
        remaining -= 0x1000;
        dst += 0x1000;
        *(u32*)(arg0 + 0x3C) = *(u32*)(arg0 + 0x3C) + 0x1000;
    }
    if (remaining != 0) {
        fn_1_215D84(arg0_, sector);
        memcpy(dst, lbl_1_bss_5D56C, remaining);
        *(u32*)(arg0 + 0x3C) = *(u32*)(arg0 + 0x3C) + remaining;
    }
}

extern "C" void fn_1_215D84(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 cacheKey = *(u32*)(arg0 + 0x30);
    if (lbl_1_data_308A0 == cacheKey && lbl_1_data_308A4 == arg1) {
        return;
    }
    lbl_1_data_308A4 = arg1;
    lbl_1_data_308A0 = cacheKey;
    u32 sectorOff = arg1 << 12;
    s32 avail = *(s32*)(arg0 + 0x34) - (s32)sectorOff - 0x60;
    s32 n = avail > 0 ? avail : 0;
    s32 size = 0x1000;
    if (n < 0x1000) {
        size = n;
    }
    DVDReadPrio(arg0_, lbl_1_bss_5D56C, (size + 0x1F) & (s32)~0x1F, (s32)sectorOff + 0x60, 2);
}

extern "C" void fn_1_21569C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_213B7C(arg0_);
    *(s32*)(arg0 + 0x2C) = lbl_1_data_308A8;
    *(s32*)(arg0 + 0x30) = lbl_1_data_308A8 + lbl_1_data_308AC;
}

extern "C" u8 fn_1_215E58(void* arg0_, void* unused1, u32* arg2) {
    char* arg0 = (char*)arg0_;
    *(u32*)(arg0 + 4) = 0x8000;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* entry = arg0 + 0x18 + i * 0xB0;
        *(void**)(entry + 0xA8) = AXAcquireVoice(0x1F, 0, 0);
        u32 cur = arg2[0];
        u32 next = cur + ((*(u32*)(arg0 + 4) + 0x1F) & ~0x1Fu);
        if (next > arg2[1]) {
            cur = 0;
        } else {
            arg2[0] = next;
        }
        *(u32*)(entry + 0xAC) = cur;
    }
    void* obj = poolObj();
    *(void**)(arg0 + 8) = ((void* (**)(void*, u32, s32))*(void**)obj)[0xB8 / 4](obj, *(u32*)(arg0 + 4) >> 1, 0x20);
    return 1;
}

extern "C" void fn_1_215F38(void* arg0_, void* unused1, u32* arg2) {
    char* arg0 = (char*)arg0_;
    if (*(void**)(arg0 + 8) != 0) {
        void* obj = poolObj();
        ((void (**)(void*))*(void**)obj)[0xE4 / 4](obj);
        *(void**)(arg0 + 8) = 0;
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* entry = arg0 + 0x18 + i * 0xB0;
        AXFreeVoice(*(void**)(entry + 0xA8));
        *(void**)(entry + 0xA8) = 0;
        if (*(u32*)(entry + 0xAC) != 0) {
            arg2[0] = 0x1C100;
            *(u32*)(entry + 0xAC) = 0;
        }
    }
}

extern "C" s32 fn_1_2156E8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(s32*)(*(char**)(arg0 + 0x1C) + 8) == 0) {
        return 1;
    }
    lbl_1_bss_5D568 = 0;
    fn_1_215AD0();
    char* list38 = *(char**)(arg0 + 0x38);
    s32 count = *(s32*)(list38 + 8);
    for (s32 i = 0; i < count; i++) {
        char* item = *(char**)(list38 + 0x10) + i * 0x17C;
        void* ctx = fn_8005A8B4(arg0_);
        if (fn_1_215E58(item, ctx, (u32*)(arg0 + 0x2C)) == 0) {
            return 0;
        }
    }
    fn_1_216B60(arg0 + 0x3C);
    fn_1_216B88(arg0 + 0x3C);
    refRelease(*(RefObj**)(arg0 + 0x34));
    *(void**)(arg0 + 0x34) = fn_80070574(*(s32*)(arg0 + 0x20));
    void* stream = *(void**)(arg0 + 0x34);
    s32 sp10;
    s32 spC;
    s32 sp8;
    ((void (**)(s32*, void*, void*))*(void**)stream)[0x78 / 4](&sp10, stream, (void*)&fn_1_215128);
    ((void (**)(s32*, void*, s32))*(void**)stream)[0x90 / 4](&spC, stream, 0x1000);
    ((void (**)(s32*, void*))*(void**)stream)[0x6C / 4](&sp8, stream);
    return sp8 == lbl_802339D8;
}

extern "C" void fn_1_21584C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(s32*)(*(char**)(arg0 + 0x1C) + 8) == 0) {
        return;
    }
    while (fn_1_216BCC(arg0 + 0x3C) == 0) {
        void* obj = lbl_80233C80;
        void* temp = ((void* (**)(void*))*(void**)obj)[0x50 / 4](obj);
        s32 sink;
        ((void (**)(s32*, void*))*(void**)temp)[0x68 / 4](&sink, temp);
    }
    lbl_1_bss_5D568 = 1;
    while (1) {
        void* stream = *(void**)(arg0 + 0x34);
        u8 busy = ((u8 (**)(void*))*(void**)stream)[0x74 / 4](stream);
        if (busy == 0) {
            break;
        }
        void* obj = lbl_80233C80;
        void* temp = ((void* (**)(void*))*(void**)obj)[0x50 / 4](obj);
        s32 sink;
        ((void (**)(s32*, void*))*(void**)temp)[0x68 / 4](&sink, temp);
    }
    {
        void* obj = lbl_80233C80;
        void* temp = ((void* (**)(void*))*(void**)obj)[0x50 / 4](obj);
        s32 sink;
        void* stream = *(void**)(arg0 + 0x34);
        ((void (**)(s32*, void*, void*))*(void**)temp)[0x54 / 4](&sink, temp, stream);
    }
    refRelease(*(RefObj**)(arg0 + 0x34));
    *(void**)(arg0 + 0x34) = 0;
    char* list38 = *(char**)(arg0 + 0x38);
    s32 count = *(s32*)(list38 + 8);
    for (s32 i = 0; i < count; i++) {
        char* item = *(char**)(list38 + 0x10) + i * 0x17C;
        void* ctx = fn_8005A8B4(arg0_);
        fn_1_215F38(item, ctx, (u32*)(arg0 + 0x2C));
    }
    fn_1_215B1C();
    fn_1_216B84(arg0 + 0x3C);
}

extern "C" u32 fn_1_215A04(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 cur = *(u32*)arg0;
    u32 next = cur + (u32)((arg1 + 0x1F) & (s32)~0x1F);
    if (next > *(u32*)(arg0 + 4)) {
        return 0;
    }
    *(u32*)arg0 = next;
    return cur;
}

extern "C" void fn_1_215A34(s32* arg0) {
    *arg0 = 0x1C100;
}

extern "C" void fn_1_215A44(s32 unused0, s32 arg1, void* arg2, s32 arg3) {
    DCFlushRange(arg2, arg3);
    s32 req[8];
    arqWait(req, arg2, arg1, arg3);
}

extern "C" void fn_1_215E24(void* arg0_, u8 arg1, u8 arg2) {
    char* arg0 = (char*)arg0_;
    *(s32*)arg0 = 0;
    *(s32*)arg0 = (*(s32*)arg0 & (s32)~1) | arg1;
    *(s32*)(arg0 + 0x14) = (arg2 != 0) + 1;
}

extern "C" void fn_1_215FF8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 flags = *(s32*)arg0;
    if ((flags & 2) == 0) {
        return;
    }
    if ((flags & 4) == 0) {
        return;
    }
    char* voice0 = *(char**)(arg0 + 0xC0);
    u32 pair = ((u32)*(u16*)(voice0 + 0x1B2) << 16) | *(u16*)(voice0 + 0x1B4);
    u32 pos = (pair >> 1) - *(u32*)(arg0 + 0xC4);
    u32 total = *(u32*)(arg0 + 4);
    *(u32*)(arg0 + 0x0C) = *(u32*)(arg0 + 0x0C) + ((total + (pos - *(u32*)(arg0 + 0x10))) % total);
    if ((*(u8*)arg0 & 1) == 0 && *(u32*)(arg0 + 0x0C) >= *(u32*)(arg0 + 0x5C)) {
        fn_1_2169C4(arg0_);
        fn_1_216860(arg0_);
        return;
    }
    u32 half = *(u32*)(arg0 + 4) >> 1;
    u32 oldBlock = *(u32*)(arg0 + 0x10) / half;
    *(u32*)(arg0 + 0x10) = pos;
    if (pos / half == oldBlock) {
        return;
    }
    s32 req[8];
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* entry = arg0 + 0x18 + i * 0xB0;
        u32 n = fn_1_215B74(entry, *(void**)(arg0 + 8), half, *(u8*)arg0 & 1);
        if (n < half) {
            memset((char*)*(void**)(arg0 + 8) + n, 0, half - n);
        }
        void* buf = *(void**)(arg0 + 8);
        u32 off = *(u32*)(entry + 0xAC) + oldBlock * half;
        DCFlushRange(buf, (s32)half);
        arqWait(req, buf, (s32)off, (s32)half);
        if (oldBlock == 0) {
            s32 level = OSDisableInterrupts();
            char* voice = *(char**)(entry + 0xA8);
            *(s32*)(voice + 0x1C) |= 0x100000;
            *(u16*)(voice + 0x1EC) = *(u8*)buf;
            *(u16*)(voice + 0x1EE) = 0;
            *(u16*)(voice + 0x1F0) = 0;
            OSRestoreInterrupts(level);
        }
    }
}

static inline s32 failClose(char* arg0, s32 closeDownTo) {
    for (s32 j = closeDownTo; j > 0; j--) {
        DVDClose(arg0 + 0x18 + (j - 1) * 0xB0);
    }
    char* owner = *(char**)(arg0 + 0x178);
    *(s32*)(owner + 0x18) &= (s32)~1;
    refRelease(*(RefObj**)(arg0 + 0x178));
    *(void**)(arg0 + 0x178) = 0;
    if (lbl_1_bss_5D554 != 0) {
        lbl_1_bss_5D554(0);
    }
    return 0;
}

extern "C" s32 fn_1_2161DC(void* arg0_, char* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0x178) = arg2;
    s32 req[8];
    char nameBuf[512];
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* entry = arg0 + 0x18 + i * 0xB0;
        char* openName = arg1;
        if (i == 1) {
            u32 len = (u32)strlen(arg1);
            memcpy(nameBuf, arg1, len + 1);
            nameBuf[len - 1] = (char)(nameBuf[len - 1] + 6);
            openName = nameBuf;
        }
        s32 ok;
        if (DVDOpen(openName, entry) == 0) {
            if (lbl_1_bss_5D554 != 0) {
                lbl_1_bss_5D554(0);
            }
            ok = 0;
        } else {
            u32 fileSize = *(u32*)(entry + 0x34);
            lbl_1_data_308A0 = *(u32*)(entry + 0x30);
            lbl_1_data_308A4 = 0xFFFFFFFFu;
            DVDReadPrio(entry, lbl_1_bss_5D56C, 0x60, 0, 2);
            char* buf = (char*)lbl_1_bss_5D56C;
            *(u32*)(entry + 0x48) = *(u32*)(buf + 0);
            *(u32*)(entry + 0x4C) = *(u32*)(buf + 4);
            *(u32*)(entry + 0x50) = *(u32*)(buf + 8);
            *(u16*)(entry + 0x54) = *(u16*)(buf + 0x0C);
            *(u16*)(entry + 0x56) = *(u16*)(buf + 0x0E);
            *(u32*)(entry + 0x58) = *(u32*)(buf + 0x10);
            *(u32*)(entry + 0x5C) = *(u32*)(buf + 0x14);
            *(u32*)(entry + 0x60) = *(u32*)(buf + 0x18);
            memcpy(entry + 0x64, buf + 0x1C, 0x20);
            *(u16*)(entry + 0x84) = *(u16*)(buf + 0x3C);
            *(u16*)(entry + 0x86) = *(u16*)(buf + 0x3E);
            *(u16*)(entry + 0x88) = *(u16*)(buf + 0x40);
            *(u16*)(entry + 0x8A) = *(u16*)(buf + 0x42);
            *(u16*)(entry + 0x8C) = *(u16*)(buf + 0x44);
            *(u16*)(entry + 0x8E) = *(u16*)(buf + 0x46);
            *(u16*)(entry + 0x90) = *(u16*)(buf + 0x48);
            memcpy(entry + 0x92, buf + 0x4A, 0x10);
            *(u32*)(entry + 0xA2) = *(u32*)(buf + 0x5A);
            *(u16*)(entry + 0xA6) = *(u16*)(buf + 0x5E);
            if ((u32)((( *(u32*)(entry + 0x4C) + 1) >> 1) + 0x60) < fileSize) {
                DVDClose(entry);
                if (lbl_1_bss_5D554 != 0) {
                    lbl_1_bss_5D554(0);
                }
                ok = 0;
            } else {
                ok = 1;
                *(u32*)(entry + 0x3C) = 0;
                *(u32*)(entry + 0x40) = (*(u32*)(entry + 0x4C) + 1) >> 1;
                *(u32*)(entry + 0x44) = 0;
            }
        }
        if (ok == 0) {
            return failClose(arg0, i);
        }
        if (*(u16*)(entry + 0x56) != 0 || *(u32*)(entry + 0x50) != 0x7D00) {
            return failClose(arg0, i + 1);
        }
        for (s32 round = 0; round < 2; round++) {
            u32 half = *(u32*)(arg0 + 4) >> 1;
            u32 n = fn_1_215B74(entry, *(void**)(arg0 + 8), half, *(u8*)arg0 & 1);
            if (n < half) {
                memset((char*)*(void**)(arg0 + 8) + n, 0, half - n);
            }
            void* buf = *(void**)(arg0 + 8);
            u32 off = *(u32*)(entry + 0xAC) + (u32)round * half;
            DCFlushRange(buf, (s32)half);
            arqWait(req, buf, (s32)off, (s32)half);
        }
    }
    {
        s32 level = OSDisableInterrupts();
        s32 count = *(s32*)(arg0 + 0x14);
        for (s32 i = 0; i < count; i++) {
            char* entry = arg0 + 0x18 + i * 0xB0;
            char* voice = *(char**)(entry + 0xA8);
            *(s32*)(voice + 0x1C) |= 0x2120F;
            *(u16*)(voice + 0x140) = 2;
            *(u16*)(voice + 0x146) = 0;
            *(u16*)(voice + 0x148) = 1;
            if (count == 1) {
                *(u16*)(voice + 0x144) = 3;
            } else if (i == 0) {
                *(u16*)(voice + 0x144) = 1;
            } else {
                *(u16*)(voice + 0x144) = 2;
            }
            *(u16*)(voice + 0x1A6) = 1;
            *(u16*)(voice + 0x1A8) = 0;
            u32 bufOff = *(u32*)(entry + 0xAC);
            u32 t1 = (bufOff * 2) + 2;
            *(u16*)(voice + 0x1AA) = (u16)(t1 >> 16);
            *(u16*)(voice + 0x1AC) = (u16)t1;
            u32 t2 = (((bufOff + *(u32*)(arg0 + 4)) * 2) - 1);
            *(u16*)(voice + 0x1AE) = (u16)(t2 >> 16);
            *(u16*)(voice + 0x1B0) = (u16)t2;
            u32 t3 = (bufOff * 2) + 2;
            *(u16*)(voice + 0x1B2) = (u16)(t3 >> 16);
            *(u16*)(voice + 0x1B4) = (u16)t3;
            for (s32 k = 0; k < 14; k++) {
                *(u16*)(voice + 0x1B6 + k * 2) = *(u16*)(entry + 0x64 + k * 2);
            }
            *(u16*)(voice + 0x19C) = 0x8000;
            *(u16*)(voice + 0x19E) = 0;
        }
        OSRestoreInterrupts(level);
    }
    *(s32*)(arg0 + 0x0C) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)arg0 = (*(s32*)arg0 & (s32)~2) | 2;
    char* owner = *(char**)(arg0 + 0x178);
    *(s32*)(owner + 0x18) = (*(s32*)(owner + 0x18) & (s32)~2) | 2;
    *(s32*)(owner + 0x18) &= (s32)~1;
    return 1;
}

extern "C" void fn_1_216860(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if ((*(s32*)arg0 & 2) == 0) {
        return;
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        DVDClose(arg0 + 0x18 + i * 0xB0);
    }
    *(s32*)arg0 &= (s32)~2;
    char* owner = *(char**)(arg0 + 0x178);
    *(s32*)(owner + 0x18) &= (s32)~2;
    refRelease(*(RefObj**)(arg0 + 0x178));
    *(void**)(arg0 + 0x178) = 0;
}

extern "C" void fn_1_21690C(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if ((*(s32*)arg0 & 2) == 0) {
        return;
    }
    s32 level = OSDisableInterrupts();
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* voice = *(char**)(arg0 + 0xC0 + i * 0xB0);
        *(s32*)(voice + 0x1C) |= 0x14;
        *(u16*)(voice + 0x146) = 1;
        *(u16*)(voice + 0x14A) = (u16)arg1;
        *(u16*)(voice + 0x14E) = (u16)arg1;
    }
    *(s32*)arg0 = (*(s32*)arg0 & (s32)~4) | 4;
    char* owner = *(char**)(arg0 + 0x178);
    if (owner != 0) {
        *(s32*)(owner + 0x18) = (*(s32*)(owner + 0x18) & (s32)~4) | 4;
    }
    OSRestoreInterrupts(level);
}

extern "C" void fn_1_2169C4(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 level = OSDisableInterrupts();
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* voice = *(char**)(arg0 + 0xC0 + i * 0xB0);
        *(s32*)(voice + 0x1C) |= 4;
        *(u16*)(voice + 0x146) = 0;
    }
    *(s32*)arg0 &= (s32)~4;
    char* owner = *(char**)(arg0 + 0x178);
    if (owner != 0) {
        *(s32*)(owner + 0x18) &= (s32)~4;
    }
    OSRestoreInterrupts(level);
}

extern "C" void fn_1_216A54(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg1 == 0 && (*(s32*)arg0 & 4) == 0) {
        *(s32*)arg0 &= (s32)~8;
        return;
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* voice = *(char**)(arg0 + 0xC0 + i * 0xB0);
        *(s32*)(voice + 0x1C) |= 4;
        *(u16*)(voice + 0x146) = (arg1 == 0) ? 1 : 0;
    }
    if (arg1 != 0) {
        *(s32*)arg0 = (*(s32*)arg0 & (s32)~8) | 8;
    } else {
        *(s32*)arg0 &= (s32)~8;
    }
}

extern "C" void fn_1_216AE8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    s32 level = OSDisableInterrupts();
    for (s32 i = 0; i < *(s32*)(arg0 + 0x14); i++) {
        char* voice = *(char**)(arg0 + 0xC0 + i * 0xB0);
        *(s32*)(voice + 0x1C) |= 0x10;
        *(u16*)(voice + 0x14A) = (u16)arg1;
        *(u16*)(voice + 0x14E) = (u16)arg1;
    }
    OSRestoreInterrupts(level);
}
