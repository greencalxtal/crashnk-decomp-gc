// REL unit .text 0x2698A4..0x269F80 region:
// fn_1_2698A4 unregister-body sweep: clears +0x184,
// scans the flag-selected container sets (+0x34 vs
// +0x28/+0x1C u32 lists), unconditional u32 lists
// (+0x80/+0x8C), pair lists (+0x5C/+0x98/+0xB0/+0xBC
// via fn_1_274680), *(arg1+0x18)-target u32 lists
// (+0x74/+0x68), 12-byte lists (+0x1B8 or
// +0x1A0/+0x1AC via fn_1_275578), the 0x80 list
// (+0xF8 via fn_1_274918), three fn_1_269F80 sweeps,
// the +0xD8 pair zero-out, and finally erases arg0
// from arg1+8 via fn_1_97CE0. fn_1_269F80 is the
// shared pair-list sweep (arg0 unused).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_2698A4(void* arg0, void* arg1);
void fn_1_269F80(void* arg0, void* arg1, void* arg2);
void* fn_1_25AE08(void* list, void* elem);
u32* fn_1_274680(void* list, u32* elem);
char* fn_1_275578(void* list, char* elem);
char* fn_1_274918(void* list, char* elem);
u32* fn_1_97CE0(void* self, u32* elem);
}

extern "C" void fn_1_2698A4(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    *(u8*)(arg0 + 0x184) = 0;
    u8 flag = (*(u8*)(*(char**)(arg1 + 0x18) + 0x18) & 0x40) != 0;
    u32 heavyTarget = (u32)*(void**)(arg1 + 0x18);
    if (flag != 0) {
    {
        u32* p = *(u32**)(arg0 + 0x34 + 8);
        u32* end = p + *(s32*)(arg0 + 0x34 + 4);
        while (p != end && *p != (u32)arg1_) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x34 + 8) + *(s32*)(arg0 + 0x34 + 4)) {
            fn_1_25AE08(arg0 + 0x34, p);
            p = *(u32**)(arg0 + 0x34 + 8);
            end = p + *(s32*)(arg0 + 0x34 + 4);
            while (p != end && *p != (u32)arg1_) {
                p++;
            }
        }
    }
    } else {
    {
        u32* p = *(u32**)(arg0 + 0x28 + 8);
        u32* end = p + *(s32*)(arg0 + 0x28 + 4);
        while (p != end && *p != (u32)arg1_) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x28 + 8) + *(s32*)(arg0 + 0x28 + 4)) {
            fn_1_25AE08(arg0 + 0x28, p);
            p = *(u32**)(arg0 + 0x28 + 8);
            end = p + *(s32*)(arg0 + 0x28 + 4);
            while (p != end && *p != (u32)arg1_) {
                p++;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0x1C + 8);
        u32* end = p + *(s32*)(arg0 + 0x1C + 4);
        while (p != end && *p != (u32)arg1_) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x1C + 8) + *(s32*)(arg0 + 0x1C + 4)) {
            fn_1_25AE08(arg0 + 0x1C, p);
            p = *(u32**)(arg0 + 0x1C + 8);
            end = p + *(s32*)(arg0 + 0x1C + 4);
            while (p != end && *p != (u32)arg1_) {
                p++;
            }
        }
    }
    }
    {
        u32* p = *(u32**)(arg0 + 0x80 + 8);
        u32* end = p + *(s32*)(arg0 + 0x80 + 4);
        while (p != end && *p != (u32)arg1_) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x80 + 8) + *(s32*)(arg0 + 0x80 + 4)) {
            fn_1_25AE08(arg0 + 0x80, p);
            p = *(u32**)(arg0 + 0x80 + 8);
            end = p + *(s32*)(arg0 + 0x80 + 4);
            while (p != end && *p != (u32)arg1_) {
                p++;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0x8C + 8);
        u32* end = p + *(s32*)(arg0 + 0x8C + 4);
        while (p != end && *p != (u32)arg1_) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x8C + 8) + *(s32*)(arg0 + 0x8C + 4)) {
            fn_1_25AE08(arg0 + 0x8C, p);
            p = *(u32**)(arg0 + 0x8C + 8);
            end = p + *(s32*)(arg0 + 0x8C + 4);
            while (p != end && *p != (u32)arg1_) {
                p++;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0x5C + 8);
        while (p < *(u32**)(arg0 + 0x5C + 8) + *(s32*)(arg0 + 0x5C + 4) * 2) {
            if (p[0] == (u32)arg1_ || p[1] == (u32)arg1_) {
                p = fn_1_274680(arg0 + 0x5C, p);
            } else {
                p += 2;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0x98 + 8);
        while (p < *(u32**)(arg0 + 0x98 + 8) + *(s32*)(arg0 + 0x98 + 4) * 2) {
            if (p[0] == (u32)arg1_ || p[1] == (u32)arg1_) {
                p = fn_1_274680(arg0 + 0x98, p);
            } else {
                p += 2;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0xB0 + 8);
        while (p < *(u32**)(arg0 + 0xB0 + 8) + *(s32*)(arg0 + 0xB0 + 4) * 2) {
            if (p[0] == (u32)arg1_ || p[1] == (u32)arg1_) {
                p = fn_1_274680(arg0 + 0xB0, p);
            } else {
                p += 2;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0xBC + 8);
        while (p < *(u32**)(arg0 + 0xBC + 8) + *(s32*)(arg0 + 0xBC + 4) * 2) {
            if (p[0] == (u32)arg1_ || p[1] == (u32)arg1_) {
                p = fn_1_274680(arg0 + 0xBC, p);
            } else {
                p += 2;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0x74 + 8);
        u32* end = p + *(s32*)(arg0 + 0x74 + 4);
        while (p != end && *p != heavyTarget) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x74 + 8) + *(s32*)(arg0 + 0x74 + 4)) {
            fn_1_25AE08(arg0 + 0x74, p);
            p = *(u32**)(arg0 + 0x74 + 8);
            end = p + *(s32*)(arg0 + 0x74 + 4);
            while (p != end && *p != heavyTarget) {
                p++;
            }
        }
    }
    {
        u32* p = *(u32**)(arg0 + 0x68 + 8);
        u32* end = p + *(s32*)(arg0 + 0x68 + 4);
        while (p != end && *p != heavyTarget) {
            p++;
        }
        while (p != *(u32**)(arg0 + 0x68 + 8) + *(s32*)(arg0 + 0x68 + 4)) {
            fn_1_25AE08(arg0 + 0x68, p);
            p = *(u32**)(arg0 + 0x68 + 8);
            end = p + *(s32*)(arg0 + 0x68 + 4);
            while (p != end && *p != heavyTarget) {
                p++;
            }
        }
    }
    if (flag != 0) {
    {
        char* p = *(char**)(arg0 + 0x1B8 + 8);
        while (p < *(char**)(arg0 + 0x1B8 + 8) + *(s32*)(arg0 + 0x1B8 + 4) * 12) {
            if (*(u32*)(p + 8) == (u32)arg1_) {
                p = fn_1_275578(arg0 + 0x1B8, p);
            } else {
                p += 12;
            }
        }
    }
    } else {
    {
        char* p = *(char**)(arg0 + 0x1A0 + 8);
        while (p < *(char**)(arg0 + 0x1A0 + 8) + *(s32*)(arg0 + 0x1A0 + 4) * 12) {
            if (*(u32*)(p + 8) == (u32)arg1_) {
                p = fn_1_275578(arg0 + 0x1A0, p);
            } else {
                p += 12;
            }
        }
    }
    {
        char* p = *(char**)(arg0 + 0x1AC + 8);
        while (p < *(char**)(arg0 + 0x1AC + 8) + *(s32*)(arg0 + 0x1AC + 4) * 12) {
            if (*(u32*)(p + 8) == (u32)arg1_) {
                p = fn_1_275578(arg0 + 0x1AC, p);
            } else {
                p += 12;
            }
        }
    }
    }
    {
        char* p = *(char**)(arg0 + 0x100);
        while (p != *(char**)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC) * 0x80) {
            if (*(u32*)(p + 8) == (u32)arg1_ || *(u32*)(p + 0xC) == (u32)arg1_) {
                p = fn_1_274918(arg0 + 0xF8, p);
            } else {
                p += 0x80;
            }
        }
    }
    fn_1_269F80(arg0_, arg0 + 0xEC, arg1_);
    fn_1_269F80(arg0_, arg0 + 0xC8, arg1_);
    fn_1_269F80(arg0_, arg0 + 0xE0, arg1_);
    {
        u32* p = *(u32**)(arg0 + 0xDC);
        u32* end = p + *(s32*)(arg0 + 0xD8) * 2;
        while (p != end) {
            if (p[0] == (u32)arg1_) {
                p[0] = 0;
            } else if (p[1] == (u32)arg1_) {
                p[1] = 0;
            }
            p += 2;
        }
    }
    {
        u32* e = *(u32**)(arg1 + 0x10);
        u32* eend = e + *(s32*)(arg1 + 0xC) * 2;
        while (e < eend) {
            if (*e == (u32)arg0_) {
                e = fn_1_97CE0(arg1 + 8, e);
            } else {
                e += 2;
            }
        }
    }
}

extern "C" void fn_1_269F80(void* arg0, void* list_, void* target) {
    char* list = (char*)list_;
    u32* p = *(u32**)(list + 8);
    while (p != *(u32**)(list + 8) + *(s32*)(list + 4) * 2) {
        if (p[0] == (u32)target || p[1] == (u32)target) {
            p = fn_1_274680(list_, p);
        } else {
            p += 2;
        }
    }
}
