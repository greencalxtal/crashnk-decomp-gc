// REL unit .text 0x2145D0..0x214798: fn_1_2145D0 splits a path at
// the last '/' or '\\', interns the directory prefix via
// fn_8006CD3C into +0x20 and the basename via fn_800468DC into +0x1C
// (releasing the old string); fn_1_2146F4 rejoins them into a buffer
// via fn_8006CC28 + strcpy/strcat; fn_1_214754 calls slot +0x5C and
// clears +0x24/+0xC.

typedef unsigned int u32;
typedef signed long s32;

extern "C" {
unsigned int strlen(const char* s);
void* memcpy(void* dst, const void* src, u32 n);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int fn_8006CD3C(void* table, const char* s);
char* fn_8006CC28(void* table, int id);
void* fn_80046988(int n);
void* fn_8004679C();
void* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* block, void* header);
extern void* lbl_1_bss_5D564;
extern u32 lbl_802333A8;
}

extern "C" s32 fn_1_2145D0(void* arg0, const char* path) {
    char* p = (char*)arg0;
    char sp8[0x418];
    s32 len = (s32)strlen(path);
    s32 idx = len - 1;
    s32 ctr = len;
    if (idx >= 0) {
        for (;;) {
            char c = path[idx];
            if (c == 0x5C || c == 0x2F) {
                break;
            }
            idx--;
            ctr--;
            if (ctr == 0) {
                break;
            }
        }
    }
    s32 prefix = idx + 1;
    if (prefix > 0) {
        memcpy(sp8, path, prefix);
    }
    sp8[prefix] = 0;
    *(int*)(p + 0x20) = fn_8006CD3C(lbl_1_bss_5D564, sp8);
    if (lbl_802333A8 == 0) {
        u32 v = (u32)fn_80046988(0x10);
        if (v != 0) {
            v = (u32)fn_8004679C();
        }
        lbl_802333A8 = v;
    }
    u32* header = (u32*)fn_800468DC((void*)lbl_802333A8, path + prefix);
    char* old = *(char**)(p + 0x1C);
    if (old != 0) {
        u32* h = (u32*)(old - 8);
        u32 n = h[1] - 1;
        h[1] = n;
        if (n == 0) fn_8006BD54((void*)h[0], (void*)h);
    }
    *(u32**)(p + 0x1C) = header;
    return 1;
}

extern "C" void fn_1_2146F4(void* arg0, char* out) {
    char* p = (char*)arg0;
    strcpy(out, fn_8006CC28(lbl_1_bss_5D564, *(int*)(p + 0x20)));
    strcat(out, *(char**)(p + 0x1C));
}

extern "C" void fn_1_214754(void* arg0) {
    ((void (**)(void*))*(void**)arg0)[0x5C / 4](arg0);
    *(u32*)((char*)arg0 + 0x24) = 0;
    *(u32*)((char*)arg0 + 0xC) = 0;
}
