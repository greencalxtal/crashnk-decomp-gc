// REL unit .text 0x257158..0x257624: fn_1_257158 finds
// the entry at arg0+0x38 (count +0x34) whose first word
// equals arg1. fn_1_257190 destroys arg0 (stamp 354C0,
// fn_1_236F64 on *(arg0+0x14) with 0x40/0x18, array
// sweeps fn_1_256EC8/fn_1_257084/fn_1_236F64, buffer
// frees under addic tests, vtable chain
// 33EC4/33E84/3CF0, fn_1_236F64 for arg1 > 0).
// fn_1_257460 ctor (fn_1_2349E8, stamp 354C0, zeroed
// fields +0x14..+0x50). fn_1_2574E0 resizes the array
// at +8 to arg1 (fn_1_23A1C8 grow / fn_1_257540 shrink).
// fn_1_257540 shifts words within the array and updates
// the count at +4.

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_354C0[];
extern char lbl_1_data_3CF0[];

extern "C" {
u32* fn_1_257158(void* arg0, u32 arg1);
void* fn_1_257190(void* arg0, s16 arg1);
void* fn_1_257460(void* arg0);
void fn_1_2574E0(void* arg0, u32 arg1, s32 arg2);
s32* fn_1_257540(void* arg0, s32* arg1, s32* arg2);
void fn_1_236F64(void* p, void* a, int flag);
void* fn_1_256EC8(void* arg0, s16 arg1);
void* fn_1_257084(void* arg0, s16 arg1);
void fn_1_236D24(void* p);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* self, int zero);
void fn_1_2349E8(void* self);
void fn_1_23A1C8(void* arr, void* pos, u32 n, void* value);
}

extern "C" u32* fn_1_257158(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32** arr = *(u32***)(arg0 + 0x38);
    u32** end = arr + *(s32*)(arg0 + 0x34);
    while (arr != end) {
        u32* entry = *arr;
        if (*entry == arg1) {
            return entry;
        }
        arr++;
    }
    return 0;
}

extern "C" void* fn_1_257190(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_354C0;
        if (*(void**)(arg0 + 0x14) != 0) {
            fn_1_236F64(*(void**)(arg0 + 0x14), (void*)0x40, 0x18);
        }
        void** arr1 = *(void***)(arg0 + 0x20);
        while (arr1 < *(void***)(arg0 + 0x20) + *(s32*)(arg0 + 0x1C)) {
            fn_1_256EC8(*arr1, 1);
            arr1++;
        }
        void** arr2 = *(void***)(arg0 + 0x2C);
        while (arr2 < *(void***)(arg0 + 0x2C) + *(s32*)(arg0 + 0x28)) {
            fn_1_257084(*arr2, 1);
            arr2++;
        }
        void** arr3 = *(void***)(arg0 + 0x38);
        while (arr3 < *(void***)(arg0 + 0x38) + *(s32*)(arg0 + 0x34)) {
            fn_1_236F64(*arr3, (void*)0xC, 0x18);
            arr3++;
        }
        void** arr4 = *(void***)(arg0 + 0x44);
        while (arr4 < *(void***)(arg0 + 0x44) + *(s32*)(arg0 + 0x40)) {
            fn_1_236F64(*arr4, (void*)0xC, 0x18);
            arr4++;
        }
        void** arr5 = *(void***)(arg0 + 0x50);
        while (arr5 < *(void***)(arg0 + 0x50) + *(s32*)(arg0 + 0x4C)) {
            fn_1_236F64(*arr5, (void*)0x70, 0x18);
            arr5++;
        }
        if (arg0 + 0x48 != 0) {
            if (arg0 + 0x48 != 0) {
                if (arg0 + 0x48 != 0) {
                    if (arg0 + 0x48 != 0) {
                        if (*(void**)(arg0 + 0x50) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x50));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x3C != 0) {
            if (arg0 + 0x3C != 0) {
                if (arg0 + 0x3C != 0) {
                    if (arg0 + 0x3C != 0) {
                        if (*(void**)(arg0 + 0x44) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x44));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x30 != 0) {
            if (arg0 + 0x30 != 0) {
                if (arg0 + 0x30 != 0) {
                    if (arg0 + 0x30 != 0) {
                        if (*(void**)(arg0 + 0x38) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x38));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x24 != 0) {
            if (arg0 + 0x24 != 0) {
                if (arg0 + 0x24 != 0) {
                    if (arg0 + 0x24 != 0) {
                        if (*(void**)(arg0 + 0x2C) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x2C));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x18 != 0) {
            if (arg0 + 0x18 != 0) {
                if (arg0 + 0x18 != 0) {
                    if (arg0 + 0x18 != 0) {
                        if (*(void**)(arg0 + 0x20) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x20));
                        }
                    }
                }
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_33EC4;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_33E84;
                fn_1_2A6B1C(arg0_, 1);
                if (arg0 + 8 != 0) {
                    if (arg0 + 8 != 0) {
                        if (arg0 + 8 != 0) {
                            fn_1_2321F8(arg0 + 8, 0);
                        }
                    }
                }
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x18);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_257460(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_2349E8(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_354C0;
    *(void**)(arg0 + 0x18) = 0;
    *(void**)(arg0 + 0x1C) = 0;
    *(void**)(arg0 + 0x20) = 0;
    *(void**)(arg0 + 0x24) = 0;
    *(void**)(arg0 + 0x28) = 0;
    *(void**)(arg0 + 0x2C) = 0;
    *(void**)(arg0 + 0x30) = 0;
    *(void**)(arg0 + 0x34) = 0;
    *(void**)(arg0 + 0x38) = 0;
    *(void**)(arg0 + 0x3C) = 0;
    *(void**)(arg0 + 0x40) = 0;
    *(void**)(arg0 + 0x44) = 0;
    *(void**)(arg0 + 0x48) = 0;
    *(void**)(arg0 + 0x4C) = 0;
    *(void**)(arg0 + 0x50) = 0;
    *(void**)(arg0 + 0x14) = 0;
    return arg0_;
}

extern "C" void fn_1_2574E0(void* arg0_, u32 arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        char* arr = *(char**)(arg0 + 8);
        fn_1_23A1C8(arg0_, arr + count * 4, arg1 - count, (void*)arg2);
        return;
    }
    if (arg1 < count) {
        char* arr = *(char**)(arg0 + 8);
        fn_1_257540(arg0_, (s32*)(arr + arg1 * 4), (s32*)(arr + count * 4));
    }
}

extern "C" s32* fn_1_257540(void* arg0_, s32* arg1, s32* arg2) {
    char* arg0 = (char*)arg0_;
    if (arg1 == arg2) {
        return arg1;
    }
    s32* end = (s32*)(*(char**)(arg0 + 8) + *(s32*)(arg0 + 4) * 4);
    if ((end - arg2) != 0) {
        s32* dst = arg1;
        s32* src = arg2;
        u32 words = (u32)(((char*)end - (char*)src) + 3) >> 2;  // byte distance
        if (src < end) {
            u32 chunks = words >> 3;
            u32 ctr = chunks;
            while (ctr != 0) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                dst[4] = src[4];
                dst[5] = src[5];
                dst[6] = src[6];
                dst[7] = src[7];
                src += 8;
                dst += 8;
                ctr--;
            }
            u32 rem = words & 7;
            while (rem != 0) {
                *dst++ = *src++;
                rem--;
            }
        }
    }
    *(s32*)(arg0 + 4) = *(s32*)(arg0 + 4) - (arg2 - arg1);
    return arg1;
}
