// Only .text 0x253A20..0x253CB4; the neighbours live in other units.
// REL unit .text 0x2531E4..0x253FE0: fn_1_2531E4
// slot-12 first-match search; fn_1_253268 name find
// via fn_1_239428; fn_1_2532EC subspace parser
// (fn_1_252930 token reads, fn_1_25585C/255EA8/
// 2559BC/255FD4/255C2C/2557A8 field reads, factory
// singletons at lbl_1_bss_66898, resolver/action/
// collection dispatch loop, fn_1_2AA8A4 finish);
// fn_1_253A20 singleton cleanup; fn_1_253AD0
// deleting dtor; fn_1_253CB4 ctor; fn_1_253D54
// vector assign-from-range (fprintf+abort throw).

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_19810[];
extern char lbl_1_rodata_19818[];
extern char lbl_1_rodata_19824[];
extern char lbl_1_rodata_19834[];
extern char lbl_1_rodata_19854[];
extern char lbl_1_rodata_19870[];
extern char lbl_1_rodata_19880[];
extern char lbl_1_rodata_1988C[];
extern char lbl_1_rodata_198AC[];
extern char lbl_1_rodata_198C0[];
extern char lbl_1_rodata_198EC[];
extern char lbl_1_rodata_198FC[];
extern char lbl_1_rodata_1990C[];
extern char lbl_1_rodata_1992C[];
extern char lbl_1_rodata_1994C[];
extern char lbl_1_rodata_1995C[];
extern char lbl_1_rodata_1997C[];
extern char lbl_1_rodata_19988[];
extern char lbl_1_rodata_199AC[];
extern char lbl_1_rodata_1988C[];
extern char lbl_1_rodata_198C0[];
extern char lbl_1_rodata_198EC[];
extern char lbl_1_rodata_1995C[];
extern char lbl_1_rodata_1997C[];
extern char lbl_1_rodata_19988[];
extern char lbl_1_data_35414[];
extern s32 lbl_1_data_35410;
extern char lbl_1_bss_66898[];
extern void* lbl_1_bss_66474;
extern char __files[];
extern void fn_1_2588C4(void);

typedef u32 (*Slot12Fn)(void* self, s32 arg);
typedef void (*Slot2Fn)(void* self, int one);
typedef void (*Slot10Fn)(void* self, void* arg);
typedef void* (*Slot16Fn)(void* self);
typedef void (*Slot7Fn)(void* self, void* arg, int zero);
typedef void* (*MakeFn)(void* self);

extern "C" {
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void fprintf(void* f, const char* fmt, ...);
void abort(void);
}

extern "C" {
u32 fn_1_2531E4(void* arg0, s32 arg1);
void* fn_1_253268(void* arg0, s32 arg1);
void fn_1_2532EC(void* arg0, void* arg1);
void fn_1_253A20(void);
void* fn_1_253AD0(void* arg0, s16 arg1);
void* fn_1_253CB4(void* arg0, s32 arg1);
void fn_1_253D54(void* arg0, void* arg1, void* arg2);
void* fn_1_236CD0(s32 size, int align);
void* fn_1_236D64(u32 size, int align);
void fn_1_236D24(void* ptr);
void* fn_1_236F64(void* ptr, s32 size, int align);
s32 fn_1_239428(const char* a, const char* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_23A71C(void* a, void* b);
u32* fn_1_23FD1C(void* a, void* b, void* c);
void* fn_1_23FDB4(void* self);
void fn_1_2416E0(void* self, const char* a, void* b, const char* c);
void fn_1_2417DC(const char* msg);
void fn_1_2417E0(void* a, void* b);
void fn_1_2419B0(void* self, const char* msg);
void fn_1_241A70(void* self, int zero);
void* fn_1_2419F0(void* self, void* a);
void* fn_1_241B54(void* self);
void fn_1_241DB4(void* self, void* arg1);
void* fn_1_241F74(void* self, void* arg0);
void* fn_1_2440F8(void* self, void* arg1);
void* fn_1_2443A4(void* self, void* arg0);
void* fn_1_246950(void* a, void* b, void* c);
void* fn_1_2469E8(void* a);
void* fn_1_24E1BC(void* a, void* b, void* c);
void* fn_1_24E254(void* a);
u8 fn_1_252604(void* tok, const char* str);
u8 fn_1_2526B8(void* tok, const char* str);
void fn_1_2528AC(void* tok, s32 minus1);
void fn_1_252930(void* tok, const char* str, s32 zero);
void fn_1_253FE0(void* self, int zero);
void fn_1_2557A8(void* arg1, void* out);
void fn_1_25585C(void* arg1, void* tok);
void fn_1_2559BC(void* arg1, void* tok);
void fn_1_255C2C(void* arg1, void* out);
void fn_1_255EA8(void* arg1, f32* out);
void fn_1_255FD4(void* arg1, void* a, void* b);
void* fn_1_258AA8(void** out, void* buf);
void* fn_80006D70(u32 size);
void fn_800081C4(const char* str, void** exc, void* fn);
void* fn_1_27AF40(void* self, f32 v);
void* fn_1_2A8BA8(void* self, void* arg);
void* fn_1_2AA0C4(void* self, void* arg);
void fn_1_2AA8A4(void* self, int one);
void fn_1_2AA8AC(void* self, void* arg);
void fn_1_2AADA4(void* a, void* b);
void fn_1_383CC(void* vec);
}

extern "C" u32 fn_1_2531E4(void* arg0_, s32 arg1);

extern "C" void* fn_1_253268(void* arg0_, s32 arg1);

extern "C" void fn_1_253A20(void) {
    char* bss = lbl_1_bss_66898;
    void* o1 = *(void**)(bss + 0xC);
    if (o1 != 0) {
        if (o1 != 0) {
            ((Slot2Fn*)(*(char**)o1))[2](o1, 1);
        }
        *(void**)(bss + 0xC) = 0;
    }
    void* o2 = *(void**)(bss + 0x10);
    if (o2 != 0) {
        if (o2 != 0) {
            ((Slot2Fn*)(*(char**)o2))[2](o2, 1);
        }
        *(void**)(bss + 0x10) = 0;
    }
    void* o3 = *(void**)(bss + 0x14);
    if (o3 != 0) {
        if (o3 != 0) {
            ((Slot2Fn*)(*(char**)o3))[2](o3, 1);
        }
        *(void**)(bss + 0x14) = 0;
    }
}

extern "C" void* fn_1_253CB4(void* arg0_, s32 arg1);

extern "C" void* fn_1_253AD0(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35414;
        void* res = *(void**)(arg0 + 0xF4);
        if (res != 0) {
            if (res != 0) {
                ((Slot2Fn*)(*(char**)res))[2](res, 1);
            }
        }
        void** p = *(void***)(arg0 + 0x100);
        while (p < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
            void* obj = *p;
            if (obj != 0) {
                ((Slot2Fn*)(*(char**)obj))[2](obj, 1);
            }
            p++;
        }
        void** p2 = *(void***)(arg0 + 0x10C);
        while (p2 < *(void***)(arg0 + 0x10C) + *(s32*)(arg0 + 0x108)) {
            void* obj = *p2;
            if (obj != 0) {
                ((Slot2Fn*)(*(char**)obj))[2](obj, 1);
            }
            p2++;
        }
        void* o11c = *(void**)(arg0 + 0x11C);
        if (o11c != 0) {
            ((Slot2Fn*)(*(char**)o11c))[2](o11c, 1);
        }
        void* o120 = *(void**)(arg0 + 0x120);
        if (o120 != 0) {
            ((Slot2Fn*)(*(char**)o120))[2](o120, 1);
        }
        if (arg0 + 0x110 != 0) {
            if (arg0 + 0x110 != 0) {
                if (arg0 + 0x110 != 0) {
                    fn_1_253FE0(arg0 + 0x110, 0);
                }
            }
        }
        if (arg0 + 0x104 != 0) {
            if (arg0 + 0x104 != 0) {
                if (arg0 + 0x104 != 0) {
                    if (arg0 + 0x104 != 0) {
                        if (*(void**)(arg0 + 0x10C) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x10C));
                        }
                    }
                }
            }
        }
        if (arg0 + 0xF8 != 0) {
            if (arg0 + 0xF8 != 0) {
                if (arg0 + 0xF8 != 0) {
                    if (arg0 + 0xF8 != 0) {
                        if (*(void**)(arg0 + 0x100) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x100));
                        }
                    }
                }
            }
        }
        fn_1_241A70(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void fn_1_253D54(void* arg0_, void* begin_, void* end_);

extern "C" void fn_1_2532EC(void* arg0_, void* arg1_);
