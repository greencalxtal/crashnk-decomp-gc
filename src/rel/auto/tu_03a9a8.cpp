// main_rel unit .text 0x3A9A8-0x3ACBC
// Front end: menu screen object constructor (+0x4/+0x8 are its two music handles).

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

// Reference-counted engine object.
struct Obj {
    void* vt;
    s32 rc;     // 0x04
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

class Allocator {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size); // 0x1C
};

struct Vec {
    f32 x, y, z;
};

struct Params {
    u8 flag;    // 0x00
    f32 v[14];  // 0x04
};

struct Screen {
    void* owner;    // 0x00
    s32 musicLeft;  // 0x04
    s32 musicRight; // 0x08
};

extern "C" {
extern u8* lbl_1_bss_730;
extern void* lbl_1_bss_4F1B0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_40D8[];
extern char lbl_1_data_40E0[];
extern char lbl_1_data_40E4[];
extern char lbl_1_data_40F4[];

Allocator* fn_1_136A10(void* a, s32 b);
void* fn_1_1C6EBC(void* mem, Allocator* alloc);
void fn_1_1C55D0(void* obj);
void* fn_1_1C4D6C(void);
void fn_1_1B1AB0(s32 a, s32 b);
Ref fn_1_10598(void* holder);
char* fn_1_3B5C8(void);
void fn_1_1BBAF8(void* a, Obj* b, char* path);
void fn_1_1CEBEC(void);
void fn_1_1D0E24(void);
void fn_1_1AF858(void);
s32 fn_1_201734(void* arg);
void* fn_1_1A2B38(char* name);
void fn_1_4B730(void* msg, void* str);
void fn_1_46DF4(void);
void fn_1_4894C(s32 a);
void fn_1_20910(void* list, s32 arg);
void fn_1_1C6240(void* obj);
void fn_1_1CFD88(void);
void fn_1_3AE28(void);
void fn_1_1BBC64(void* self, void* fn, s32 arg);
s32 fn_1_206508(f32 a, f32 b, f32 c);
s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
void fn_1_3AC00(Screen* self);
}

extern "C" Screen* fn_1_3A9A8(Screen* self, void* owner) {
    self->owner = owner;
    Allocator* alloc = fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 1);
    if (lbl_1_bss_4F1B0 == 0) {
        void* mem = alloc->alloc(0x90);
        if (mem != 0)
            mem = fn_1_1C6EBC(mem, alloc);
        lbl_1_bss_4F1B0 = mem;
    }
    fn_1_1C55D0(lbl_1_bss_4F1B0);
    void* scene = fn_1_1C4D6C();
    fn_1_1B1AB0(1, 0);
    {
        Ref r = fn_1_10598(lbl_1_bss_4604);
        fn_1_1BBAF8(scene, r.p, fn_1_3B5C8());
    }
    fn_1_1CEBEC();
    fn_1_1D0E24();
    fn_1_1AF858();
    fn_1_1B1AB0(0, 0);
    Params params = {0,
                     {4.0f, 0.06f, 0.15f, 1.5f, 0.1875f, 11.0f, 4.0f, 0.35f, 0.8f, 0.8f, 0.8f,
                      8.0f, 50.0f, 80.0f}};
    fn_1_201734(&params);
    void* str = fn_1_1A2B38(lbl_1_data_40E0);
    fn_1_4B730(lbl_1_data_40D8, str);
    fn_1_46DF4();
    fn_1_4894C(0);
    fn_1_20910(lbl_1_bss_7178, 1);
    fn_1_1C6240(lbl_1_bss_4F1B0);
    fn_1_1CFD88();
    fn_1_1BBC64(scene, (void*)fn_1_3AE28, 0);
    fn_1_206508(10000.0f, 10000.0f, 10000.0f);
    fn_1_3AC00(self);
    return self;
}

extern "C" void fn_1_3AC00(Screen* self) {
    Vec left = {-1.0f, 0.0f, 0.0f};
    self->musicLeft = fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_40E4, &left, 0, 0, 0.0f, 1.0f);
    Vec right = {1.0f, 0.0f, 0.0f};
    self->musicRight = fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_40F4, &right, 0, 0, 0.0f, 1.0f);
}
