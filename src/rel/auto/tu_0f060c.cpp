// main_rel unit .text 0xF060C-0xF0FC8 (HUD): lap/race clock text. The clock
// is ticks at timer+0x10 -> +0xC (ms). Values are seconds as f32; text is
// "M:SS.CC" written through fn_1_13A2DC. Struct fields are raw offsets from the
// HUD element (self): +0xA8 .. +0xB8 hold the last lap times (f32 array),
// +0xAC the current time, +0xBC the last lap count.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define S32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define U32AT(p, off) (*(u32*)((char*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((char*)(p) + (off)))

extern "C" void* lbl_1_bss_12C5C;   // kart list
extern "C" void* lbl_1_bss_28B0;    // race state
extern "C" void* lbl_1_bss_43CDC;   // sound manager
extern "C" void* lbl_1_bss_84C0;    // clock source
extern "C" char lbl_1_data_13D58[];
extern "C" char lbl_1_data_13E20[];
extern "C" char lbl_1_data_13E8C[];
extern "C" char lbl_1_data_13E98[];

extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void fn_1_EA394(const char* value, s32* out);
extern "C" void fn_1_EA3EC(const char* value, f32* out);
extern "C" void fn_1_EA698(const char* value, void* out);
extern "C" void fn_1_ED0E8(void* self, void* vec);
extern "C" void fn_1_ED9DC(void* self, const char* name, const char* value);
extern "C" void fn_1_EDD8C(void* text, void* str);
extern "C" void fn_1_EE140(void* self, void* pair);
extern "C" void* fn_1_F765C(void* a);
extern "C" f32 fn_80147CD8(void* a, void* b);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned long strlen(const char* s);

static u32 clockTicks() {
    return U32AT(*(char**)((char*)lbl_1_bss_84C0 + 0x10), 0xC);
}

// Writes "M:SS.CC" for v seconds (clamped to 5999.991) into buf; returns the
// minutes and stores the seconds in *sec.
static s32 fmtClock(char* buf, f32 v, const char* fmt, s32* sec) {
    if (!(v < 5999.991f)) {
        v = 5999.991f;
    }
    s32 min = (s32)(v / 60.0f);
    f32 minf = (f32)min;
    *sec = (s32)(v - 60.0f * minf);
    fn_1_13A2DC((u8*)buf, 0x32, fmt, min, *sec,
                (s32)(100.0f * (v - (f32)(s32)v)));
    return min;
}

extern "C" void fn_1_F060C(char* self) {
    S32AT(self, 0xA8) = S32AT(self, 0x90);
    S32AT(self, 0xAC) = S32AT(self, 0x94);
}

extern "C" void fn_1_F0620(char* self) {
    char buf[0x40];
    s32 sec;
    f32 t = 0.001f * (f32)clockTicks();
    fmtClock(buf, t, lbl_1_data_13E20, &sec);
    fn_1_EDD8C(self, buf);
    if (U32AT(*(char**)((char*)lbl_1_bss_84C0 + 0x10), 0x40) != 0) {
        f32 rgba[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        char* obj = *(char**)(self + 4);
        void (*fn)(void*, void*) = (void (*)(void*, void*))(*(void**)(obj + 0x28));
        fn(self, rgba);
    } else {
        fn_1_EE140(self, self + 0xA8);
    }
}

extern "C" void fn_1_F07A8(char* self, const char* name, const char* value) {
    fn_1_ED9DC(self, name, value);
    if (strcmp(name, lbl_1_data_13D58 + 0xD8) == 0) {
        fn_1_EA3EC(value, (f32*)(self + 0xA8));
        return;
    }
    if (strcmp(name, lbl_1_data_13D58 + 0xE0) == 0) {
        fn_1_EA698(value, self + 0xAC);
        return;
    }
    if (strcmp(name, lbl_1_data_13D58 + 0xF0) == 0) {
        fn_1_EA698(value, self + 0xB0);
        return;
    }
    if (strcmp(name, lbl_1_data_13D58 + 0x100) == 0) {
        fn_1_EA698(value, self + 0xB4);
        return;
    }
    if (strcmp(name, lbl_1_data_13D58 + 0x110) == 0) {
        fn_1_EA698(value, self + 0xB8);
    }
}

extern "C" void fn_1_F089C(char* self) {
    char buf[0x40];
    char* race = (char*)lbl_1_bss_28B0;
    f32 var;
    s32 sec;
    s32 min;
    s32 pairA[2];
    s32 pairB[2];
    s32 pairC[2];
    u32 oldLen;
    f32 w;
    f32 vec[3];

    var = 0.001f * (f32)clockTicks();
    if (S32AT(race, 0x180) != 4 || S32AT(race, 0x1A4) != 0) {
        f32 remain = (f32)(u32)S32AT(race, 0x1A4) - var;
        var = 0.0f;
        if (remain > 0.0f) {
            var = remain;
        }
        if (var < F32AT(self, 0xA8)) {
            pairA[0] = S32AT(self, 0xB4);
            pairA[1] = S32AT(self, 0xB8);
            fn_1_EE140(self, pairA);
        } else {
            pairB[0] = S32AT(self, 0xAC);
            pairB[1] = S32AT(self, 0xB0);
            fn_1_EE140(self, pairB);
        }
    } else {
        pairC[0] = S32AT(self, 0xAC);
        pairC[1] = S32AT(self, 0xB0);
        fn_1_EE140(self, pairC);
    }

    min = fmtClock(buf, var, lbl_1_data_13D58 + 0xC8, &sec);
    if (self + 0x58 != 0) {
        oldLen = (u32)strlen(self + 0x58);
    } else {
        oldLen = 0;
    }
    if ((u32)strlen(buf) != oldLen) {
        void* p = fn_1_F765C(lbl_1_data_13D58 + 0x11C);
        w = fn_80147CD8(p, buf);
        vec[0] = 0.5f * (640.0f - w);
        vec[1] = F32AT(self, 0x34);
        vec[2] = F32AT(self, 0x38);
        fn_1_ED0E8(self, vec);
    }
    fn_1_EDD8C(self, buf);
    if (min == 0 && sec < 0xA && sec < S32AT(self, 0xBC)) {
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_13D58 + 0x124, 0, 0, 0, 0.0f, 1.0f);
    }
    S32AT(self, 0xBC) = sec;
}

extern "C" void fn_1_F0B70(char* self, const char* name, const char* value) {
    fn_1_ED9DC(self, name, value);
    if (fn_8003D81C((void*)name, lbl_1_data_13E8C) == 0) {
        fn_1_EA394(value, (s32*)(self + 0xA8));
    }
}

extern "C" void fn_1_F0BD0(char* self) {
    char buf[0x40];
    s32 sec;
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        char* obj = *(char**)(kart + 8);
        s32 a8 = S32AT(self, 0xA8);
        s32 laps = S32AT(obj, 0x8C);
        if (laps < a8) {
            fn_1_EDD8C(self, lbl_1_data_13D58 + 0x138);
            return;
        }
        if (laps == a8 || a8 == 0) {
            u32 now = clockTicks();
            F32AT(self, 0xAC) = 0.001f * (f32)(s32)(now - (u32)S32AT(kart, 0x90C));
        }
        fmtClock(buf, F32AT(self, 0xAC), lbl_1_data_13D58 + 0xC8, &sec);
        fn_1_EDD8C(self, buf);
        return;
    }
    fn_1_EDD8C(self, lbl_1_data_13D58 + 0x140);
}

extern "C" void fn_1_F0D74(char* self) {
    F32AT(self, 0xAC) = 0.0f;
}

extern "C" void fn_1_F0D84(char* self) {
    char buf[0x40];
    s32 sec;
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        char* obj = *(char**)(kart + 8);
        s32 laps = S32AT(obj, 0x8C);
        if (laps != S32AT(self, 0xBC)) {
            s32 n = S32AT(self, 0xA8);
            s32 count = 0;
            s32 i;
            F32AT(self, 0xAC) = 0.001f * (f32)S32AT(kart, 0x910);
            for (i = 0; i < n; i++) {
                f32 v = F32AT(self, 0xB0 + 4 * i);
                if (v == 0.0f || v > F32AT(self, 0xAC)) {
                    break;
                }
                count++;
            }
            if (count < n) {
                s32 k;
                for (k = n - 1; k > count; k--) {
                    F32AT(self, 0xB0 + 4 * k) = F32AT(self, 0xB0 + 4 * (k - 1));
                }
                F32AT(self, 0xB0 + 4 * count) = F32AT(self, 0xAC);
                F32AT(self, 0xAC) = F32AT(self, 0xB0 + 4 * (n - 1));
                fmtClock(buf, F32AT(self, 0xAC), lbl_1_data_13E20, &sec);
                fn_1_EDD8C(self, buf);
            }
            S32AT(self, 0xBC) = laps;
        }
    } else {
        fn_1_EDD8C(self, lbl_1_data_13E98);
    }
}

extern "C" void fn_1_F0F9C(char* self) {
    S32AT(self, 0xBC) = 0;
    for (s32 i = 0; i < 3; i++) {
        F32AT(self, 0xB0 + 4 * i) = 0.0f;
    }
}
