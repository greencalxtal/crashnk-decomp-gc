// main_rel unit .text 0x115814-0x1158F0
// HUD text that shows "postrace_finish" once the tracked racer has finished.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Text {
    void* mgr;          // vptr at +4
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void setVisible(s32 on);    // 0x2C
    u8 pad8[0x14];
    s32 racerId;        // 0x1C
    u8 pad20[0x88];
    u8 shown;           // 0xA8
    inline void setText(void* str);
};

struct Racer {
    u8 pad0[0x10];
    u32 flags;          // 0x10
};

extern "C" void fn_1_EDEE8(Text* self);
extern "C" Racer* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void fn_1_EDD8C(void* text, void* str);
extern "C" void* lbl_1_bss_12C5C;
extern "C" char lbl_1_data_16D60[];
extern "C" char lbl_1_data_16D6C[];

inline void Text::setText(void* str) { fn_1_EDD8C(this, str); }

extern "C" void fn_1_115814(Text* self) {
    fn_1_EDEE8(self);
    Racer* racer = fn_1_4EDC8(lbl_1_bss_12C5C, self->racerId);
    if (racer && !(racer->flags & 2)) {
        if (!self->shown) {
            void* str = fn_1_9F9C(lbl_1_data_16D60, lbl_1_data_16D6C);
            self->setText(str);
            self->shown = 1;
            self->setVisible(1);
        }
    } else if (racer && self->shown) {
        self->setVisible(0);
        self->shown = 0;
    }
}
