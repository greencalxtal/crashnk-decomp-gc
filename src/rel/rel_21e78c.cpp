// REL unit .text 0x21E78C..0x21F570: the recursive validate/find
// walk (fn_1_21E78C) over +0x1C child lists, the config-name
// query block (fn_1_21EA98: repeated ensure-holder / rename /
// lookup steps over the lbl_1_data_31C50 name table filling
// +0x38..+0x48 and the indexed pair loop), and the guarded
// fn_801362B8 forward (fn_1_21F474). Double evaluations of
// fn_1_E9408/fn_1_214FF0 in the fast paths and the second
// return feeding fn_8003D81C are preserved from retail.
// Names are local placeholders: only offsets, slots and call
// targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef signed char s8;
typedef float f32;
typedef double f64;

extern void* lbl_802408D8;
extern void* lbl_80242098;
extern void* lbl_80240390;
extern void* lbl_8023F728;
extern void* lbl_1_bss_5E4E8;
extern u32 lbl_802333A8;
extern u8 lbl_1_bss_5EB50;
extern char lbl_1_bss_5E5A0[];
extern char lbl_1_data_31C50[];

extern "C" {
u8 fn_8005A5AC(void* obj, void* meta);
s32 fn_8003D81C(void* a, void* b);
void fn_80057B94(void* a, void* b, void* c);
void fn_8006BD54(void* block, void* header);
u32 fn_80046988(s32 size);
u32 fn_8004679C(u32 v);
void* fn_800468DC(u32 key, char* name);
f64 fn_8007CCE8(void* v);
s32 fn_8007DEFC(void* v);
void* fn_8012D5F8(s32 arg);
void __register_global_object(void* obj, void* dtor, void* node);
void fn_1_1A44F8(void);
s32 fn_1_220368(void* arg0, char* name, void* arg2);
void fn_1_220724(void* arg0, s32 idx);
void fn_1_22085C(void* arg0);
s32 fn_801362B8(void* a, void* b);
u32 fn_1_214FF0(void* obj);
void* fn_1_E9180(void* obj);
u32 fn_1_E9188(void* obj);
void* fn_1_E91AC(void* obj);
s32 fn_1_E9190(void* obj);
void* fn_1_E9350(void* obj, s32 idx);
void* fn_1_E9364(void);
s32 fn_1_E9374(void* obj);
u32 fn_1_E9408(void* obj);
void* fn_1_E9428(void* obj, s32 idx);
s32 sprintf(char* dst, const char* fmt, s32 arg);
char* strcpy(char* dst, const char* src);
char* strchr(const char* s, s32 c);
}

extern "C" void* fn_1_21E78C(void* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    if (*(u32*)(arg0 + 8) != 0 && fn_8003D81C(*(void**)(arg0 + 8), arg1) == 0 && fn_8005A5AC(arg0_, arg2) != 0) {
        return arg0_;
    }
    void* v27 = 0;
    if (arg0_ != 0 && fn_8005A5AC(arg0_, lbl_802408D8) != 0) {
        v27 = arg0_;
    }
    if (v27 == 0) {
        return 0;
    }
    for (s32 i = 0; ; i++) {
        char* list = *(char**)((char*)v27 + 0x1C);
        s32 cnt = list != 0 ? *(s32*)(list + 8) : 0;
        if (i >= cnt) {
            break;
        }
        void* child = *(void**)(*(char**)(list + 0x10) + i * 4);
        if (*(u32*)((char*)child + 8) != 0 && fn_8003D81C(*(void**)((char*)child + 8), arg1) == 0 && fn_8005A5AC(child, arg2) != 0) {
            return child;
        }
        void* v26 = child;
        if (!(child != 0 && fn_8005A5AC(child, lbl_802408D8) != 0)) {
            v26 = 0;
        }
        if (v26 == 0) {
            continue;
        }
        void* found26 = 0;
        for (s32 j = 0; ; j++) {
            char* list3 = *(char**)((char*)v26 + 0x1C);
            s32 cnt3 = list3 != 0 ? *(s32*)(list3 + 8) : 0;
            if (j >= cnt3) {
                break;
            }
            void* item = *(void**)(*(char**)(list3 + 0x10) + j * 4);
            void* v22 = item;
            int found3 = 0;
            if (fn_1_E9408((char*)item + 8) != 0) {
                void* e2 = (void*)fn_1_E9408((char*)item + 8);
                if (fn_8003D81C(e2, arg1) == 0 && fn_8005A5AC(item, arg2) != 0) {
                    found3 = 1;
                }
            }
            if (found3) {
                found26 = v22;
                break;
            }
            if (!(item != 0 && fn_8005A5AC(item, fn_1_E9364()) != 0)) {
                v22 = 0;
            }
            if (v22 == 0) {
                continue;
            }
            void* found22 = 0;
            for (s32 k = 0; ; k++) {
                s32 cnt4 = 0;
                if (fn_1_E9188((char*)v22 + 0x1C) != 0) {
                    cnt4 = fn_1_E9374(fn_1_E9180((char*)v22 + 0x1C));
                }
                if (k >= cnt4) {
                    break;
                }
                void* entry = fn_1_E9428(*(void**)((char*)v22 + 0x1C), k);
                void* v20 = entry;
                int found4 = 0;
                if (fn_1_214FF0(entry) != 0) {
                    void* f2 = (void*)fn_1_214FF0(entry);
                    if (fn_8003D81C(f2, arg1) == 0 && fn_8005A5AC(entry, arg2) != 0) {
                        found4 = 1;
                    }
                }
                if (!found4) {
                    void* sub = fn_1_E91AC(entry);
                    v20 = 0;
                    if (sub != 0) {
                        for (s32 m = 0; m < fn_1_E9190(sub); m++) {
                            void* recArg = fn_1_E9350(sub, m);
                            void* rec = fn_1_21E78C(recArg, arg1, arg2);
                            if (rec != 0) {
                                v20 = rec;
                                break;
                            }
                        }
                    }
                }
                if (v20 != 0) {
                    found22 = v20;
                    break;
                }
            }
            if (found22 != 0) {
                found26 = found22;
                break;
            }
        }
        if (found26 != 0) {
            return found26;
        }
    }
    return 0;
}

static inline void* cfgCandidate(void* arg1, char* name) {
    char* gbase = lbl_1_bss_5E5A0;
    if (*(s8*)(gbase + 0x5C0) == 0) {
        *(void**)(gbase + 0x5C4) = fn_8012D5F8(0);
        __register_global_object(gbase + 0x5C4, (void*)&fn_1_1A44F8, gbase + 0x5B4);
        *(u8*)(gbase + 0x5C0) = 1;
    }
    char* holder = *(char**)(gbase + 0x5C4);
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0) {
            v = fn_8004679C(v);
        }
        lbl_802333A8 = v;
    }
    void* old = *(void**)(holder + 8);
    void* nw = fn_800468DC(lbl_802333A8, name);
    if (old != 0) {
        char* hdr = (char*)old - 8;
        s32 cnt = *(s32*)(hdr + 4) - 1;
        *(s32*)(hdr + 4) = cnt;
        if (cnt == 0) {
            fn_8006BD54(*(void**)hdr, hdr);
        }
    }
    *(void**)(holder + 8) = nw;
    void* obj = ((void* (**)(void*, void*))*(void**)arg1)[0x88 / 4](arg1, *(void**)(gbase + 0x5C4));
    if (obj == 0) {
        return 0;
    }
    void* cand = *(void**)((char*)obj + 0x0C);
    if (cand == 0) {
        return 0;
    }
    if (fn_8005A5AC(cand, lbl_80242098) == 0) {
        return 0;
    }
    return cand;
}

extern "C" void fn_1_21EA98(void* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    fn_80057B94(arg0_, *(void**)((char*)arg1 + 8), arg2);
    ((void (**)(void*, s32, s32))*(void**)arg0_)[0x64 / 4](arg0_, 0x40, 1);
    void* cand = cfgCandidate(arg1, lbl_1_data_31C50);
    if (cand != 0) {
        fn_8007CCE8(*(void**)((char*)cand + 8));
        fn_1_22085C(arg0_);
    }
    cand = cfgCandidate(arg1, lbl_1_data_31C50 + 8);
    if (cand != 0) {
        *(s32*)(arg0 + 0x38) = fn_8007DEFC(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_31C50 + 0x14);
    if (cand != 0) {
        *(s32*)(arg0 + 0x3C) = fn_8007DEFC(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_31C50 + 0x20);
    if (cand != 0) {
        *(f32*)(arg0 + 0x40) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_31C50 + 0x2C);
    if (cand != 0) {
        *(f32*)(arg0 + 0x44) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_31C50 + 0x3C);
    if (cand != 0) {
        *(f32*)(arg0 + 0x48) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    for (s32 idx = 0; idx < 0x64; idx++) {
        char nameBuf[128];
        sprintf(nameBuf, lbl_1_data_31C50 + 0x4C, idx);
        cand = cfgCandidate(arg1, nameBuf);
        if (cand == 0) {
            break;
        }
        char buf[200];
        strcpy(buf, (char*)*(void**)((char*)cand + 8));
        char* sp = strchr(buf, 0x20);
        if (sp == 0) {
            break;
        }
        *sp = 0;
        s32 a = fn_1_220368(arg0_, buf, arg2);
        s32 b = fn_1_220368(arg0_, sp + 1, arg2);
        if (a < 0 || b < 0) {
            break;
        }
        fn_1_220724(arg0_, a);
    }
}

extern "C" s32 fn_1_21F474(void* arg0_, void* arg1) {
    if (lbl_1_bss_5EB50 == 1) {
        return fn_801362B8(arg0_, arg1);
    }
    if (arg0_ != 0) {
        fn_8005A5AC(arg0_, lbl_8023F728);
    }
    if (arg1 != 0) {
        fn_8005A5AC(arg1, lbl_1_bss_5E4E8);
    }
    void* var = 0;
    if (arg0_ != 0 && fn_8005A5AC(arg0_, lbl_80240390) != 0) {
        var = arg0_;
    }
    s32 r;
    if (var == 0) {
        r = fn_801362B8(arg0_, arg1);
    } else {
        s32 saved = *(s32*)((char*)var + 0xE4);
        *(s32*)((char*)var + 0xE4) = saved & (s32)~0x200;
        r = fn_801362B8(arg0_, arg1);
        *(s32*)((char*)var + 0xE4) = *(s32*)((char*)var + 0xE4) | saved;
    }
    return r == 2 ? 2 : 0;
}
