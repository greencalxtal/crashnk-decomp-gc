// REL unit .text 0x269098..0x2696A8: destructor.
// Stamps lbl_1_data_36280, unlinks self from the three
// body arrays at +0x24/+0x30/+0x3C through fn_1_97CE0
// erase loops, tears down sub-objects at +0x23C/+0x1F4
// (fn_1_268BFC/fn_1_268DA4 with -1), +0x1E8/+0x1B8/
// +0x1AC/+0x1A0 (fn_1_263718), buffers through
// fn_1_236D24 under addic tests, containers through
// fn_1_38298/fn_1_38238 at +0xC8..+0x5C/+0x44,
// fn_1_275B84 at +0x50, then base stamps
// 33E84/3CF0 with fn_1_2A6B1C/fn_1_2321F8 and frees for
// s16 arg1 > 0. Returns arg0.

typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_36280[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_269098(void* arg0, s16 arg1);
u32* fn_1_97CE0(void* self, u32* elem);
void fn_1_268BFC(void* self, int n);
void fn_1_268DA4(void* self, int n);
void fn_1_263718(void* self, int zero);
void fn_1_38298(void* self, int zero);
void fn_1_38238(void* self, int zero);
void fn_1_275B84(void* self, void* pair);
void fn_1_236D24(void* p);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* self, int zero);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void* fn_1_269098(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_36280;
        void** arr1 = *(void***)(arg0 + 0x24);
        while (arr1 < *(void***)(arg0 + 0x24) + *(s32*)(arg0 + 0x20)) {
            char* body = (char*)*arr1;
            u32* e = *(u32**)(body + 0x10);
            u32* eend = e + *(s32*)(body + 0xC) * 2;
            while (e < eend) {
                if (*e == (u32)arg0_) {
                    e = fn_1_97CE0(body + 8, e);
                } else {
                    e += 2;
                }
            }
            arr1++;
        }
        void** arr2 = *(void***)(arg0 + 0x30);
        while (arr2 < *(void***)(arg0 + 0x30) + *(s32*)(arg0 + 0x2C)) {
            char* body = (char*)*arr2;
            u32* e = *(u32**)(body + 0x10);
            u32* eend = e + *(s32*)(body + 0xC) * 2;
            while (e < eend) {
                if (*e == (u32)arg0_) {
                    e = fn_1_97CE0(body + 8, e);
                } else {
                    e += 2;
                }
            }
            arr2++;
        }
        void** arr3 = *(void***)(arg0 + 0x3C);
        while (arr3 < *(void***)(arg0 + 0x3C) + *(s32*)(arg0 + 0x38)) {
            char* body = (char*)*arr3;
            u32* e = *(u32**)(body + 0x10);
            u32* eend = e + *(s32*)(body + 0xC) * 2;
            while (e < eend) {
                if (*e == (u32)arg0_) {
                    e = fn_1_97CE0(body + 8, e);
                } else {
                    e += 2;
                }
            }
            arr3++;
        }
        fn_1_268BFC(arg0 + 0x23C, -1);
        fn_1_268DA4(arg0 + 0x1F4, -1);
        if (arg0 + 0x1E8 != 0) {
            if (arg0 + 0x1E8 != 0) {
                if (arg0 + 0x1E8 != 0) {
                    fn_1_263718(arg0 + 0x1E8, 0);
                }
            }
        }
        if (arg0 + 0x1DC != 0) {
            if (arg0 + 0x1DC != 0) {
                if (arg0 + 0x1DC != 0) {
                    if (arg0 + 0x1DC != 0) {
                        if (*(void**)(arg0 + 0x1E4) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x1E4));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x1D0 != 0) {
            if (arg0 + 0x1D0 != 0) {
                if (arg0 + 0x1D0 != 0) {
                    if (arg0 + 0x1D0 != 0) {
                        if (*(void**)(arg0 + 0x1D8) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x1D8));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x1C4 != 0) {
            if (arg0 + 0x1C4 != 0) {
                if (arg0 + 0x1C4 != 0) {
                    fn_1_38298(arg0 + 0x1C4, 0);
                }
            }
        }
        if (arg0 + 0x1B8 != 0) {
            if (arg0 + 0x1B8 != 0) {
                if (arg0 + 0x1B8 != 0) {
                    fn_1_263718(arg0 + 0x1B8, 0);
                }
            }
        }
        if (arg0 + 0x1AC != 0) {
            if (arg0 + 0x1AC != 0) {
                if (arg0 + 0x1AC != 0) {
                    fn_1_263718(arg0 + 0x1AC, 0);
                }
            }
        }
        if (arg0 + 0x1A0 != 0) {
            if (arg0 + 0x1A0 != 0) {
                if (arg0 + 0x1A0 != 0) {
                    fn_1_263718(arg0 + 0x1A0, 0);
                }
            }
        }
        if (arg0 + 0xF8 != 0) {
            if (arg0 + 0xF8 != 0) {
                if (arg0 + 0xF8 != 0) {
                    fn_1_38238(arg0 + 0xF8, 0);
                }
            }
        }
        if (arg0 + 0xEC != 0) {
            if (arg0 + 0xEC != 0) {
                if (arg0 + 0xEC != 0) {
                    fn_1_38298(arg0 + 0xEC, 0);
                }
            }
        }
        if (arg0 + 0xE0 != 0) {
            if (arg0 + 0xE0 != 0) {
                if (arg0 + 0xE0 != 0) {
                    fn_1_38298(arg0 + 0xE0, 0);
                }
            }
        }
        if (arg0 + 0xD4 != 0) {
            if (arg0 + 0xD4 != 0) {
                if (arg0 + 0xD4 != 0) {
                    fn_1_38298(arg0 + 0xD4, 0);
                }
            }
        }
        if (arg0 + 0xC8 != 0) {
            if (arg0 + 0xC8 != 0) {
                if (arg0 + 0xC8 != 0) {
                    fn_1_38298(arg0 + 0xC8, 0);
                }
            }
        }
        if (arg0 + 0xBC != 0) {
            if (arg0 + 0xBC != 0) {
                if (arg0 + 0xBC != 0) {
                    fn_1_38298(arg0 + 0xBC, 0);
                }
            }
        }
        if (arg0 + 0xB0 != 0) {
            if (arg0 + 0xB0 != 0) {
                if (arg0 + 0xB0 != 0) {
                    fn_1_38298(arg0 + 0xB0, 0);
                }
            }
        }
        if (arg0 + 0x98 != 0) {
            if (arg0 + 0x98 != 0) {
                if (arg0 + 0x98 != 0) {
                    fn_1_38298(arg0 + 0x98, 0);
                }
            }
        }
        if (arg0 + 0x8C != 0) {
            if (arg0 + 0x8C != 0) {
                if (arg0 + 0x8C != 0) {
                    if (arg0 + 0x8C != 0) {
                        if (*(void**)(arg0 + 0x94) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x94));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x80 != 0) {
            if (arg0 + 0x80 != 0) {
                if (arg0 + 0x80 != 0) {
                    if (arg0 + 0x80 != 0) {
                        if (*(void**)(arg0 + 0x88) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x88));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x74 != 0) {
            if (arg0 + 0x74 != 0) {
                if (arg0 + 0x74 != 0) {
                    if (arg0 + 0x74 != 0) {
                        if (*(void**)(arg0 + 0x7C) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x7C));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x68 != 0) {
            if (arg0 + 0x68 != 0) {
                if (arg0 + 0x68 != 0) {
                    if (arg0 + 0x68 != 0) {
                        if (*(void**)(arg0 + 0x70) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x70));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x5C != 0) {
            if (arg0 + 0x5C != 0) {
                if (arg0 + 0x5C != 0) {
                    fn_1_38298(arg0 + 0x5C, 0);
                }
            }
        }
        if (arg0 + 0x50 != 0) {
            if (arg0 + 0x50 != 0) {
                if (arg0 + 0x50 != 0) {
                    if (*(void**)(arg0 + 0x54) != 0) {
                        fn_1_275B84(arg0 + 0x50, *(void**)(arg0 + 0x54));
                    }
                }
            }
        }
        if (arg0 + 0x44 != 0) {
            if (arg0 + 0x44 != 0) {
                if (arg0 + 0x44 != 0) {
                    fn_1_38298(arg0 + 0x44, 0);
                }
            }
        }
        if (arg0 + 0x34 != 0) {
            if (arg0 + 0x34 != 0) {
                if (arg0 + 0x34 != 0) {
                    if (arg0 + 0x34 != 0) {
                        if (*(void**)(arg0 + 0x3C) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x3C));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x28 != 0) {
            if (arg0 + 0x28 != 0) {
                if (arg0 + 0x28 != 0) {
                    if (arg0 + 0x28 != 0) {
                        if (*(void**)(arg0 + 0x30) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x30));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x1C != 0) {
            if (arg0 + 0x1C != 0) {
                if (arg0 + 0x1C != 0) {
                    if (arg0 + 0x1C != 0) {
                        if (*(void**)(arg0 + 0x24) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x24));
                        }
                    }
                }
            }
        }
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
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x13);
        }
    }
    return arg0_;
}
