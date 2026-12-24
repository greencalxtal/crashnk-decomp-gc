// REL unit .text 0x114118..0x11438C: per-player HUD text elements that
// refresh their string when the player's value changes.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U16(p, off) (*(u16*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

// widgets keep their vtable at +4
struct Widget {
    s32 ref;
    virtual void v08();
    virtual void parse(const char* name, const char* value);  // 0x0C
    virtual void attach(void* arg);                           // 0x10
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setText(void* text);                         // 0x28
    virtual void show(s32 on);                                // 0x2C
};

struct HudElem;

extern "C" {
void* fn_1_39360(void* a, u32 i);
void* fn_1_4EDC8(void* list, s32 idx);
void* fn_1_E81C0(void* mgr, s32 idx);
void* fn_1_E82DC(void* mgr, s32 team, s32 id);
s32 fn_1_E8AB0(void* mgr, s32 id);
void fn_1_EF790(HudElem* self, void* text);
extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_B834;
}

extern "C" void fn_1_114118(void* self) {
    void* o = fn_1_4EDC8(lbl_1_bss_12C5C, S32(self, 0x1C));
    if (o) {
        s32 v = fn_1_E8AB0(lbl_1_bss_3AEC0, U16(PTR(o, 8), 8));
        ((Widget*)self)->show(v);
    }
}

extern "C" void fn_1_11418C(void* self) {
    if (U32(self, 0x84) == 0) {
        void* o = fn_1_4EDC8(lbl_1_bss_12C5C, S32(self, 0x1C));
        if (o)
            fn_1_EF790((HudElem*)self, fn_1_E81C0(lbl_1_bss_3AEC0, U8(o, 0xC) - 1));
    }
}

extern "C" void fn_1_114200(void* self) {
    void* m = lbl_1_bss_B834;
    if (S32(self, 0x1C) >= S32(m, 0xF0)) {
        ((Widget*)self)->show(0);
        return;
    }
    s32* e = (s32*)fn_1_39360(m, S32(self, 0x1C));
    if (e[0] != S32(self, 0x8C)) {
        fn_1_EF790((HudElem*)self, fn_1_E81C0(lbl_1_bss_3AEC0, e[0] - 1));
        S32(self, 0x8C) = e[0];
        ((Widget*)self)->show(1);
    }
}

extern "C" void fn_1_1142C0(void* self) {
    void* m = lbl_1_bss_B834;
    if (S32(self, 0x1C) >= S32(m, 0xF0)) {
        ((Widget*)self)->show(0);
        return;
    }
    s32* e = (s32*)fn_1_39360(m, S32(self, 0x1C));
    if (e[1] != S32(self, 0x8C)) {
        ((Widget*)self)->setText(fn_1_E82DC(lbl_1_bss_3AEC0, e[1], -1));
        S32(self, 0x8C) = e[1];
        ((Widget*)self)->show(1);
    }
}
