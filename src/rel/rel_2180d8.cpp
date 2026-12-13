// REL unit .text 0x2180D8..0x218300: command producers for the ring
// at *(lbl_1_bss_5D550)+0x3C. fn_1_2180D8 posts type 0 with the
// rejoined path text (fn_1_2146F4 into the command), fn_1_218144
// posts type 1, fn_1_218184 posts type 4 (when the +0xC bit test and
// the sub-object byte allow) and type 2/3 by the +0x24 switch.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

struct Cmd0 {
    s32 type;
    s32 arg;
    void* self;
    char text[0x400];
};

struct Cmd4 {
    s32 type;
    s32 arg;
    u32 value;
    char pad[0x400];
};

extern float lbl_1_rodata_17830;
extern void* lbl_1_bss_5D550;

extern "C" {
void fn_1_2146F4(void* self, char* out);
s32 fn_1_216C1C(void* queue, void* cmd);
}

static inline void* queuePtr() {
    return (char*)lbl_1_bss_5D550 + 0x3C;
}

extern "C" s32 fn_1_2180D8(void* arg0, s32 arg1) {
    char* p = (char*)arg0;
    u32* flags = (u32*)(p + 0x18);
    *flags = (*flags & ~1u) | 1u;
    Cmd0 cmd;
    cmd.type = 0;
    cmd.arg = arg1;
    cmd.self = arg0;
    s32 old = *(s32*)(p + 4);
    *(s32*)(p + 4) = old + 1;
    fn_1_2146F4(arg0, cmd.text);
    fn_1_216C1C(queuePtr(), &cmd);
    return 1;
}

extern "C" void fn_1_218144(s32 arg1) {
    Cmd4 cmd;
    cmd.type = 1;
    cmd.arg = arg1;
    fn_1_216C1C(queuePtr(), &cmd);
}

static inline u32 convArg0(void* arg0) {
    char* p = (char*)arg0;
    char* sub = *(char**)(p + 8);
    return (u32)(lbl_1_rodata_17830 * (*(f32*)(p + 0x10) * *(f32*)(p + 0x14) * *(f32*)(sub + 0x10)));
}

extern "C" s32 fn_1_218184(void* arg0, s32 arg1) {
    char* p = (char*)arg0;
    u8 var5 = 1;
    u32 flagsC = *(u32*)(p + 0xC);
    u8 cond = (flagsC & 1) || (flagsC & 2);
    if (!cond && *(u8*)(*(char**)(p + 8) + 0xC) == 0) {
        var5 = 0;
    }
    if (var5 != 0) {
        Cmd4 cmd;
        cmd.type = 4;
        cmd.arg = arg1;
        cmd.value = convArg0(arg0);
        fn_1_216C1C(queuePtr(), &cmd);
    }
    s32 kind = *(s32*)(p + 0x24);
    switch (kind) {
    case 1: {
        Cmd4 cmd;
        cmd.type = 2;
        cmd.arg = arg1;
        cmd.value = convArg0(arg0);
        fn_1_216C1C(queuePtr(), &cmd);
        break;
    }
    case 2: {
        Cmd4 cmd;
        cmd.type = 3;
        cmd.arg = arg1;
        fn_1_216C1C(queuePtr(), &cmd);
        break;
    }
    }
    u32 flags18 = *(u32*)(p + 0x18);
    return (flags18 & 1) || (flags18 & 2);
}
