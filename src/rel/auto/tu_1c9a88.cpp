// main_rel unit .text 0x1C9A88-0x1CA3D4 (GUI / front-end: tornado and flash
// tuning loaded from ui/sfxconfig.csv, plus a small allocator-backed object).
//
// fn_1_1C9A88: resolves a resource path. Appends the ".igb" suffix (set once
//   into lbl_1_bss_4F7D0) when the name has no '.', and returns the pointer
//   at +0xC of the resolved object (or 0 when the path would overflow 0x20).
// fn_1_1C9B70: reads ui/sfxconfig.csv row by row (key, value) and stores each
//   known key into the config blocks; always closes the reader and sets the
//   loaded byte at lbl_1_data_265E4+0.
// fn_1_1CA240: constructor-like setup of an object with three tables
//   (pointer array sized from lbl_1_data_265E4, 0x10-byte records, one 0x18
//   block and a 0xC block).
//
// Names are local placeholders; the field layout follows the retail offsets.

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern u8 lbl_1_bss_4F7D4;            // one-shot init flag for fn_1_1C9A88
extern char* lbl_1_bss_4F7D0;         // suffix pointer (".igb")
extern void* lbl_1_bss_E78;           // global reader factory handle
extern u8 lbl_1_bss_4FD90[];          // flash tuning block (0x24 bytes)
extern u8 lbl_1_bss_4FDB4[];          // 0x14-byte block; +4 and +8 set to 0xFFFF
extern u8 lbl_1_data_26528[];         // config table base; tuning blocks at +0xBC and +0xF0
extern u8 lbl_1_data_265E4[];         // == lbl_1_data_26528 + 0xBC (loaded flag, counts)
extern char lbl_1_data_2651C[];       // ".igb"
extern char lbl_1_data_26524[];       // "."
extern float lbl_80239B10[3];         // default flash colour (DOL)

void* fn_1_8E94(void* p);
void* fn_1_6EE4(void* g, char* name);
void fn_1_179630(void* reader, s32 flags);
u32 fn_1_1796E8(void* r);
s32 fn_1_179734(void* a);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
void* fn_1_1B8D58(u32 size);
void* fn_1_1CB888(void* p);
void* fn_1_1CC468(void* p);
char* strstr(const char* a, const char* b);
unsigned long strlen(const char* s);
char* strcpy(char* d, const char* s);
char* strcat(char* d, const char* s);
int strcmp(const char* a, const char* b);
int sscanf(const char* str, const char* fmt, ...);
}

// Field layouts (offsets from the retail disassembly).
struct CfgA {                 // lbl_1_data_265E4 (+0xBC of the table)
    u8 loaded;                // 0x00 (byte, set to 1 at the end of fn_1_1C9B70)
    u8 pad01[3];
    s32 maxTornados;          // 0x04
    s32 maxTotalTornadoLetters;  // 0x08
    s32 timeTornadoFade;      // 0x0C
    s32 timeTornadoAppear;    // 0x10
    float minTornadoRotationSpeed;  // 0x14
    float maxTornadoRotationSpeed;  // 0x18
    float minTornadoLinearSpeed;    // 0x1C
    float maxTornadoLinearSpeed;    // 0x20
    float tornadoButtonRotationSpeed;  // 0x24
    float tornadoButtonScaleSpeed;     // 0x28
    float lettersFlyAngle;    // 0x2C
    s32 maxFlyingObjects;     // 0x30
};

struct CfgB {                 // lbl_1_data_26528 + 0xF0
    s32 textDanceTimeOut;     // 0x00
    s32 textDanceTimeIn;      // 0x04
    float textDanceScaleMultiplier;  // 0x08
    float textDanceMoveSpeedOut;     // 0x0C
    float textDanceMoveSpeedIn;      // 0x10
};

struct FlashCfg {             // lbl_1_bss_4FD90
    s32 flashTime;            // 0x00
    float flashColor[4];      // 0x04..0x10 (alpha is always the 0.0f constant)
    float flashAlphaSpeed;    // 0x14
};

struct Obj1CA240 {
    void* arg00;      // 0x00 (the first argument)
    s32 f04;          // 0x04
    s32 f08;          // 0x08 (not written here)
    s32 f0C;          // 0x0C
    s32 f10;          // 0x10 (not written here)
    s32 f14;          // 0x14 (not written here)
    void** arr18;     // 0x18: count1C pointers
    s32 count1C;      // 0x1C
    s32 f20;          // 0x20
    void* blk24;      // 0x24
    s32 f28;          // 0x28
    void** arr2C;     // 0x2C: count30 pointers
    s32 count30;      // 0x30
    s32 f34;          // 0x34
    void* blk38;      // 0x38
    void* f3C;        // 0x3C
};

// Vtable call on the reader: the first word is the implementation object, whose
// vtable slot 11 (+0x2C) is the close routine; it is called with (impl, reader).
typedef void (*ReaderCloseFn)(void* impl, void* reader);

static void reader_close(void* reader) {
    void* impl = *(void**)reader;
    void** vt = *(void***)impl;
    ((ReaderCloseFn)vt[11])(impl, reader);
}

static s32 scan_s32(const char* val) {
    s32 v;
    return sscanf(val, "%d", &v) == 1 ? v : 0;
}

static float scan_f32(const char* val) {
    float v;
    return sscanf(val, "%f", &v) == 1 ? v : 0.0f;
}

extern "C" void* fn_1_1C9A88(char* arg) {
    char buf[0x20];
    char* s;
    if (lbl_1_bss_4F7D4 == 0) {
        lbl_1_bss_4F7D4 = 1;
        lbl_1_bss_4F7D0 = lbl_1_data_2651C;
    }
    if (strstr(arg, lbl_1_data_26524) != 0) {
        s = arg;
    } else {
        u32 n = (u32)strlen(lbl_1_bss_4F7D0);
        n += (u32)strlen(arg);
        if (n >= 0x20) {
            return 0;
        }
        strcpy(buf, arg);
        strcat(buf, lbl_1_bss_4F7D0);
        s = buf;
    }
    void* p = fn_1_8E94(s);
    if (p == 0) {
        return 0;
    }
    return *(void**)((u8*)p + 0xC);
}

extern "C" void fn_1_1C9B70() {
    CfgA* a = (CfgA*)(lbl_1_data_26528 + 0xBC);
    CfgB* b = (CfgB*)(lbl_1_data_26528 + 0xF0);
    FlashCfg* f = (FlashCfg*)lbl_1_bss_4FD90;
    void* rd = fn_1_6EE4(lbl_1_bss_E78, (char*)"ui/sfxconfig.csv");
    if (rd == 0) {
        return;
    }
    if (fn_1_1796E8(rd) >= 1 && fn_1_179734(rd) == 2) {
        s32 row;
        for (row = 0; row < (s32)fn_1_1796E8(rd); row++) {
            char key[0x28];
            char val[0x28];
            fn_1_179B38(rd, row, 0, key, 0x28);
            fn_1_179B38(rd, row, 1, val, 0x28);

            if (strcmp(key, "maxTornados") == 0) {
                a->maxTornados = scan_s32(val);
            } else if (strcmp(key, "maxTotalTornadoLetters") == 0) {
                a->maxTotalTornadoLetters = scan_s32(val);
            } else if (strcmp(key, "timeTornadoFade") == 0) {
                a->timeTornadoFade = scan_s32(val);
            } else if (strcmp(key, "timeTornadoAppear") == 0) {
                a->timeTornadoAppear = scan_s32(val);
            } else if (strcmp(key, "minTornadoRotationSpeed") == 0) {
                a->minTornadoRotationSpeed = scan_f32(val);
            } else if (strcmp(key, "maxTornadoRotationSpeed") == 0) {
                a->maxTornadoRotationSpeed = scan_f32(val);
            } else if (strcmp(key, "minTornadoLinearSpeed") == 0) {
                a->minTornadoLinearSpeed = scan_f32(val);
            } else if (strcmp(key, "maxTornadoLinearSpeed") == 0) {
                a->maxTornadoLinearSpeed = scan_f32(val);
            } else if (strcmp(key, "TornadoButtonRotationSpeed") == 0) {
                a->tornadoButtonRotationSpeed = scan_f32(val);
            } else if (strcmp(key, "TornadoButtonScaleSpeed") == 0) {
                a->tornadoButtonScaleSpeed = scan_f32(val);
            } else if (strcmp(key, "lettersFlyAngle") == 0) {
                a->lettersFlyAngle = scan_f32(val);
            } else if (strcmp(key, "maxFlyingObjects") == 0) {
                a->maxFlyingObjects = scan_s32(val);
            } else if (strcmp(key, "textDanceTimeOut") == 0) {
                b->textDanceTimeOut = scan_s32(val);
            } else if (strcmp(key, "textDanceTimeIn") == 0) {
                b->textDanceTimeIn = scan_s32(val);
            } else if (strcmp(key, "textDanceScaleMultiplier") == 0) {
                b->textDanceScaleMultiplier = scan_f32(val);
            } else if (strcmp(key, "textDanceMoveSpeedOut") == 0) {
                b->textDanceMoveSpeedOut = scan_f32(val);
            } else if (strcmp(key, "textDanceMoveSpeedIn") == 0) {
                b->textDanceMoveSpeedIn = scan_f32(val);
            } else if (strcmp(key, "flashTime") == 0) {
                f->flashTime = scan_s32(val);
            } else if (strcmp(key, "flashColor") == 0) {
                // Three floats; on a short parse the DOL default vector is used
                // and the alpha component is always the 0.0f constant.
                float c[3];
                if (sscanf(val, "%f %f %f", &c[0], &c[1], &c[2]) != 3) {
                    c[0] = lbl_80239B10[0];
                    c[1] = lbl_80239B10[1];
                    c[2] = lbl_80239B10[2];
                }
                f->flashColor[0] = c[0];
                f->flashColor[1] = c[1];
                f->flashColor[2] = c[2];
                f->flashColor[3] = 0.0f;
            } else if (strcmp(key, "flashAlphaSpeed") == 0) {
                f->flashAlphaSpeed = scan_f32(val);
            }
        }
    }
    fn_1_179630(rd, -1);
    reader_close(rd);
    a->loaded = 1;
}

extern "C" Obj1CA240* fn_1_1CA240(Obj1CA240* self, void* arg) {
    CfgA* cfg = (CfgA*)lbl_1_data_265E4;
    s32 i;

    self->arg00 = arg;
    self->f04 = 0;
    self->f0C = 0;
    ((s32*)lbl_1_bss_4FDB4)[1] = 0xFFFF;
    ((s32*)lbl_1_bss_4FDB4)[2] = 0xFFFF;
    self->count1C = *(s32*)((u8*)cfg + 4);
    self->f20 = 0;
    self->f34 = 0;
    self->arr18 = (void**)fn_1_1B8D58((u32)self->count1C << 2);
    for (i = 0; i < self->count1C; i++) {
        void* p = fn_1_1B8D58(0x20);
        void* v = 0;
        if (p != 0) {
            v = fn_1_1CB888(p);
        }
        self->arr18[i] = v;
    }
    self->blk24 = fn_1_1B8D58((u32)*(s32*)((u8*)cfg + 8) << 4);
    self->f28 = 0;
    self->count30 = *(s32*)((u8*)cfg + 0x30);
    self->arr2C = (void**)fn_1_1B8D58((u32)self->count30 << 2);
    for (i = 0; i < self->count30; i++) {
        void* p = fn_1_1B8D58(0x10);
        if (p != 0) {
            *(s32*)p = 0;
        }
        self->arr2C[i] = p;
    }
    void* blk = fn_1_1B8D58(0x18);
    if (blk != 0) {
        ((s32*)blk)[0] = 0;
        ((s32*)blk)[1] = 0;
        ((s32*)blk)[2] = 0;
    }
    self->blk38 = blk;
    void* p = fn_1_1B8D58(0xC);
    self->f3C = (p != 0) ? fn_1_1CC468(p) : 0;
    return self;
}
