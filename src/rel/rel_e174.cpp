// REL unit .text 0xE174..0xE340 (auto unit tu_00e174).
//
//   fn_1_E174: update the stream state (self+0x14) from the node's +0x8C value;
//              when the step lands on a multiple of 1 (or 3 with flag 0x1F set)
//              run E1F8 and hand the stream to EF3C.
//   fn_1_E1F8: flush the pending record block: fetch the list head (E340), set
//              the big-buffer threshold, and format the debug line through
//              fn_1_13A2DC/fn_1_80114 when the state allows it.
//
// Only offsets and call targets are verified against retail; names are
// placeholders. Vtable/offsets are byte offsets (GC 32-bit layout).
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
#define RD8(p, off) (*(u8*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_28B0;     // game state: +0x17C, +0x180, +0x184, +0x24C
extern void* lbl_1_bss_C50C;     // +0x60C threshold
extern void* lbl_1_bss_14254;    // list head source for E340
extern s32 lbl_1_bss_34C0;       // shell state (2 / 3 select a format)
extern u8 lbl_1_data_1DB8[];     // format strings at +0xC4, +0xD4, +0xE4 ...
extern void* lbl_1_bss_1ED2C;    // sink for the formatted line

void fn_1_E340(void** out, void* list);
void fn_1_E1F8(void* self);
void fn_1_E34C(void* self);
void fn_1_E3C4(void* self);
void fn_1_EF3C(void* self, u8 value);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
s32 fn_1_AE5EC(s32 a);
void fn_1_80114(void* sink, const char* text);
}

// E174: stream state update driven by node+0x8C.
extern "C" void fn_1_E174(void* self, void* node) {
    s32 step = 1;
    if (RD8(self, 0x1f) != 0) {
        step = 3;
    }
    s32 want = (s32)RD32(node, 0x8c);
    s32 cur = (s32)RD32(self, 0x14);
    if (want > cur) {
        if (cur % step == 0) {
            fn_1_E1F8(self);
            void* x = RDP(RDP(self, 0x18), 0x1c);
            fn_1_EF3C(RDP(self, 4), RD8(x, 0xc));
        }
    }
    RD32(self, 0x14) = (u32)want;
}

// E1F8: format and queue the debug line for the current record, then run the
// E34C/E3C4 tail (selected by the flags at +0x1d/+0x1e).
extern "C" void fn_1_E1F8(void* self) {
    u8* d = lbl_1_data_1DB8;
    if (RD8(self, 0x1f) != 0) {
        void* head = 0;
        fn_1_E340(&head, lbl_1_bss_14254);

        void* gc = lbl_1_bss_C50C;
        RD32(RDP(self, 0xc), 0x11948) = RD32(gc, 0x60c);

        void* sub = RDP(self, 0x10);
        u32 g60c = RD32(gc, 0x60c);
        if (RD32(sub, 0x11944) != 0 && g60c < RD32(sub, 0x11948)) {
            const u8* name = 0;
            if (lbl_1_bss_34C0 == 2) {
                name = d + 0xc4;
            } else if (lbl_1_bss_34C0 == 3) {
                name = d + 0xd4;
            }
            if (name) {
                s32 a = fn_1_AE5EC(RD32(lbl_1_bss_28B0, 0x17c));
                u8 buf[0x50];
                fn_1_13A2DC(buf, 0x50, (const char*)(d + 0xe4), (const char*)name, a);
                fn_1_80114(lbl_1_bss_1ED2C, (const char*)buf);
            }
        }
    }
    if (RD8(self, 0x1d) != 0 && RD8(self, 0x1e) != 0) {
        fn_1_E34C(self);
    } else {
        fn_1_E3C4(self);
    }
    RD8(self, 0x1d) = 0;
}
