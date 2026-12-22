// REL unit .text 0x14B30..0x150D4: the camera parameter table. Ten modes of
// eight parameter blocks each, plus one shared block, all built from the pool
// (vtable slot 0x1C = allocate(size)).
// Names are local placeholders: only offsets and call targets are verified.

typedef signed int s32;
typedef signed short s16;
typedef float f32;

struct Pool {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(int size);  // 0x1C
};

// Every block is polymorphic with its vtable pointer at +4.
struct BlockHead {
    Pool* pool;  // 0x00
};
struct Block : BlockHead {
    virtual void v08();
    virtual void destroy();  // 0x0C
};

struct Table {
    Block* entry[10][8];  // 0x000
    Block* shared;        // 0x140
    Pool* pool;           // 0x144
};

struct Params {
    Pool* pool;  // 0x00
    void* vtbl;  // 0x04
    f32 value;   // 0x08
};
struct Small {
    Pool* pool;  // 0x00
    void* vtbl;  // 0x04
};

struct Names {
    char chase[0x14], chaseFar[0x18], reverse[0x1C], reverseFar[0x20];
    char chase2p[0x18], chaseFar2p[0x1C], reverse2p[0x20], reverseFar2p[0x20];
    char autocam[0x14], staticcam[0x18], allModesFmt[0x18], allModes[0x14];
};

extern "C" {
extern void* lbl_1_data_2270[];
extern void* lbl_1_data_2408[];
extern void* lbl_1_data_2688[];
extern struct Names lbl_1_data_2280;  // camera CSV names
extern const f32 lbl_1_rodata_13E10;  // 1.0f
extern void* lbl_1_bss_28B0;

void fn_80006E00(void* p);
void* fn_1_15594(void* mem, Pool* pool, char* name);
void* fn_1_1BAFC(void* mem, Pool* pool, char* name);
void* fn_1_1C4E8(void* mem, Pool* pool, char* name);
void* fn_1_1CDBC(void* mem, Pool* pool, int arg);
void* fn_1_1D388(void* mem, Pool* pool);
void* fn_1_1DF64(void* mem, Pool* pool);
void* fn_1_1E670(void* mem, Pool* pool);
void* fn_1_1EEC0(void* mem, Pool* pool);
void* fn_1_14870(void* mem, Pool* pool, char* name, char* levelName);
char* fn_1_AE5EC(void* level);
int fn_1_13A2DC(char* dst, int size, const char* fmt, ...);
}

extern "C" void fn_1_14B30(Table* self, Pool* pool) {
    self->pool = pool;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 8; j++) {
            self->entry[i][j] = 0;
        }
    }
    self->shared = 0;
}

extern "C" Table* fn_1_14B78(Table* self, s16 flags) {
    if (self != 0) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 8; j++) {
                if (self->entry[i][j] != 0) {
                    self->entry[i][j]->destroy();
                    self->entry[i][j] = 0;
                }
            }
        }
        if (self->shared != 0) {
            self->shared->destroy();
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

#define MAKE(dst, size, call)        \
    {                                \
        Pool* p = self->pool;        \
        void* m = p->alloc(size);    \
        if (m != 0) m = call;        \
        dst = (Block*)m;             \
    }

extern "C" void fn_1_14C38(Table* self) {
    char buf[0x100];
    Names* names = &lbl_1_data_2280;
    {
        Pool* p = self->pool;
        Params* m = (Params*)p->alloc(0xC);
        if (m != 0) {
            m->pool = p;
            m->vtbl = lbl_1_data_2270;
            m->vtbl = lbl_1_data_2408;
        }
        self->entry[0][0] = (Block*)m;
    }
    ((Params*)self->entry[0][0])->value = lbl_1_rodata_13E10;

    MAKE(self->entry[1][0], 0x218, fn_1_15594(m, p, names->chase))
    MAKE(self->entry[1][1], 0x218, fn_1_15594(m, p, names->chaseFar))
    MAKE(self->entry[1][2], 0x218, fn_1_15594(m, p, names->reverse))
    MAKE(self->entry[1][3], 0x218, fn_1_15594(m, p, names->reverseFar))
    MAKE(self->entry[1][4], 0x218, fn_1_15594(m, p, names->chase2p))
    MAKE(self->entry[1][5], 0x218, fn_1_15594(m, p, names->chaseFar2p))
    MAKE(self->entry[1][6], 0x218, fn_1_15594(m, p, names->reverse2p))
    MAKE(self->entry[1][7], 0x218, fn_1_15594(m, p, names->reverseFar2p))
    MAKE(self->entry[2][0], 0x38, fn_1_1BAFC(m, p, names->autocam))
    MAKE(self->entry[3][0], 0x10, fn_1_1C4E8(m, p, names->staticcam))
    MAKE(self->entry[4][0], 0xC, fn_1_1CDBC(m, p, 0))
    MAKE(self->entry[5][0], 0x2C, fn_1_1D388(m, p))
    MAKE(self->entry[6][0], 0x28, fn_1_1DF64(m, p))
    MAKE(self->entry[7][0], 0x2C, fn_1_1E670(m, p))
    MAKE(self->entry[8][0], 0x38, fn_1_1EEC0(m, p))
    {
        Pool* p = self->pool;
        Small* m = (Small*)p->alloc(8);
        if (m != 0) {
            m->pool = p;
            m->vtbl = lbl_1_data_2270;
            m->vtbl = lbl_1_data_2688;
        }
        self->entry[9][0] = (Block*)m;
    }

    fn_1_13A2DC(buf, 0x100, names->allModesFmt,
                fn_1_AE5EC(*(void**)((char*)lbl_1_bss_28B0 + 0x17C)));
    MAKE(self->shared, 0x1C, fn_1_14870(m, p, names->allModes, buf))
}

extern "C" Block* fn_1_150A8(Table* self, int mode, int index) {
    if (self->entry[mode][index] != 0) {
        return self->entry[mode][index];
    }
    if (self->entry[mode][0] != 0) {
        return self->entry[mode][0];
    }
    return 0;
}
