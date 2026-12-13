// REL unit .text 0x227154..0x22736C: fn_1_227154 resets the object
// at +0x78 via slot +0x74 with an identity vector and fixes the
// 999/1000 sentinel floats; fn_1_2271F8 releases and zeroes the four
// holders at +0x80; fn_1_22727C lazily creates the entry at
// +0x80+index*4 from the lbl_1_bss_58FB8 table; fn_1_22736C returns
// fn_1_224EF0(arg0) scaled by fn_1_22E868(entry) when the entry's
// +0x90+1 matches lbl_1_bss_56B98's +0x60, else the rodata zero.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_8011D09C(void* arg0);
void fn_1_224B80(void* arg0);
f32 fn_1_224EF0(void* arg0);
void* fn_1_22DCE0(s32 arg);
f32 fn_1_22E868(void* self);
void fn_800590E4(void* p);
void* fn_8005A8B4(void* arg);
void fn_80112FA0(void* arg0);
void fn_1_1EEAB4(void* a, s32 b, void* c);
extern void* lbl_1_bss_56B98;
extern void* lbl_1_bss_58FB8;
extern float lbl_1_rodata_17994;
}

extern "C" void fn_1_227154(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_8011D09C(arg0_);
    f32 vec[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    void* obj78 = *(void**)(arg0 + 0x78);
    ((void (**)(void*, f32*))*(void**)obj78)[0x74 / 4](obj78, vec);
    *(u8*)(arg0 + 0x7C) = 0;
    if (*(f32*)(arg0 + 0x60) == 999.0f && *(f32*)(arg0 + 0x64) == 1000.0f) {
        *(f32*)(arg0 + 0x60) = 99999.0f;
        *(f32*)(arg0 + 0x64) = 100000.0f;
    }
}

extern "C" void fn_1_2271F8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    for (s32 i = 0; i < 4; i++) {
        RefObj* holder = *(RefObj**)(arg0 + 0x80 + i * 4);
        if (holder != 0) {
            holder->refs--;
            if ((holder->refs & 0x7FFFFF) == 0) fn_800590E4(holder);
        }
        *(void**)(arg0 + 0x80 + i * 4) = 0;
    }
    fn_80112FA0(arg0_);
}

extern "C" void fn_1_22727C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_224B80(arg0_);
    if (*(u8*)(arg0 + 0x2C) != 0) {
        void* table = lbl_1_bss_58FB8;
        s32 idx = *(s32*)((char*)table + 0x244);
        char* slot = arg0 + idx * 4;
        if (*(void**)(slot + 0x80) == 0) {
            RefObj* old = *(RefObj**)(slot + 0x80);
            s32 poolArg = (s32)fn_8005A8B4(arg0_);
            if (old != 0) {
                old->refs--;
                if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
            }
            *(void**)(slot + 0x80) = fn_1_22DCE0(poolArg);
        }
        fn_1_1EEAB4(table, idx, *(void**)(slot + 0x80));
        void* other = lbl_1_bss_56B98;
        *(s32*)((char*)*(void**)(slot + 0x80) + 0x28) = idx;
        void* entry = *(void**)(slot + 0x80);
        ((void (**)(void*, char*, int))*(void**)entry)[0x74 / 4](entry, arg0 + 0x6C, 8);
        *(s32*)(slot + 0x90) = *(s32*)((char*)other + 0x60);
    }
}

extern "C" f32 fn_1_22736C(void* arg0) {
    f32 result = fn_1_224EF0(arg0);
    char* slot = (char*)arg0 + *(s32*)((char*)lbl_1_bss_58FB8 + 0x244) * 4;
    if (*(u32*)(slot + 0x80) != 0) {
        if (lbl_1_bss_56B98 != 0 && *(s32*)(slot + 0x90) + 1 == *(s32*)((char*)lbl_1_bss_56B98 + 0x60)) {
            result *= fn_1_22E868(*(void**)(slot + 0x80));
        } else {
            result = lbl_1_rodata_17994;
        }
    }
    return result;
}
