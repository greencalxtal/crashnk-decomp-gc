// REL unit .text 0x1E41F4..0x1E47DC: name/trigger handling for the
// alpha-interpolator family (rel_1e39e8 self): the fn_8005A8B4 slot-E4
// forward, pair-change detection, the FONT-tagged name setter, list
// clearing on holder swap, the slot-9C fan-out, the name-buffer setter
// and the fn_1_1E459C refresh (mode switch on the +0x44 low bits,
// toggle between the +0x40/+0x44 references, slot DC/54 notify).
// Call arguments were verified against the retail disassembly (the
// m2c draft drops several first arguments). Type and member names
// are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct Obj30 {
    u8 pad00[0xC];
    f32 fC;           // +0x0C
    u8 pad10[0x18 - 0x10];
    s32 f18;          // +0x18
    u8 pad1C[0x28 - 0x1C];
    u32 f28;          // +0x28
    s32 f2C;          // +0x2C
    f32 f30;          // +0x30
};

struct Obj2C {
    u8 pad00[0x40];
    f32 f40;          // +0x40
    u32 f44;          // +0x44
};

struct WithF14 {
    u8 pad00[0x14];
    void* f14;        // +0x14
};

struct Holder3C {
    u8 pad00[0xC];
    Rt* fC;           // +0x0C
};

struct ObjC {
    u8 pad00[0xC];
    s32 fC;           // +0x0C
};

struct Self41 {
    u8 pad00[8];
    void* f8;         // +0x08 (object whose +0x20 is a list)
    f32 fC;           // +0x0C
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    u8 pad18[0x28 - 0x18];
    List* f28;        // +0x28
    Obj2C* f2C;       // +0x2C
    Obj30* f30;       // +0x30
    char* f34;        // +0x34
    s32 f38;          // +0x38
    Holder3C* f3C;    // +0x3C
    Rt* f40;          // +0x40
    Rt* f44;          // +0x44
    s32 f48;          // +0x48
    u32 f4C;          // +0x4C
    u32 f50;          // +0x50
};

struct VtE4 {
    u8 pad000[0xE4];
    void (*slotE4)(void* self, void* arg);    // +0xE4
};

struct VtC4 {
    u8 pad000[0xC4];
    void* (*slotC4)(void* self, void* arg, s32 n); // +0xC4
};

struct VtDC {
    u8 pad000[0x54];
    void (*slot54)(void* self, void* a, s32 b, s32 c, s32 d);  // +0x54
    u8 pad58[0xDC - 0x58];
    void (*slotDC)(void* self, void* a, s32 b, s32 c, s32 d);  // +0xDC
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);    // +0x90
};

struct Vt9C {
    u8 pad000[0x9C];
    void (*slot9C)(void* self, s32 a, void* b);         // +0x9C
};

struct Vt136 {
    u8 pad000[0x1C];
    void* (*slot1C)(void* self, s32 n);       // +0x1C
    u8 pad20[0x2C - 0x20];
    void (*slot2C)(void* self, void* arg);    // +0x2C
};

struct Glob730 {
    u8 pad000[0x54];
    void* f54;        // +0x54
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
void fn_8005BA54(void* list, void* value);
void fn_8005BAB8(void* list, s32 n);
void* fn_1_136A10(void* a, s32 b);
char* fn_1_1E547C(char* a, char* b, s32 c, void* d);
void fn_1_1E4830(void* a, void* b, void* c, s32 d, s32 e, void* f);
s32 fn_80147C6C(void* a, void* b);
f32 fn_80147CD8(void* a, void* b);
int strcmp(const char* a, const char* b);
unsigned long strlen(const char* s);
void* memcpy(void* dst, const void* src, unsigned long n);
extern Glob730* lbl_1_bss_730;
extern char lbl_1_data_29B40[];
extern char lbl_802399F0[];
extern float lbl_801E7FA0;
}

extern "C" void fn_1_1E459C(Self41* arg0);
extern "C" void fn_1_1E44EC(Self41* arg0, char* arg1);

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void clearList(List* list) {
    s32 n = list->count;
    for (int i = 0; i < n; i++)
        releaseRef((Rt*)list->items[i]);
    for (int i = 0; i < list->count; i++)
        list->items[i] = 0;
    list->count = 0;
}

extern "C" void fn_1_1E41F4(Self41* arg0) {
    void* temp = arg0->f34;
    if (temp != 0) {
        void* obj = fn_8005A8B4(arg0);
        ((VtE4*)*(void***)obj)->slotE4(obj, temp);
    }
}

extern "C" void fn_1_1E423C(Self41* arg0, u32* arg1) {
    u32 w0 = arg1[0];
    u32 w1 = arg1[1];
    if (arg0->f4C != w0 || arg0->f50 != w1) {
        arg0->f4C = w0;
        arg0->f50 = w1;
        fn_1_1E459C(arg0);
    }
}

extern "C" void fn_1_1E4284(Self41* arg0, char* arg1, s32 arg2, f32 farg0) {
    Obj30* obj30 = arg0->f30;
    if (obj30 != 0) {
        if (obj30->f28 == 0x464F4E54) {
            obj30->f2C = arg2;
            obj30->f30 = farg0;
            void* sp8;
            char* res = fn_1_1E547C(arg1, lbl_1_data_29B40, 10, &sp8);
            if (res != 0) {
                fn_1_1E44EC(arg0, res);
                void* obj = fn_1_136A10(lbl_1_bss_730->f54, 2);
                ((Vt136*)*(void***)obj)->slot2C(obj, res);
                return;
            }
            fn_1_1E44EC(arg0, arg1);
            return;
        }
        fn_1_1E44EC(arg0, arg1);
    }
}

extern "C" void fn_1_1E4350(Self41* arg0, Rt* arg1) {
    keepRef(arg1);
    releaseRef((Rt*)arg0->f30);
    arg0->f30 = (Obj30*)arg1;
    if (arg1 != 0) {
        clearList(arg0->f28);
        fn_8005BA54(arg0->f28, ((WithF14*)arg1)->f14);
    }
}

extern "C" void fn_1_1E4454(Self41* arg0) {
    Obj30* obj30 = arg0->f30;
    if (obj30 != 0) {
        if (obj30->f28 == 0x464F4E54)
            return;
        ObjC* objc = (ObjC*)arg0->f3C->fC;
        if (objc != 0) {
            s32 n = objc->fC;
            for (int i = 0; i < n; i++) {
                ObjC* o = (ObjC*)arg0->f3C->fC;
                ((Vt9C*)*(void***)o)->slot9C(o, i, (char*)arg0 + 0x18);
            }
        }
    }
}

extern "C" void fn_1_1E44EC(Self41* arg0, char* arg1) {
    if (arg0->f34 == 0 || strcmp(arg0->f34, arg1) != 0) {
        s32 len = (s32)strlen(arg1) + 1;
        if (arg0->f34 == 0 || len != arg0->f38) {
            void* obj = fn_8005A8B4(arg0);
            arg0->f34 = (char*)((VtC4*)*(void***)obj)->slotC4(obj, arg0->f34, len);
        }
        memcpy(arg0->f34, arg1, len);
        arg0->f38 = len;
        fn_1_1E459C(arg0);
    }
}

extern "C" void fn_1_1E459C(Self41* arg0) {
    fn_8005BAB8(*(void**)((char*)arg0->f8 + 0x20), 0);
    Obj30* obj30 = arg0->f30;
    char* str34 = arg0->f34;
    if (obj30 == 0 || str34 == 0)
        return;
    if (*(s8*)str34 == 0)
        return;
    Obj2C* obj2C = arg0->f2C;
    if (obj2C != 0) {
        s32 v;
        switch (obj2C->f44 & 7) {
        case 1:
            v = 0;
            break;
        case 2:
            v = 2;
            break;
        case 4:
            v = 1;
            break;
        }
        obj30->f2C = v;
        obj30->f30 = obj2C->f40;
    }
    arg0->f48 = arg0->f48 ^ 1;
    Rt* cur = arg0->f48 != 0 ? arg0->f44 : arg0->f40;
    s32 idx3 = fn_80147C6C(obj30, str34);
    if ((u32)(idx3 * 3) != *(u32*)((char*)cur + 0xC)) {
        s32 sp8 = obj30->f18 | 4;
        if (*(u32*)((char*)cur + 0xC) != 0) {
            ((VtDC*)*(void***)cur)->slotDC(cur, &sp8, idx3 * 3, 4, 0);
        } else {
            ((VtDC*)*(void***)cur)->slot54(cur, &sp8, idx3 * 3, 4, 0);
        }
    }
    keepRef(cur);
    Holder3C* holder = arg0->f3C;
    releaseRef(holder->fC);
    holder->fC = cur;
    ((Vt90*)*(void***)holder)->slot90(holder, 3, idx3, 0);
    fn_1_1E4830(obj30, cur, str34, (s32)arg0->f4C, (s32)arg0->f50, lbl_802399F0);
    fn_8005B9F8(*(void**)((char*)arg0->f8 + 0x20), holder);
    f32 oldC = obj30->fC;
    arg0->fC = fn_80147CD8(obj30, str34);
    arg0->f10 = oldC;
    arg0->f14 = lbl_801E7FA0;
}
