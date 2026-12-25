// REL unit .text 0x105FF4..0x1060B0 (game audio, sound-bank object):
// fn_1_105FF4 registers the bank CSV; fn_1_106088 forwards to fn_1_104DD4.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" char lbl_1_data_15B34[];

extern "C" void fn_1_104DD4(void* a, s32 b, s32 c);
extern "C" void* fn_1_136A10(void* a, s32 b);
extern "C" void fn_1_6DD8(void* mgr, void* name, void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

extern "C" void fn_1_105FF4(void* self) {
    void** h = (void**)fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    s32 one = 1;
    B(self, 0x2F9) = 0;
    (void)one;
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_15B34, h, 0, 0, 0, 0, 0, 1);
    W(self, 0x2A0) = W(lbl_1_bss_730, 0x80);
}

extern "C" void fn_1_106088(void* self) {
    fn_1_104DD4(self, 0, 1);
}
