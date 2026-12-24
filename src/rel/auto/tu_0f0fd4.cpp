// main_rel unit .text 0xF0FD4-0xF1A78 (HUD): lap counter, timers, best-lap
// text and the HUD element vtable users. Struct fields are raw offsets from the
// HUD element (self); self+4 is its vtable (slot 0x2C = set state, 0x24 = dtor
// step, 0xC = set text, 0x10 = attach).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define S32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define U32AT(p, off) (*(u32*)((char*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((char*)(p) + (off)))

extern "C" void* lbl_1_bss_12C5C;   // kart list
extern "C" void* lbl_1_bss_28B0;    // race state
extern "C" void* lbl_1_bss_3AEC0;   // HUD manager
extern "C" void* lbl_1_bss_43CDC;   // sound manager
extern "C" void* lbl_1_bss_84C0;    // clock source
extern "C" u32 lbl_1_bss_1E6F0;
extern "C" u8 lbl_1_data_13E18[];   // per-kart flag bytes
extern "C" char lbl_1_data_13D58[];
extern "C" char lbl_1_data_13EA4[];
extern "C" char lbl_1_data_13EB0[];
extern "C" char lbl_1_data_13EB8[];
extern "C" char lbl_1_data_13EC4[];
extern "C" char lbl_1_data_13EC8[];
extern "C" char lbl_1_data_14110[];

extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" s32 fn_1_1031B8(void* mgr, const char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
extern "C" void fn_1_102F58(void* mgr);
extern "C" void fn_1_102FB0(void* mgr, void* base, s32 v);
extern "C" s32 fn_1_103380(void* mgr, s32 a, s32 b);
extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_4EDD8(void* list, s32 idx);
extern "C" s32 fn_1_612E0(void* self);
extern "C" s32 fn_1_7D448(u32 v);
extern "C" s32 fn_1_7D450(u32 v, s32 idx);
extern "C" s32 fn_1_7D460(u32 v);
extern "C" void fn_1_EA394(const char* value, s32* out);
extern "C" void fn_1_EA3EC(const char* value, f32* out);
extern "C" void* fn_1_EA754(void* self, void* mgr);
extern "C" void fn_1_ED4FC(void* self, void* mgr);
extern "C" void fn_1_ED74C(void* self, s32 flag);
extern "C" void fn_1_ED9DC(void* self, const char* name, const char* value);
extern "C" void fn_1_EDD8C(void* text, void* str);
extern "C" void fn_80006E00(void* p);
extern "C" s32 fn_8003D81C(void* a, void* b);

// Vtable helpers: obj->vt (obj+4) holds the slot at off.
static void* vslot(void* obj, s32 off) {
    return *(void**)(*(char**)((char*)obj + 4) + off);
}

static void vcall1(void* obj, s32 off, s32 arg) {
    ((void (*)(void*, s32))vslot(obj, off))(obj, arg);
}

static void vcall3(void* obj, s32 off, const void* a, const void* b) {
    ((void (*)(void*, const void*, const void*))vslot(obj, off))(obj, a, b);
}

extern "C" void fn_1_F0FD4(char* self) {
    char buf[0x40];
    s32 n = 0;
    s32 total = S32AT(lbl_1_bss_28B0, 0x178);
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        char* obj = *(char**)(kart + 8);
        n = total;
        if (S32AT(obj, 0x8C) < total) {
            n = S32AT(obj, 0x8C);
        }
        s32 a8 = S32AT(self, 0xA8);
        if (a8 != 0 && n == a8 + 1) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_13EA4, 0, 0, 0, 0.0f, 1.0f);
        }
        S32AT(self, 0xA8) = n;
    }
    fn_1_13A2DC((u8*)buf, 0x32, lbl_1_data_13EB0, n, total);
    fn_1_EDD8C(self, buf);
}

extern "C" void fn_1_F10D0(char* self) {
    char buf[0x40];
    u32 v = lbl_1_bss_1E6F0;
    if (v != 0) {
        s32 sec = fn_1_7D448(v);
        fn_1_13A2DC((u8*)buf, 0x32, lbl_1_data_13EB8, fn_1_7D460(v), sec);
        fn_1_EDD8C(self, buf);
    }
}

extern "C" void fn_1_F1150(char* self) {
    char buf[0x40];
    if (lbl_1_bss_1E6F0 != 0) {
        fn_1_13A2DC((u8*)buf, 0x32, lbl_1_data_13EC4,
                    fn_1_7D450(lbl_1_bss_1E6F0, S32AT(self, 0xA8)));
        fn_1_EDD8C(self, buf);
    }
}

extern "C" void fn_1_F11BC(char* self, const char* name, const char* value) {
    fn_1_ED9DC(self, name, value);
    if (fn_8003D81C((void*)name, lbl_1_data_13EC8) == 0) {
        fn_1_EA394(value, (s32*)(self + 0xA8));
    }
}

extern "C" void fn_1_F121C(char* self) {
    S32AT(self, 0xAC) = S32AT(self, 0xA8);
    vcall1(self, 0x2C, 0);
}

extern "C" void fn_1_F1254(char* self) {
    if (S32AT(self, 0xAC) != 0) {
        char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
        s32 total = S32AT(lbl_1_bss_28B0, 0x178);
        if (total != 1 && kart != 0 && total == S32AT(*(char**)(kart + 8), 0x8C)) {
            s32 step = S32AT(*(char**)((char*)lbl_1_bss_84C0 + 4), 8);
            if (step != 0) {
                if (S32AT(self, 0xAC) == S32AT(self, 0xA8)) {
                    fn_1_102F58(lbl_1_bss_43CDC);
                }
                vcall1(self, 0x2C, 1);
                lbl_1_data_13E18[S32AT(self, 0x1C)] = 1;
                S32AT(self, 0xAC) = S32AT(self, 0xAC) - step;
                if (S32AT(self, 0xAC) <= 0) {
                    S32AT(self, 0xAC) = 0;
                    vcall1(self, 0x2C, 0);
                    lbl_1_data_13E18[S32AT(self, 0x1C)] = 0;
                    fn_1_102FB0(lbl_1_bss_43CDC, lbl_1_data_13E18, 0);
                }
            } else {
                vcall1(self, 0x2C, 0);
                lbl_1_data_13E18[S32AT(self, 0x1C)] = 0;
            }
        }
    }
}

extern "C" void fn_1_F13C8(char* self, const char* name, const char* value) {
    fn_1_ED9DC(self, name, value);
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x17C) == 0) {
        fn_1_EA3EC(value, (f32*)(self + 0xAC));
    }
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x190) == 0) {
        fn_1_EA3EC(value, (f32*)(self + 0xB0));
    }
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x19C) == 0) {
        fn_1_EA3EC(value, (f32*)(self + 0xB8));
    }
}

extern "C" void fn_1_F146C(char* self) {
    F32AT(self, 0xB4) = 0.0f;
    F32AT(self, 0xBC) = 0.0f;
    lbl_1_data_13E18[S32AT(self, 0x1C)] = 0;
    vcall1(self, 0x2C, 0);
}

extern "C" void fn_1_F14C0(char* self) {
    char* r30 = (char*)fn_1_4EDD8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    f32 dt = 0.001f * (f32)U32AT(*(char**)((char*)lbl_1_bss_84C0 + 4), 8);
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        char* obj = *(char**)(kart + 8);
        if (*(u8*)(obj + 0x34) != 0 || *(u8*)(obj + 0x35) != 0) {
            *(u8*)(self + 0xA8) = 0;
            vcall1(self, 0x2C, 0);
            return;
        }
    }
    if (lbl_1_data_13E18[S32AT(self, 0x1C)] != 0) {
        *(u8*)(self + 0xA8) = 0;
        vcall1(self, 0x2C, 0);
        return;
    }
    if (*(u8*)(self + 0xA8) != 0) {
        if (*(u8*)(r30 + 0x10) != 0) {
            F32AT(self, 0xB4) = F32AT(self, 0xB0);
        }
        if (F32AT(self, 0xB8) > 0.0f) {
            F32AT(self, 0xBC) = F32AT(self, 0xBC) - dt;
            if (F32AT(self, 0xBC) < 0.0f) {
                F32AT(self, 0xBC) = 2.0f * F32AT(self, 0xB8);
            }
            if (F32AT(self, 0xBC) > F32AT(self, 0xB8)) {
                vcall1(self, 0x2C, 1);
            } else {
                vcall1(self, 0x2C, 0);
            }
        }
        F32AT(self, 0xB4) = F32AT(self, 0xB4) - dt;
        if (F32AT(self, 0xB4) < 0.0f) {
            *(u8*)(self + 0xA8) = 0;
            vcall1(self, 0x2C, 0);
        }
    } else {
        if (*(u8*)(r30 + 0x10) == 0) {
            F32AT(self, 0xB4) = F32AT(self, 0xAC);
        }
        F32AT(self, 0xB4) = F32AT(self, 0xB4) - dt;
        if (F32AT(self, 0xB4) < 0.0f) {
            *(u8*)(self + 0xA8) = 1;
            F32AT(self, 0xBC) = 2.0f * F32AT(self, 0xB8);
            vcall1(self, 0x2C, 1);
            if (kart != 0) {
                fn_1_103380(lbl_1_bss_43CDC, fn_1_612E0(kart), 0x23);
            }
        }
    }
}

extern "C" void fn_1_F1764(char* self) {
    vcall1(self, 0x2C, 0);
}

extern "C" void* fn_1_F1794(char* self, void* arg1) {
    fn_1_ED4FC(self, arg1);
    *(void**)(self + 4) = (void*)lbl_1_data_14110;
    void* vp = *(void**)arg1;
    void* r = ((void* (*)(void*, s32))(*(void**)((char*)vp + 0x1C)))(arg1, 0xE4);
    if (r != 0) {
        r = fn_1_EA754(r, arg1);
    }
    *(void**)(self + 0xA8) = r;
    ((void (*)(void*, void*))vslot(r, 0x10))(r, lbl_1_bss_3AEC0);
    vcall1(*(void**)(self + 0xA8), 0x2C, 0);
    return self;
}

extern "C" void* fn_1_F1844(char* self, s16 arg1) {
    if (self != 0) {
        *(void**)(self + 4) = (void*)lbl_1_data_14110;
        void* obj = *(void**)(self + 0xA8);
        ((void (*)(void*))vslot(obj, 0x24))(obj);
        fn_1_ED74C(self, 0);
        if (arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_F18BC(char* self, const char* name, const char* value) {
    char buf[0x40];
    void* obj = *(void**)(self + 0xA8);
    fn_1_ED9DC(self, name, value);
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x1A8) == 0) {
        f32 f3 = F32AT(self, 0x30);
        fn_1_13A2DC((u8*)buf, 0x10, lbl_1_data_13D58 + 0x1AC,
                    f3 - 5.0f, 15.0f + F32AT(self, 0x34));
        vcall3(obj, 0xC, lbl_1_data_13D58 + 0x1A8, buf);
        return;
    }
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x1B8) == 0 ||
        fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x1C0) == 0) {
        vcall3(obj, 0xC, name, value);
        return;
    }
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x1C8) == 0) {
        vcall3(obj, 0xC, lbl_1_data_13D58 + 0x1A8, value);
        return;
    }
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x1D0) == 0) {
        vcall3(obj, 0xC, lbl_1_data_13D58 + 0x1DC, value);
        vcall1(obj, 0x2C, 1);
        return;
    }
    if (fn_8003D81C((void*)name, lbl_1_data_13D58 + 0x1E4) == 0) {
        vcall3(obj, 0xC, lbl_1_data_13D58 + 0x1E4, value);
        vcall1(obj, 0x2C, 1);
    }
}
