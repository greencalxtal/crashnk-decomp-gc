// main_rel unit .text 0x20E3D4-0x20E6E8: configure a new trail from its emitter,
// and attach/detach the emitter's children.
typedef unsigned char u8;
typedef signed int s32;

class Trail {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00A();
    virtual void v00B();
    virtual void v00C();
    virtual void v00D();
    virtual void v00E();
    virtual void v00F();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01A();
    virtual void v01B();
    virtual void v01C();
    virtual void v01D();
    virtual void v01E();
    virtual void v01F();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void* mA4(void*); // 0xA4
    u8 pad4[0x3C - 4];
    s32 f3C;            // 0x3C
    u8 pad40[0x58 - 0x40];
    u8 active;          // 0x58
    u8 pad59[3];
    float f5C;          // 0x5C
    float f60;          // 0x60
    float f64;          // 0x64
    float f68;          // 0x68
    float f6C;          // 0x6C
    s32 f70;            // 0x70
    u8 pad74[8];
    void* f7C;          // 0x7C
    void* f80;          // 0x80
};
struct List {
    u8 pad0[8];
    s32 count;          // 0x08
    u8 padC[4];
    void** items;       // 0x10
};
struct Emitter {
    u8 pad0[0x1C];
    List* list;         // 0x1C
    u8 pad20[4];
    void* name;         // 0x24
    u8 pad28[0x34 - 0x28];
    float f34;          // 0x34
    float f38;          // 0x38
    float f3C;          // 0x3C
    float f40;          // 0x40
    float f44;          // 0x44
    s32 f48;            // 0x48
};
struct Object {
    void* vt;
    unsigned long refs; // 0x04
};

extern "C" {
extern void* lbl_1_bss_5D224[];
extern void* lbl_802408D8[];
extern void* lbl_802420A0[];
extern char lbl_1_data_2EEC4[];
extern float lbl_1_rodata_176C8[], lbl_1_rodata_176CC[];
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* obj);
int fn_8003D81C(void* a, void* b);
void fn_8012DD04(Object* self, void* item);
void fn_80112E94(Object* self, void* item);
void fn_1_1F9964(Trail* t, float (*uv)[2]);
void* fn_1_1F9FBC(Trail* t, s32 n);
void fn_1_20EB48(void* t);
}

static inline void* dynCast(void* obj, void** meta) {
    if (obj != 0 && fn_8005A5AC(obj, meta[0]))
        return obj;
    return 0;
}

struct Ref {
    Object* p;
    Ref(void* q) : p((Object*)q) {
        if (p)
            p->refs++;
    }
    ~Ref() {
        if (p) {
            p->refs--;
            if ((p->refs & 0x7FFFFF) == 0)
                fn_800590E4(p);
        }
    }
};

static inline void addChildren(Emitter* self, Object* group) {
    Ref other(dynCast(group, lbl_802420A0));
    for (s32 i = 0; i < (self->list ? self->list->count : 0); i++)
        fn_8012DD04(other.p, self->list->items[i]);
}

extern "C" void fn_1_20E3D4(Emitter* self, void* obj) {
    Trail* t = (Trail*)dynCast(obj, lbl_1_bss_5D224);
    if (t) {
        t->f5C = self->f34;
        float lo = lbl_1_rodata_176C8[0];
        float hi = lbl_1_rodata_176CC[0];
        t->f60 = self->f38;
        t->f64 = self->f3C;
        t->f68 = self->f40;
        t->f6C = self->f44;
        s32 n = self->f48;
        float uv[4][2];
        uv[0][1] = lo;
        uv[0][0] = lo;
        uv[2][1] = hi;
        uv[2][0] = hi;
        uv[1][1] = lo;
        uv[3][0] = lo;
        uv[3][1] = hi;
        uv[1][0] = hi;
        fn_1_1F9964(t, uv);
        t->f3C = 0;
        t->f70 = n;
        t->f7C = fn_1_1F9FBC(t, t->f70);
        t->f80 = t->mA4(t->f7C);
        t->active = 1;
    }
}

extern "C" void fn_1_X0020E4EC(Emitter* self, void* obj) {
    {
        Ref group(dynCast(obj, lbl_802408D8));
        if (group.p) {
            if (fn_8003D81C(self->name, lbl_1_data_2EEC4) == 0) {
                addChildren(self, group.p);
            } else {
                for (s32 i = 0; i < (self->list ? self->list->count : 0); i++)
                    fn_80112E94(group.p, self->list->items[i]);
            }
        }
    }
    void* t = dynCast(obj, lbl_1_bss_5D224);
    if (t)
        fn_1_20EB48(t);
}
