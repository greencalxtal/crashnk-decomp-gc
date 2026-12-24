// main_rel unit .text 0x3F378-0x3F488
// Front end: constructor of a menu screen (scene load, per-frame callback fn_1_3F65C).

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

// Reference-counted engine object.
struct Obj {
    void* vt;
    s32 rc; // 0x04
};

struct Ref {
    Obj* p;
    Ref(Obj* o) : p(o) {}
    ~Ref() {
        if (p) {
            p->rc--;
            if ((p->rc & 0x7FFFFF) == 0)
                fn_800590E4(p);
        }
    }
};

struct Screen {
    void* mgr;  // 0x00
    u8 flag;    // 0x04
    u8 pad[7];
    f32 time;   // 0x0C
};

extern "C" {
extern u8* lbl_1_bss_4604;
extern void* lbl_1_bss_7178;
extern char lbl_1_data_4F94[];
extern const f32 lbl_1_rodata_14350;

void* fn_1_1C4D6C(void);
void fn_1_1B1AB0(s32 a, s32 b);
Ref fn_1_10598(void* holder);
void fn_1_1BBAF8(void* a, Obj* b, char* path);
void fn_1_20910(void* list, s32 arg);
void fn_1_AD22C(void* obj);
void fn_80166B24(void* a, void* b);
void fn_1_3F65C(void);
void fn_1_1BBC64(void* self, void* fn, s32 arg);
}

extern "C" Screen* fn_1_3F378(Screen* self, void* mgr) {
    self->mgr = mgr;
    self->flag = 0;
    self->time = lbl_1_rodata_14350;
    void* scene = fn_1_1C4D6C();
    fn_1_1B1AB0(1, 0);
    fn_1_1BBAF8(scene, fn_1_10598(lbl_1_bss_4604).p, lbl_1_data_4F94);
    fn_1_1B1AB0(0, 0);
    fn_1_20910(lbl_1_bss_7178, 1);
    u8* view = **(u8***)(lbl_1_bss_4604 + 8);
    fn_1_AD22C(*(void**)(lbl_1_bss_4604 + 8));
    fn_80166B24(view, *(void**)(view + 0x2C));
    fn_1_1BBC64(scene, (void*)fn_1_3F65C, 0);
    return self;
}
