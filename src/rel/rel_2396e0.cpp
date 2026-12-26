// REL unit .text 0x2396E0..0x239A24: fn_1_2396E0 frees the
// buffer at arg0 through fn_1_236F64 with size +0xD and kind 5;
// fn_1_23970C allocates a clamped buffer through fn_1_236D64
// with header words; fn_1_239768 converts OSGetTime ticks to a
// scaled unsigned via __div2i/__cvt_sll_flt/__cvt_fp2unsigned;
// fn_1_2397AC/fn_1_239820 construct a rigid-body collection
// member (fn_1_23C490 register, fn_1_254E84 create, RigidBody
// collection search); fn_1_2399E8 initialises the sub-object.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long s32;
typedef signed long long s64;
typedef float f32;

extern float lbl_1_rodata_17AF0;
extern s32 lbl_1_bss_6695C;
extern char lbl_1_data_341D0[];
extern char lbl_1_data_341E4[];
extern char lbl_1_data_34214[];

extern "C" {
void fn_1_2396E0(void* arg0);
void* fn_1_23970C(s32 arg0);
u32 fn_1_239768();
void* fn_1_2397AC(void* arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_1_239820(void* arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4);
void* fn_1_2399E8(void* arg0);
void fn_1_236F64(void* p, u32 size, int n);
void* fn_1_236D64(int size, int align);
u64 OSGetTime();
void fn_1_23C490(void* obj, int zero, int kind);
void fn_1_241830(void* obj);
void fn_1_25610C(void* out, s32 arg);
void fn_1_254E84(void* obj, void* arg, int kind);
s32 fn_1_239428(char* name, char* str);
void fn_1_23A71C(void* obj, void* arg);
void* fn_1_293D7C(void* arg0);
void fn_1_239B08(void* arg0);
void fn_1_2AA680(void* obj, void* arg);
void fn_1_256054(void* out, int minus1);
}

extern "C" void fn_1_2396E0(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_236F64(arg0_, *(u32*)(arg0 + 4) + 0xD, 5);
}

extern "C" void* fn_1_23970C(s32 arg0) {
    s32 size = arg0;
    if (arg0 < 0x33) {
        size = 0x33;
    }
    char* buf = (char*)fn_1_236D64(size + 0xD, 5);
    *(s32*)(buf + 0) = arg0;
    *(s32*)(buf + 4) = size;
    *(s32*)(buf + 8) = 0;
    return buf;
}

extern "C" u32 fn_1_239768() {
    s64 secs = (s64)OSGetTime() / 0x0269FB20;
    return (u32)((f32)secs + lbl_1_rodata_17AF0);
}

extern "C" void* fn_1_2397AC(void* arg0_, void* arg1, s32 arg2, s32 arg3, s32 arg4) {
    fn_1_23C490(arg0_, 0, 0x11C1);
    *(void**)arg0_ = lbl_1_data_341E4;
    fn_1_239820(arg0_, arg1, arg2, arg3, arg4);
    return arg0_;
}

extern "C" void fn_1_239820(void* arg0_, void* arg1, s32 arg2, s32 arg3, s32 arg4) {
    char* arg0 = (char*)arg0_;
    (void)arg4;
    fn_1_241830(*(void**)(arg0 + 0x1C));
    *(void**)(arg0 + 0x20) = arg1;
    if (arg3 == 1) {
        *(u8*)(*(char**)(arg0 + 0x20) + 0x128) = 1;
    }
    s32 local[32];
    fn_1_25610C(local, arg2);
    fn_1_254E84(*(void**)(arg0 + 0x20), local, 0x11C1);
    *(s32*)(arg0 + 8) = *(s32*)(*(char**)(arg0 + 0x20) + 0x120);
    char* holder = **(char***)(*(char**)(arg0 + 0x20) + 0xF8);
    *(void**)(arg0 + 0xC) = *(void**)(holder + 0x124);
    *(s32*)(arg0 + 0x14) = *(s32*)(*(char**)(arg0 + 0xC) + 0x70);
    char* sub124 = *(char**)(*(char**)(arg0 + 0x20) + 0x124);
    if (sub124 != 0) {
        *(s32*)(arg0 + 0x24) = *(s32*)(sub124 + 0x118);
        lbl_1_bss_6695C = *(s32*)(arg0 + 0x24);
    } else {
        *(s32*)(arg0 + 0x24) = 0;
    }
    *(void**)(arg0 + 0x10) = 0;
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(holder + 0xFC)) {
        char* entry = *(char**)(*(char**)(holder + 0x100) + off);
        char* name = ((char* (**)(void*))*(void**)entry)[0x1C / 4](entry);
        if (fn_1_239428(lbl_1_data_341D0, name) == 0) {
            *(void**)(arg0 + 0x10) = *(void**)(entry + 0x104);
        } else {
            i++;
            off += 4;
            continue;
        }
        break;
    }
    if (*(void**)(arg0 + 0x10) == 0) {
        char* created = (char*)fn_1_236D64(0xA8, 8);
        *(s32*)(created + 4) = 0xA8;
        void* result = created;
        if (created != 0) {
            result = fn_1_293D7C(created);
        }
        *(void**)(arg0 + 0x10) = result;
        fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 0x10));
    }
    char* created2 = (char*)fn_1_236D64(0x2C, 0x10);
    *(s32*)(created2 + 4) = 0x2C;
    void* result2 = created2;
    if (created2 != 0) {
        result2 = fn_1_2399E8(created2);
    }
    *(void**)(arg0 + 0x18) = result2;
    fn_1_23A71C(*(void**)(arg0 + 0x1C), *(void**)(arg0 + 0x18));
    fn_1_2AA680(*(void**)(arg0 + 0xC), *(void**)(arg0 + 0x18));
    fn_1_256054(local, -1);
}

extern "C" void* fn_1_2399E8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_239B08(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_34214;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x24) = 0;
    *(s32*)(arg0 + 0x28) = 0;
    return arg0_;
}
