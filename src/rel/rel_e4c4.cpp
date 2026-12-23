// REL unit .text 0xE4C4..0xE738 (auto unit tu_00e4c4).
//
//   fn_1_E4C4: pick the stream size class for the shell state (2 -> 13,
//              3 -> 16, otherwise ECE8 on the stream at lbl_34C4, or 0).
//   fn_1_E528: store the new shell state and stream; frees the old stream when
//              the state was 1.
//   fn_1_E594: when the game state at +0x180 is 1 and the shell state is 2 or 3,
//              format a 50-byte label and queue it with fn_1_6DD8 (callback E6A8).
//   fn_1_E6A8: the callback: format the track label and open the stream through
//              fn_1_6EE4; clears the shell state when the open fails.
//
// Only offsets and call targets are verified against retail; names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define RDP(p, off) (*(void**)((u8*)(p) + (off)))
#define RD32(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_28B0;     // game state: +0x17C, +0x180, +0x24C
extern void* lbl_1_bss_E78;      // owner for fn_1_6EE4 and fn_1_6DD8
extern s32 lbl_1_bss_34C0;       // shell state
extern void* lbl_1_bss_34C4;     // current stream
extern void* lbl_1_bss_730;      // loader globals: +0x64
extern u8 lbl_1_data_1DB8[];     // name tables (+0x120..+0x130)
extern u8 lbl_1_data_1EA4[];     // format for shell state 2
extern u8 lbl_1_data_1EC0[];     // format for shell state 3

void fn_1_4ABF0(void* p);
s32 fn_1_ECE8(void* p);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
void* fn_1_6EE4(void* g, char* name);
void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
void fn_1_E6A8(void);
}

// E4C4: size class of the current shell state.
extern "C" s32 fn_1_E4C4(void) {
    if (lbl_1_bss_34C0 == 3) {
        return 0x10;
    }
    if (lbl_1_bss_34C0 == 2) {
        return 0xd;
    }
    if (lbl_1_bss_34C4 != 0) {
        return fn_1_ECE8(lbl_1_bss_34C4);
    }
    return 0;
}

// E528: install a new shell state (a) and stream (b).
extern "C" void fn_1_E528(s32 a, void* b) {
    if (lbl_1_bss_34C4 != 0 && lbl_1_bss_34C0 == 1) {
        fn_1_4ABF0(lbl_1_bss_34C4);
    }
    lbl_1_bss_34C0 = a;
    lbl_1_bss_34C4 = b;
}

// E594: queue the track label for the shell states 2 and 3 (game state 1 only).
extern "C" void fn_1_E594(void) {
    void* g = lbl_1_bss_28B0;
    if (RD32(g, 0x180) != 1) {
        return;
    }
    s32 st = lbl_1_bss_34C0;
    char buf[0x32];
    if (st == 3) {
        fn_1_13A2DC((u8*)buf, 0x32, (const char*)lbl_1_data_1EC0, RD32(g, 0x17c));
    } else if (st == 2) {
        fn_1_13A2DC((u8*)buf, 0x32, (const char*)lbl_1_data_1EA4, RD32(g, 0x17c));
    } else {
        return;
    }
    void* h = lbl_1_bss_730;
    void* e78 = lbl_1_bss_E78;
    fn_1_6DD8(e78, buf, 0, (s32)RD32(h, 0x64), (s32)RD32(h, 0x64), (s32)fn_1_E6A8, 0, 0, 1);
}

// E6A8: callback of fn_1_6DD8. Formats the label for the current state and opens
// the stream; the shell state is cleared when the open returns null.
extern "C" void fn_1_E6A8(void) {
    u8* d = lbl_1_data_1DB8;
    const char* name = (lbl_1_bss_34C0 == 2) ? (const char*)(d + 0x120) : (const char*)(d + 0x128);
    void* g = lbl_1_bss_28B0;
    char buf[0x32];
    fn_1_13A2DC((u8*)buf, 0x32, (const char*)(d + 0x130), RD32(g, 0x17c), name);
    void* p = fn_1_6EE4(lbl_1_bss_E78, buf);
    lbl_1_bss_34C4 = p;
    if (p == 0) {
        lbl_1_bss_34C0 = 0;
    }
}
