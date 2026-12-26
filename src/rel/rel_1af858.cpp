// REL unit .text 0x1AF858..0x1B02CC (GUI subtitle/text cache):
//   fn_1_1AF858: builds the text table (fn_1_13A2DC into a stack name,
//     fn_1_6EE4 on lbl_1_bss_E78), reads timed entries DC..E8 into the
//     data block, creates the +0x590/+0x594 objects and the 32-entry
//     cache at +0x5A4.
//   fn_1_1AFB3C: tears the table handle down (vtable slot 0x2C) and
//     releases the cache array.
//   fn_1_1AFC18: per-line layout: accumulator over fn_1_1798B0 col 6,
//     font lookup, width compare (fn_80147C6C*3 vs cell+0xC), texture
//     rebuild through vtable slots 0x60/0x64/0x74/0x90, mode switch on
//     the col-3 byte ('L'=0x4C -> 0, 'C'=0x43 -> 2, else 1), then the
//     two-source matrix placement (fn_800A70D8/fn_800A6EE0).
//   fn_1_1B011C: advances the timer (500.0f threshold), calls
//     fn_1_1AFC18 when a line boundary is crossed, scrolls the
//     +0x20 matrix of lbl_1_bss_4C618.
//   fn_1_1B028C: resets EC/D8 and lays out.
//
// Call arguments checked per call site against retail asm (m2c dropped
// pass-through registers): fn_1_1796E8(handle); fn_1_F765C(cell from
// fn_1_179A40 col 1); strtoul(cell col 4, 0, 0); fn_8003D81C(cell, src);
// fn_1_1E4830(font, cell->fC, text, v, v, &lbl_802399F0);
// fn_800A70D8(m, v) and fn_800A6EE0(m, v) are two-argument calls.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct Glob730 {
    u8 pad00[0x58];
    void* f58; // 0x58
};

struct Cont {
    u8 pad00[8];
    s32 count;    // 0x08
    u8 pad0C[4];
    void** array; // 0x10
};

struct Obj20 {
    u8 pad00[0x20];
    void* f20; // 0x20
};

struct Obj1C {
    u8 pad00[0x1C];
    Cont* f1C; // 0x1C
};

struct FontObj {
    u8 pad00[0x14];
    Cont* f14; // 0x14
};

struct Font {
    u8 pad00[0x18];
    s32 f18;    // 0x18
    u8 pad1C[0x10];
    s32 f2C;    // 0x2C mode
    f32 f30;    // 0x30
};

struct Data {
    u8 pad00[0xD0];
    void* arrD0[2]; // 0xD0
    f32 fD8;        // 0xD8 timer
    f32 fDC;        // 0xDC
    f32 fE0;        // 0xE0
    f32 fE4;        // 0xE4 rate
    f32 fE8;        // 0xE8
    s32 fEC;        // 0xEC index
    s32 fF0;        // 0xF0 count
    f32 fF4;        // 0xF4 480.0f
    char fmtF8[8];  // 0xF8 format string (sprintf dst arg)
};

struct Cache {
    u8 pad00[0x590];
    RefObj* f590; // 0x590
    void* f594;   // 0x594 handle
    u8 pad598[0xC];
    RefObj* arr[0x20]; // 0x5A4
};

struct Cell {
    u8 pad00[0x0C];
    RefObj* fC; // 0x0C
};

struct Sub {
    u8 pad00[0x10];
    void** f10; // 0x10
};

struct Elem {
    u8 pad00[0x20];
    Sub* f20; // 0x20
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

extern "C" {
extern Glob730* lbl_1_bss_730;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4C618;
extern void* lbl_1_bss_4C61C;
extern u8 lbl_1_bss_4D0F1;
extern char lbl_802399F0;
extern f32 lbl_1_rodata_170B0;
extern f32 lbl_1_rodata_170B4;
extern f32 lbl_1_rodata_170B8;
extern f32 lbl_1_rodata_170BC;
extern f32 lbl_1_rodata_170C0;
extern f32 lbl_1_rodata_170C4;
extern f64 lbl_1_rodata_170C8;
extern Data lbl_1_data_24C70;
extern Cache lbl_1_bss_4C088;
void* memset(void* dst, s32 v, u32 n);
unsigned long strtoul(const char* s, char** end, int base);
void fn_800590E4(void* p);
s32 fn_1_3888(void* a);
void fn_1_13A2DC(char* dst, s32 size, char* fmt, s32 arg);
void* fn_1_6EE4(void* mgr, char* name);
s32 fn_1_1796E8(void* self);
f32 fn_1_1798B0(void* self, s32 row, s32 col);
s32 fn_1_179A40(void* self, s32 row, s32 col);
void* fn_1_179630(void* self, s32 flags);
void* fn_80134B3C(void* a);
void* fn_800F5AD0(void* a);
void* fn_1_F765C(void* a);
void fn_8005B9F8(void* a, void* b);
void fn_80112E94(void* a, void* b);
void* fn_80111DA8(void* a);
void* fn_8009001C(void* a);
void fn_1_1C4D7C(void* a);
s32 fn_80147C6C(void* a, void* b);
f32 fn_80147CD8(void* a, void* b);
void fn_800D84A4(void* buf);
void fn_1_10598(void** out, void* boot);
void fn_1_1E4830(void* self, void* font, const char* text, u32 ca, u32 cb, void* mode);
s32 fn_8003D81C(void* a, void* b);
void fn_800A70D8(void* out, void* s);
void fn_800A6EE0(void* m, void* v);
void fn_1_1AFC18();
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1AF858() {
    Data* d = &lbl_1_data_24C70;
    Cache* c = &lbl_1_bss_4C088;
    d->fF4 = lbl_1_rodata_170B0;
    memset(&c->arr[0], 0, 0x80);
    {
        char namebuf[0x40];
        s32 a = fn_1_3888(lbl_1_bss_730);
        fn_1_13A2DC(namebuf, 0x40, d->fmtF8, a);
        c->f594 = fn_1_6EE4(lbl_1_bss_E78, namebuf);
    }
    d->fF0 = fn_1_1796E8(c->f594) - 3;
    d->fDC = fn_1_1798B0(c->f594, 1, 0);
    d->fE0 = fn_1_1798B0(c->f594, 1, 1);
    d->fE4 = fn_1_1798B0(c->f594, 1, 2);
    d->fE8 = fn_1_1798B0(c->f594, 1, 3);
    lbl_1_bss_4D0F1 = 1;

    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(c->f590);
        c->f590 = (RefObj*)fn_80134B3C(pool);
    }

    for (s32 k = 0; k < 2; k++) {
        RefObj* sp10 = (RefObj*)fn_800F5AD0(lbl_1_bss_730->f58);
        Cont* cont = ((FontObj*)fn_1_F765C(d->arrD0[k]))->f14;
        for (s32 j = 0; j < cont->count; j++) {
            fn_8005B9F8(((Obj20*)sp10)->f20, cont->array[j]);
        }
        fn_80112E94(c->f590, sp10);
        refRelease(sp10);
    }

    for (s32 i = 0; i < 0x20; i++) {
        {
            void* pool = lbl_1_bss_730->f58;
            refRelease(c->arr[i]);
            c->arr[i] = (RefObj*)fn_80134B3C(pool);
        }
        RefObj* spC = (RefObj*)fn_80111DA8(lbl_1_bss_730->f58);
        fn_80112E94(c->arr[i], spC);
        RefObj* sp8 = (RefObj*)fn_8009001C(lbl_1_bss_730->f58);
        fn_8005B9F8(((Obj20*)spC)->f20, sp8);
        refRelease(sp8);
        refRelease(spC);
    }
    lbl_1_bss_4D0F1 = 0;
}

extern "C" void fn_1_1AFB3C() {
    Cache* c = &lbl_1_bss_4C088;
    void* handle = c->f594;
    fn_1_179630(handle, -1);
    ((void (*)(void*, void*))(*(void***)*(void**)handle)[11])(*(void**)handle, handle);
    c->f594 = 0;
    refRelease(c->f590);
    c->f590 = 0;
    for (s32 i = 0; i < 0x20; i++) {
        refRelease(c->arr[i]);
        c->arr[i] = 0;
    }
}

extern "C" void fn_1_1AFC18() {
    Data* d = &lbl_1_data_24C70;
    Cache* c = &lbl_1_bss_4C088;
    s32 limit = 0x20;
    s32 diff = d->fF0 - d->fEC;
    if (diff <= 0x20) {
        limit = diff;
    }
    s32 n590 = 0;
    {
        Cont* cont = ((Obj1C*)c->f590)->f1C;
        if (cont != 0) {
            n590 = cont->count;
        }
    }
    for (s32 i = 0; i < n590; i++) {
        fn_1_1C4D7C(((Obj1C*)c->f590)->f1C->array[i]);
    }

    f32 acc = lbl_1_rodata_170B4;
    for (s32 idx = 0; idx < limit; idx++) {
        s32 row = idx + (d->fEC + 3);
        if (idx > 0) {
            acc += fn_1_1798B0(c->f594, row, 6);
        }
        RefObj* arrObj = c->arr[idx];
        Cell* cell = (Cell*)*(void**)(((Sub*)((Elem*)*(((Obj1C*)arrObj)->f1C->array))->f20)->f10);
        Font* font = (Font*)fn_1_F765C((void*)(s32)fn_1_179A40(c->f594, row, 1));
        s32 text = fn_1_179A40(c->f594, row, 0);
        s32 cell4 = fn_1_179A40(c->f594, row, 4);
        u32 colr = (u32)strtoul((const char*)cell4, 0, 0);
        s32 width = fn_80147C6C(font, (void*)text);
        if ((cell->fC == 0) || ((u32)(width * 3) != *(u32*)((char*)cell->fC + 0xC))) {
            {
                u32 spC = (u32)font->f18;
                spC = spC | 4;
                RefObj* obj18 = cell->fC;
                if (obj18 != 0) {
                    u32 buf[7]; // fn_800D84A4 clears 7 words
                    fn_800D84A4(buf);
                    buf[0] = 0;
                    buf[1] = 0;
                    buf[2] = 0;
                    buf[3] = 0;
                    ((void (*)(void*, void*, s32))(*(void***)obj18)[24])(obj18, buf, 1);
                    ((void (*)(void*, void*, s32))(*(void***)obj18)[25])(obj18, buf, 2);
                }
                refRelease(cell->fC);
                cell->fC = 0;
                RefObj* sp8 = 0;
                fn_1_10598((void**)&sp8, lbl_1_bss_4604);
                s32 r7 = ((s32 (*)(void*))(*(void***)sp8)[35])(sp8);
                ((void (*)(void*, u32*, s32, s32, s32))(*(void***)cell)[29])(cell, &spC, width * 3, 4, r7);
                refRelease(sp8);
            }
        }
        ((void (*)(void*, s32, s32, s32))(*(void***)cell)[36])(cell, 3, width, 0);
        s32 mode;
        {
            s8 b = *(s8*)fn_1_179A40(c->f594, row, 3);
            if (b == 0x4C) {
                mode = 0;
            } else if (b == 0x43) {
                mode = 2;
            } else {
                mode = 1;
            }
        }
        f32 f28v;
        f32 f27v;
        if (mode == 0) {
            f28v = d->fDC;
            f27v = lbl_1_rodata_170B4;
        } else if (mode == 2) {
            f27v = lbl_1_rodata_170B8;
            f28v = f27v * (d->fDC + d->fE0);
        } else {
            f28v = d->fE0;
            f27v = lbl_1_rodata_170BC;
        }
        font->f2C = mode;
        f32 f30v = fn_1_1798B0(c->f594, row, 2);
        font->f30 = f30v;
        f32 f31v = fn_80147CD8(font, (void*)text);
        fn_1_1E4830(font, cell->fC, (const char*)text, colr, colr, &lbl_802399F0);

        for (s32 k = 0; k < 2; k++) {
            void* src = d->arrD0[k];
            s32 cell1 = fn_1_179A40(c->f594, row, 1);
            if (fn_8003D81C((void*)cell1, src) == 0) {
                void* obj18 = ((Obj1C*)c->f590)->f1C->array[k];
                Vec3 v;
                v.x = f30v;
                v.y = f30v;
                v.z = f30v;
                fn_800A70D8((char*)arrObj + 0x20, &v);
                f32 t = f28v + fn_1_1798B0(c->f594, row, 5);
                f32 f27f30 = f27v * f30v;
                f32 f3v = f30v - lbl_1_rodata_170BC;
                Vec3 v2;
                v2.x = f3v * (f31v * f27f30) + t;
                v2.y = acc;
                v2.z = lbl_1_rodata_170B4;
                fn_800A6EE0((char*)arrObj + 0x20, &v2);
                fn_80112E94(obj18, arrObj);
                break;
            }
        }
    }
}

extern "C" void fn_1_1B011C(void* arg0) {
    Data* d = &lbl_1_data_24C70;
    s32 delta = *(s32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 8);
    f32 step = (f32)(((f64)(u32)delta - lbl_1_rodata_170C8) * lbl_1_rodata_170C0);
    d->fD8 = d->fE4 * step + d->fD8;

    u8 done = 0;
    while (d->fD8 >= lbl_1_rodata_170C4) {
        done = 1;
        d->fEC = d->fEC + 1;
        if (d->fEC >= d->fF0) {
            d->fEC = 0;
            d->fD8 = -d->fE8;
            break;
        }
        d->fD8 = d->fD8 - fn_1_1798B0(lbl_1_bss_4C61C, d->fEC + 3, 6);
    }
    if (done != 0) {
        fn_1_1AFC18();
    }
    Vec3 v;
    v.x = lbl_1_rodata_170B4;
    v.y = d->fF4 - d->fD8;
    v.z = lbl_1_rodata_170B4;
    fn_800A6EE0((char*)lbl_1_bss_4C618 + 0x20, &v);
    fn_80112E94(arg0, lbl_1_bss_4C618);
}

extern "C" s32 fn_1_1B028C() {
    Data* d = &lbl_1_data_24C70;
    d->fEC = 0;
    d->fD8 = -d->fE8;
    fn_1_1AFC18();
    return 0;
}
