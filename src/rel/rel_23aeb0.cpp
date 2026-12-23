// REL unit .text 0x23AEB0..0x23B0C4 region (through fn_1_23B68C):
// red-black tree erase rebalancing over nodes linked by
// +0x0/+0x4 children and a +0x8 parent word with the colour in
// bit 0. fn_1_23AEB0 erases the successor's subtree;
// fn_1_23B334 inserts a node (length-error abort);
// fn_1_23B41C rebalances after insert; fn_1_23B60C/fn_1_23B68C
// are the rotate operations. Call arguments checked against
// the retail registers (fn_1_23B60C/fn_1_23B68C take (node,
// &hint); extra registers at some sites are dead leftovers).

typedef unsigned int u32;
typedef signed long s32;

extern char __files[];
extern char lbl_1_data_34278[];

extern "C" {
void fn_1_23AEB0(void* arg0, void* arg1);
void* fn_1_23B334(void* arg0, void* arg1, unsigned char arg2, unsigned char arg3,
                   s32* arg4);
void fn_1_23B41C(void* arg0, void* arg1);
void fn_1_23B60C(void* arg0, void** arg1);
void fn_1_23B68C(void* arg0, void** arg1);
int fprintf(void* fp, const char* fmt, ...);
void abort();
void* fn_1_236CD0(int size, int align);
}

static inline char* parentOf(char* node) {
    return (char*)((u32)*(void**)(node + 8) & 0xFFFFFFFEu);
}
static inline int isRed(char* node) {
    return (*(u32*)(node + 8) & 1) != 0;
}
static inline void setRedBit(char* node, int red) {
    u32 w = *(u32*)(node + 8);
    *(u32*)(node + 8) = red ? (w | 1) : (w & 0xFFFFFFFEu);
}

extern "C" void fn_1_23AEB0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    void* sp8 = arg1_;
    char* varR4 = arg0;
    if (*(void**)(arg0 + 0) != 0) {
        char* varR5 = *(char**)(arg0 + 4);
        if (varR5 != 0) {
            char* cur = varR5;
            for (;;) {
                char* nxt = *(char**)cur;
                if (nxt == 0) {
                    break;
                }
                cur = nxt;
            }
            varR4 = cur;
        } else {
            for (;;) {
                char* masked = parentOf(varR4);
                if (varR4 == *(char**)masked) {
                    varR4 = masked;
                    break;
                }
                varR4 = masked;
            }
        }
    }
    char* varR52 = *(char**)(varR4 + 0);
    if (varR52 == 0) {
        varR52 = *(char**)(varR4 + 4);
    }
    char* parent = parentOf(varR4);
    s32 varR31 = (s32)parent;
    if (varR52 != 0) {
        *(u32*)(varR52 + 8) = (u32)parent | (*(u32*)(varR52 + 8) & 1);
    }
    s32 varR30;
    if (varR4 == *(char**)parent) {
        *(char**)(parent + 0) = varR52;
        varR30 = 1;
    } else {
        *(char**)(parent + 4) = varR52;
        varR30 = 0;
    }
    int varR0 = (u32)*(u32*)(varR4 + 8) & 1;
    varR0 = varR0 == 0;
    if (varR4 != arg0) {
        *(u32*)(varR4 + 8) =
            (*(u32*)(varR4 + 8) & ~0xFFFFFFFEu) | ((u32)*(void**)(arg0 + 8) & 0xFFFFFFFEu);
        char* p2 = parentOf(varR4);
        if (arg0 == *(char**)(p2 + 0)) {
            *(char**)(p2 + 0) = varR4;
        } else {
            *(char**)(p2 + 4) = varR4;
        }
        *(char**)(varR4 + 0) = *(char**)(arg0 + 0);
        char* left = *(char**)(varR4 + 0);
        if (left != 0) {
            *(u32*)(left + 8) = (u32)varR4 | (*(u32*)(left + 8) & 1);
        } else {
            varR31 = (s32)varR4;
        }
        *(char**)(varR4 + 4) = *(char**)(arg0 + 4);
        char* right = *(char**)(varR4 + 4);
        if (right != 0) {
            *(u32*)(right + 8) = (u32)varR4 | (*(u32*)(right + 8) & 1);
        } else {
            varR31 = (s32)varR4;
        }
        if ((*(u32*)(arg0 + 8) & 1) != 0) {
            *(u32*)(varR4 + 8) |= 1;
        } else {
            *(u32*)(varR4 + 8) &= 0xFFFFFFFEu;
        }
        if (sp8 == arg0) {
            sp8 = varR4;
        }
    } else if (varR52 == 0 && arg0 == (char*)sp8) {
        varR0 = 0;
    }
    char* cur31 = (char*)varR31;
    while (varR0) {
        if (varR52 != (char*)sp8 && (varR52 == 0 || !isRed(varR52))) {
            if (varR30 != 0) {
                char* right = *(char**)(cur31 + 4);
                if (isRed(right)) {
                    setRedBit(right, 0);
                    setRedBit(cur31, 1);
                    fn_1_23B60C(cur31, (void**)&sp8);
                }
                varR52 = *(char**)(*(char**)(cur31 + 4) + 0);
                char* r4 = *(char**)(cur31 + 4);
                if ((varR52 == 0 || !isRed(varR52)) &&
                    (*(char**)(r4 + 4) == 0 || !isRed(*(char**)(r4 + 4)))) {
                    varR52 = cur31;
                    setRedBit(r4, 1);
                    char* pp = parentOf(cur31);
                    varR30 = varR52 == *(char**)pp;
                    cur31 = pp;
                } else {
                    char* rr = *(char**)(r4 + 4);
                    if (rr == 0 || !isRed(rr)) {
                        setRedBit(varR52, 0);
                        setRedBit(r4, 1);
                        fn_1_23B68C(r4, (void**)&sp8);
                    }
                    setRedBit(r4, isRed(cur31));
                    setRedBit(cur31, 0);
                    char* r4right = *(char**)(r4 + 4);
                    setRedBit(r4right, 0);
                    fn_1_23B60C(cur31, (void**)&sp8);
                    varR52 = (char*)sp8;
                }
            } else {
                char* left = *(char**)(cur31 + 0);
                if (isRed(left)) {
                    setRedBit(left, 0);
                    setRedBit(cur31, 1);
                    fn_1_23B68C(cur31, (void**)&sp8);
                }
                varR52 = *(char**)(*(char**)(cur31 + 0) + 0);
                char* l4 = *(char**)(cur31 + 0);
                if ((varR52 == 0 || !isRed(varR52)) &&
                    (*(char**)(l4 + 4) == 0 || !isRed(*(char**)(l4 + 4)))) {
                    varR52 = cur31;
                    setRedBit(l4, 1);
                    char* pp = parentOf(cur31);
                    varR30 = varR52 == *(char**)pp;
                    cur31 = pp;
                } else {
                    if (varR52 == 0 || !isRed(varR52)) {
                        char* l4r = *(char**)(l4 + 4);
                        setRedBit(l4r, 0);
                        setRedBit(l4, 1);
                        fn_1_23B60C(l4, (void**)&sp8);
                    }
                    setRedBit(l4, isRed(cur31));
                    setRedBit(cur31, 0);
                    char* l4left = *(char**)(l4 + 0);
                    setRedBit(l4left, 0);
                    fn_1_23B68C(cur31, (void**)&sp8);
                    varR52 = (char*)sp8;
                }
            }
            continue;
        }
        if (varR52 != 0) {
            setRedBit(varR52, 0);
        }
        break;
    }
}

extern "C" void* fn_1_23B334(void* arg0_, void* arg1_, unsigned char arg2,
                             unsigned char arg3, s32* arg4) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (*(u32*)(arg0 + 0) > 0xFFFFFFFEu) {
        fprintf((void*)((char*)__files + 0xA0), lbl_1_data_34278, __files);
        abort();
    }
    char* node = (char*)fn_1_236CD0(0x10, 0xE);
    if (node + 0xC != 0) {
        *(s32*)(node + 0xC) = *arg4;
    }
    *(s32*)(node + 4) = 0;
    *(s32*)(node + 0) = 0;
    *(u32*)(node + 8) = (u32)arg1 | (*(u32*)(node + 8) & 1);
    if (arg2 != 0) {
        *(char**)(arg1 + 0) = node;
    } else {
        *(char**)(arg1 + 4) = node;
    }
    *(u32*)(arg0 + 0) += 1;
    fn_1_23B41C(node, *(void**)(arg0 + 4));
    if (arg3 != 0) {
        *(char**)(arg0 + 8) = node;
    }
    return node;
}

extern "C" void fn_1_23B41C(void* arg0_, void* arg1_) {
    char* varR31 = (char*)arg0_;
    void* sp8 = arg1_;
    *(u32*)(varR31 + 8) |= 1;
    while (varR31 != (char*)sp8) {
        char* parent = parentOf(varR31);
        if (!isRed(parent)) {
            break;
        }
        char* gp = parentOf(parent);
        char* gpLeft = *(char**)(gp + 0);
        if (parent == gpLeft) {
            char* uncleR = *(char**)(gp + 4);
            if (uncleR != 0 && isRed(uncleR)) {
                setRedBit(parent, 0);
                setRedBit(uncleR, 0);
                char* gp2 = parentOf(parentOf(varR31));
                varR31 = gp2;
                setRedBit(gp2, 1);
            } else {
                if (varR31 == *(char**)(parent + 4)) {
                    varR31 = parent;
                    fn_1_23B60C(varR31, (void**)&sp8);
                }
                char* gp2 = parentOf(varR31);
                setRedBit(gp2, 0);
                char* gp3 = parentOf(gp2);
                setRedBit(gp3, 1);
                fn_1_23B68C(gp3, (void**)&sp8);
            }
        } else if (gpLeft != 0 && isRed(gpLeft)) {
            setRedBit(parent, 0);
            setRedBit(gpLeft, 0);
            char* gp2 = parentOf(parentOf(varR31));
            varR31 = gp2;
            setRedBit(gp2, 1);
        } else {
            if (varR31 == *(char**)(parent + 0)) {
                varR31 = parent;
                fn_1_23B68C(varR31, (void**)&sp8);
            }
            char* gp2 = parentOf(varR31);
            setRedBit(gp2, 0);
            char* gp3 = parentOf(gp2);
            setRedBit(gp3, 1);
            fn_1_23B60C(gp3, (void**)&sp8);
        }
    }
    setRedBit((char*)sp8, 0);
}

extern "C" void fn_1_23B60C(void* arg0_, void** arg1) {
    char* arg0 = (char*)arg0_;
    char* tempR5 = *(char**)(arg0 + 4);
    if (*arg1 == arg0_) {
        *arg1 = tempR5;
    }
    *(char**)(arg0 + 4) = *(char**)(tempR5 + 0);
    char* t4 = *(char**)(tempR5 + 0);
    if (t4 != 0) {
        *(u32*)(t4 + 8) = (u32)arg0 | (*(u32*)(t4 + 8) & 1);
    }
    *(u32*)(tempR5 + 8) =
        (*(u32*)(tempR5 + 8) & ~0xFFFFFFFEu) | (*(u32*)(arg0 + 8) & 0xFFFFFFFEu);
    char* p = parentOf(arg0);
    if (arg0 == *(char**)(p + 0)) {
        *(char**)(p + 0) = tempR5;
    } else {
        *(char**)(p + 4) = tempR5;
    }
    *(char**)(tempR5 + 0) = arg0;
    *(u32*)(arg0 + 8) = (u32)tempR5 | (*(u32*)(arg0 + 8) & 1);
}

extern "C" void fn_1_23B68C(void* arg0_, void** arg1) {
    char* arg0 = (char*)arg0_;
    char* tempR5 = *(char**)(arg0 + 0);
    if (*arg1 == arg0_) {
        *arg1 = tempR5;
    }
    *(char**)(arg0 + 0) = *(char**)(tempR5 + 4);
    char* t4 = *(char**)(tempR5 + 4);
    if (t4 != 0) {
        *(u32*)(t4 + 8) = (u32)arg0 | (*(u32*)(t4 + 8) & 1);
    }
    *(u32*)(tempR5 + 8) =
        (*(u32*)(tempR5 + 8) & ~0xFFFFFFFEu) | (*(u32*)(arg0 + 8) & 0xFFFFFFFEu);
    char* p = parentOf(arg0);
    if (arg0 == *(char**)(p + 0)) {
        *(char**)(p + 0) = tempR5;
    } else {
        *(char**)(p + 4) = tempR5;
    }
    *(char**)(tempR5 + 4) = arg0;
    *(u32*)(arg0 + 8) = (u32)tempR5 | (*(u32*)(arg0 + 8) & 1);
}
