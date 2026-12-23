// main_rel unit .text 0x2B75A0-0x2B760C: tree builder settings by quality level.
struct HkBuildCfg {
    float ratio;    // 0x00
    int extra;      // 0x04
    int maxStack;   // 0x08
    int window;     // 0x0C
    int windowed;   // 0x10
};

extern "C" {
extern const float lbl_1_rodata_1C438;
extern const float lbl_1_rodata_1C43C;
extern const float lbl_1_rodata_1C440;
}

extern "C" void fn_1_2B75A0(HkBuildCfg* self, int level) {
    self->windowed = 5;
    self->window = 5;
    self->ratio = lbl_1_rodata_1C438;
    self->extra = 1000;
    self->maxStack = 10;
    switch (level) {
    case 1:
        self->ratio = lbl_1_rodata_1C43C;
        self->maxStack = 30;
        break;
    case 0:
        self->ratio = lbl_1_rodata_1C440;
        break;
    }
}
