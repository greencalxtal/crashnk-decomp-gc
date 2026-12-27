// main_rel unit .text 0x3B6C8-0x3B9B0
// Front end: constructor of the 0x67C-byte menu manager (singleton lbl_1_bss_C50C).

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
    Ref(Obj* o) : p(o) {
        if (p)
            p->rc++;
    }
    Ref(const Ref& o) : p(o.p) {
        if (p)
            p->rc++;
    }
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

struct Holder {
    Obj* obj;       // 0x00
    void* target;   // 0x04
};

struct Manager {
    Allocator* alloc;   // 0x000
    void* list;         // 0x004
    u8 f8;              // 0x008
    u8 pad9[0x62C - 9];
    s32 f62C;           // 0x62C
    u8 f630;            // 0x630
    u8 pad631[0x670 - 0x631];
    s32 f670;           // 0x670
    u8 f674;            // 0x674
    u8 f675;            // 0x675
    u8 pad676[2];
    s32 f678;           // 0x678
};

// fn_1_10598 returns an already counted reference.
struct Taken {
    Obj* p;
    Taken(Obj* o) : p(o) {}
    ~Taken() {
        if (p) {
            p->rc--;
            if ((p->rc & 0x7FFFFF) == 0)
                fn_800590E4(p);
        }
    }
};

extern "C" {
extern u8* lbl_1_bss_28B0;
extern void* lbl_1_bss_4604;
extern Holder* lbl_1_bss_4C070;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_7178;
extern u8* lbl_1_bss_950;
extern char lbl_1_data_4248[];

void* fn_1_1C4D6C(void);
void fn_1_1B1AB0(s32 a, s32 b);
void fn_1_10598(Taken* out, void* holder);
void* fn_1_3EFB8(void);
void fn_1_1BBAF8(void* a, Obj* b, void* path);
void fn_1_1D32B4(void);
void fn_1_1D477C(void* obj);
void* fn_1_21D30(void* mem);
void fn_1_4894C(s32 a);
void* fn_1_208DC(void* list, s32 i);
void fn_1_21DB8(void* list, void* item);
void fn_1_1BFC38(void* a, Ref* ref);
void* fn_1_1A2B38(char* name);
void fn_1_4B730(void* msg, void* str);
void fn_1_3D070(Manager* self, s32 a, s32 b);
void fn_1_4B8D4(void* msg, s32 a);
void fn_1_3D2A0(void* obj);
void fn_1_3EC18(void);
}

static inline s32 config(s32 off) {
    return *(s32*)(lbl_1_bss_28B0 + off);
}

extern "C" Manager* fn_1_3B6C8(Manager* self, Allocator* alloc) {
    self->alloc = alloc;
    self->list = 0;
    self->f8 = 1;
    self->f674 = 0;
    self->f675 = 0;
    self->f678 = -1;
    void* scene = fn_1_1C4D6C();
    fn_1_1B1AB0(1, 0);
    {
        Taken r(0);
        fn_1_10598(&r, lbl_1_bss_4604);
        fn_1_1BBAF8(scene, r.p, fn_1_3EFB8());
    }
    if (config(0x180) == 0 && config(0x184) == 0)
        fn_1_1D32B4();
    fn_1_1D477C(lbl_1_bss_53058);
    fn_1_1B1AB0(0, 0);
    void* list = alloc->alloc(0x2C);
    if (list != 0)
        list = fn_1_21D30(list);
    self->list = list;
    fn_1_4894C(1);
    void* source = lbl_1_bss_7178;
    for (s32 i = 0; i < 4; i++) {
        if (fn_1_208DC(source, i) != 0)
            fn_1_21DB8(self->list, fn_1_208DC(source, i));
    }
    self->f670 = 0;
    {
        Ref ref(lbl_1_bss_4C070->obj);
        fn_1_1BFC38(lbl_1_bss_4C070->target, &ref);
    }
    void* str = fn_1_1A2B38(lbl_1_data_4248 + 0x5E0);
    fn_1_4B730(lbl_1_data_4248 + 0x5D8, str);
    fn_1_3D070(self, config(0x180), config(0x184));
    if (lbl_1_bss_950[0x369] != 0) {
        if (lbl_1_bss_28B0[0x80] != 0) {
            fn_1_4B8D4(lbl_1_data_4248 + 0x5EC, 1);
            u8 four = 1;
            if (config(0xA0) != 4 && config(0x180) != 4)
                four = 0;
            fn_1_4B8D4(lbl_1_data_4248 + 0x5FC, four != 0);
        } else {
            fn_1_4B8D4(lbl_1_data_4248 + 0x5EC, 2);
        }
    } else {
        fn_1_4B8D4(lbl_1_data_4248 + 0x5EC, 0);
    }
    self->f62C = 0;
    fn_1_3D2A0(self);
    fn_1_3EC18();
    self->f630 = 0;
    return self;
}
