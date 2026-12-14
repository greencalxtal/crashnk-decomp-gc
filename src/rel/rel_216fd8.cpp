// REL unit .text 0x216FD8..0x21736C: fn_1_216FD8 releases the channel
// at *(arg0+0x14)+0x4C and sets flag 0x10; fn_1_217028 sizes +0x50
// from the stream at arg1+0x54; fn_1_217074 returns its +0xC;
// fn_1_217090 opens the stream (fn_1_218310), allocates a 0x4000
// buffer via slot +0xB8, decodes via fn_1_217E6C into the object at
// +0x54 and feeds 0x4000 chunks to fn_1_215A44.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void MIXReleaseChannel(int channel);
void fn_80058A40();
void* fn_1_2118C8();
void* fn_1_211F24(s32 arg);
void fn_1_215A44(void* buf, s32 a, void* b, int size);
u8 fn_1_217E6C(void* obj, u32 size, void* src, int flag, void* arg);
u8 fn_1_218310(void* arg0, void* arg1);
void fn_1_218480(void* arg);
u32 fn_1_2184B0(void* stream, void* dst, u32 len, int zero, int one);
void* fn_8005A8B4(void* arg);
void* memset(void* dst, int v, u32 n);
void fn_800590E4(void* p);
extern void* lbl_1_bss_5D550;
}

extern "C" void fn_1_216FD8(void* arg0) {
    char* inner = *(char**)((char*)arg0 + 0x14);
    if (*(u32*)(inner + 0x4C) != 0) {
        MIXReleaseChannel(*(int*)(inner + 0x4C));
        *(u32*)(inner + 0x4C) = 0;
    }
    u32* flags = (u32*)(inner + 0x18);
    *flags = (*flags & ~0x10u) | 0x10u;
}

extern "C" void fn_1_217028(void* arg0, void* arg1) {
    fn_80058A40();
    *(s32*)((char*)arg0 + 0x50) = *(s32*)(*(char**)((char*)arg1 + 0x54) + 8) * 2 + 2;
}

extern "C" s32 fn_1_217074(void* arg0) {
    char* inner = *(char**)((char*)arg0 + 0x54);
    if (inner != 0) {
        return *(s32*)(inner + 0xC);
    }
    return 0;
}

extern "C" s32 fn_1_217090(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_8005A8B4(arg0);
    RefObj* sp8 = (RefObj*)fn_1_2118C8();
    if (fn_1_218310(sp8, arg1) == 0) {
        if (sp8 != 0) {
            sp8->refs--;
            if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
        }
        return 0;
    }
    void* holder = lbl_1_bss_5D550;
    u32 size = *(u32*)((char*)sp8 + 0xC);
    void* slotObj = *(void**)((char*)holder + 0x20);
    u32 rounded = (size + 0x1F) & ~0x1Fu;
    void* buf = ((void* (**)(void*, int, int, void*))*(void**)slotObj)[0xB8 / 4](slotObj, 0x4000, 0x20, sp8);
    RefObj* old54 = *(RefObj**)(arg0 + 0x54);
    s32 poolArg = (s32)fn_8005A8B4(arg0);
    if (old54 != 0) {
        old54->refs--;
        if ((old54->refs & 0x7FFFFF) == 0) fn_800590E4(old54);
    }
    *(void**)(arg0 + 0x54) = fn_1_211F24(poolArg);
    if (fn_1_217E6C(*(void**)(arg0 + 0x54), size, (char*)sp8 + 0x14, ((*(u32*)(arg0 + 0x18)) >> 1) & 1, arg1) == 0) {
        RefObj* bad = *(RefObj**)(arg0 + 0x54);
        if (bad != 0) {
            bad->refs--;
            if ((bad->refs & 0x7FFFFF) == 0) fn_800590E4(bad);
        }
        *(void**)(arg0 + 0x54) = 0;
        void* slotObj2 = *(void**)((char*)holder + 0x20);
        ((void (**)(void*, void*))*(void**)slotObj2)[0xE4 / 4](slotObj2, buf);
        fn_1_218480(sp8);
        if (sp8 != 0) {
            sp8->refs--;
            if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
        }
        return 0;
    }
    void* newObj = *(void**)(arg0 + 0x54);
    *(s32*)(arg0 + 0x50) = *(s32*)((char*)newObj + 8) * 2 + 2;
    s32 offset = *(s32*)((char*)newObj + 8);
    u32 remaining = size;
    while (remaining >= 0x4000) {
        if (fn_1_2184B0(sp8, buf, 0x4000, 0, 1) != 0x4000) {
            memset(buf, 0, 0x4000);
        }
        fn_1_215A44((char*)lbl_1_bss_5D550 + 0x2C, offset, buf, 0x4000);
        offset += 0x4000;
        remaining -= 0x4000;
    }
    if (remaining != 0) {
        if (remaining != fn_1_2184B0(sp8, buf, remaining, 0, 1)) {
            memset(buf, 0, 0x4000);
        }
        memset((char*)buf + remaining, 0, 0x4000 - remaining);
        fn_1_215A44((char*)lbl_1_bss_5D550 + 0x2C, offset, buf, rounded);
    }
    fn_1_218480(sp8);
    void* slotObj3 = *(void**)((char*)holder + 0x20);
    ((void (**)(void*, void*))*(void**)slotObj3)[0xE4 / 4](slotObj3, buf);
    if (sp8 != 0) {
        sp8->refs--;
        if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
    }
    return 1;
}
