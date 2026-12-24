// main_rel unit .text 0xFE848-0xFE914: HUD timer text (FE848).
// While the timer is armed (state byte +0x78 of the race record), formats the
// remaining time (0x2EE0 minus elapsed, clamped at zero, in seconds) into a
// text, sets it on the widget and shows it; otherwise hides the widget.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" void* lbl_1_bss_12C5C; // race record
extern "C" void* lbl_1_bss_84C0;  // race context
extern "C" char lbl_1_data_152D0[];

extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_EDD8C(void* text, void* str);

static void setVisible(void* self, s32 visible) {
    void** vt = *(void***)((char*)self + 4);
    ((void (*)(void*, s32))vt[0x2C / 4])(self, visible);
}

extern "C" void fn_1_FE848(void* self) {
    char* rec = (char*)lbl_1_bss_12C5C;
    if (rec[0x78] == 0) {
        setVisible(self, 0);
        return;
    }
    char* ctx = (char*)lbl_1_bss_84C0;
    s32 start = *(s32*)(rec + 0x74);
    s32 total = *(s32*)(*(char**)(ctx + 0xC) + 0xC);
    s32 left = 0x2EE0 - (total - start);
    if (left < 0) {
        left = 0;
    }
    left /= 1000;
    u8 buf[0x20];
    fn_1_13A2DC(buf, 0x20, lbl_1_data_152D0, left);
    fn_1_EDD8C(self, buf);
    setVisible(self, 1);
}
