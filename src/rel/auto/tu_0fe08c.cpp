// main_rel unit .text 0xFE08C-0xFE150: HUD element colour sync (FE08C).
// Reads the racer's colour record (+0x24 team, +0x8 id) and pushes it to the
// widget through its setColor slot (vptr +4, slot 0x28) once per change.
// The flag byte at +0x8C is set after the first push.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

extern "C" void* lbl_1_bss_12C5C; // kart list
extern "C" void* lbl_1_bss_3AEC0; // colour manager
extern "C" f32 lbl_1_rodata_15D08;

extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_E82DC(void* mgr, s32 team, s32 id);

extern "C" void fn_1_FE08C(void* self) {
    char* s = (char*)self;
    if (s[0x8C] != 0) {
        return;
    }
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, *(s32*)(s + 0x1C));
    if (kart == 0) {
        return;
    }
    char* obj = *(char**)(kart + 8);
    if (obj == 0) {
        return;
    }
    f32* c = (f32*)fn_1_E82DC(lbl_1_bss_3AEC0, *(s32*)(obj + 0x24), (s32)*(u16*)(obj + 8));
    if (lbl_1_rodata_15D08 == c[3]) {
        return;
    }
    f32 rgba[4];
    rgba[0] = c[0];
    rgba[1] = c[1];
    rgba[2] = c[2];
    rgba[3] = c[3];
    void** vt = *(void***)(s + 4);
    ((void (*)(void*, f32*))vt[0x28 / 4])(self, rgba);
    s[0x8C] = 1;
}
