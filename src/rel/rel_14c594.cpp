// REL unit .text 0x14C594..0x14CC1C: accessors over the object with
// string buffers at +0x6C/+0x8C, a state counter at +0x3C and the word
// arrays restored by fn_1_14CEDC (+0xDC/+0xFC/+0x11C).
//   fn_1_14C594 zeroes the +0x6C buffer, copies +0xAC into it and the
//     second argument into the +0x8C buffer, replaces every occurrence
//     of the lbl_1_data_1D218 string in both with a space and returns 1.
//   fn_1_14C64C returns fn_1_145170(self) + 1.
//   fn_1_14C670: for mode 0 computes a size from +0xCC/+0xD0, the
//     +0xFC array (8 entries counted by +0xD4) and +0x13C; else
//     forwards to fn_1_1451A0(self, mode-1).
//   fn_1_14C714 / fn_1_14C748 use the same mode-0 shortcut (return 1)
//     forwarding to fn_1_1451D0 / fn_1_145200.
//   fn_1_14C77C copies lbl_1_data_1D21C for mode 0, else forwards to
//     fn_1_1452C4. fn_1_14C7C0 clears +0x3C for mode 0, else forwards
//     to fn_1_1453A0. fn_1_14C9F0 clears +0x3C and returns its third
//     argument for mode 0, else forwards to fn_1_1453D8.
//   fn_1_14C7FC / fn_1_14CA2C run the +0x3C state machine writing a
//     (pointer, size) pair to their output arguments, retrying with
//     the next state while the data for the current state is missing;
//     fn_1_14C7FC also drives the +0x1C object's methods.
//   fn_1_14CB80 stores its argument at +0x50, sets +0x4C to 1, builds
//     a 0x10-byte node (lbl_1_data_1D328 chain, 0xFF at +0xC) through
//     the allocator at self+0, installs it at +0xC and returns 1.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1D218;
extern char lbl_1_data_1D21C;
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D328;
void* memset(void* dst, int value, unsigned long size);
char* strstr(const char* haystack, const char* needle);
void* fn_1_13A368(char* dst, const char* src, int size);
int fn_1_145170(void* self);
int fn_1_1451A0(void* self, int mode);
int fn_1_1451D0(void* self, int mode);
int fn_1_145200(void* self, int mode);
void* fn_1_1452C4(void* self, int mode, void* a, int b);
int fn_1_1453A0(void* self, int mode);
int fn_1_145410(void* self, int mode, void* out1, void* out2);
void* fn_1_1453D8(void* self, int mode, void* arg);
int fn_1_145464(void* self, int mode, void* out1, void* out2);
void fn_1_167960(void* obj);
void fn_1_167A84(void* obj, void* arg);
void fn_1_1679EC(void* obj);
void fn_1_167A78(void* obj, int mode);
void fn_1_167A90(void* obj, int idx, void* a, void* b);
}

struct Rel14C594Self {
    u8 pad0[0x3C];
    u32 f3C;                // 0x3C
    u8 pad40[0x6C - 0x40];
    char buf6C[0x20];       // 0x6C
    char buf8C[0x20];       // 0x8C
    char bufAC[0x20];       // 0xAC
    void* fCC;              // 0xCC
    void* fD0;              // 0xD0
    u32 fD4;                // 0xD4
    void* fD8;              // 0xD8
    u32 arrDC[8];           // 0xDC
    u32 arrFC[8];           // 0xFC
    u32 arr11C[8];          // 0x11C
    void* f13C;             // 0x13C
};

struct Rel14C594Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

extern "C" int fn_1_14C594(Rel14C594Self* self, const char* src) {
    memset(self->buf6C, 0, 0x40);
    fn_1_13A368(self->buf6C, self->bufAC, 0x40);
    fn_1_13A368(self->buf8C, src, 0x20);
    char* found;
    while ((found = strstr(self->buf6C, &lbl_1_data_1D218)) != 0) {
        *found = 0x20;
    }
    while ((found = strstr(self->buf8C, &lbl_1_data_1D218)) != 0) {
        *found = 0x20;
    }
    return 1;
}

extern "C" int fn_1_14C64C(void* self) {
    return fn_1_145170(self) + 1;
}

extern "C" int fn_1_14C670(Rel14C594Self* self, int mode) {
    if (mode != 0) {
        return fn_1_1451A0(self, mode - 1);
    }
    int size = 0x40;
    if (self->fCC != 0) {
        if (self->fD0 == 0) {
            size = 0x1840;
        } else {
            size = 0xE40;
        }
    }
    int count = (int)self->fD4;
    for (int i = 0; i < count; i++) {
        int next = size + 0x400;
        if (self->arrFC[i] == 2) {
            next = size + 0x800;
        }
        size = next;
    }
    if (self->f13C != 0) {
        size += 0x200;
    }
    return size;
}

extern "C" int fn_1_14C714(void* self, int mode) {
    if (mode == 0) {
        return 1;
    }
    return fn_1_1451D0(self, mode - 1);
}

extern "C" int fn_1_14C748(void* self, int mode) {
    if (mode == 0) {
        return 1;
    }
    return fn_1_145200(self, mode - 1);
}

extern "C" void* fn_1_14C77C(void* self, int mode, char* dst, int size) {
    if (mode == 0) {
        return fn_1_13A368(dst, &lbl_1_data_1D21C, size);
    }
    return fn_1_1452C4(self, mode - 1, dst, size);
}

extern "C" int fn_1_14C7C0(Rel14C594Self* self, int mode) {
    if (mode == 0) {
        self->f3C = 0;
        return 1;
    }
    return fn_1_1453A0(self, mode - 1);
}

extern "C" int fn_1_14C7FC(Rel14C594Self* self, int mode, void** out1, u32* out2) {
    if (mode != 0) {
        return fn_1_145410(self, mode - 1, out1, out2);
    }
    for (;;) {
        int state = (int)self->f3C;
        self->f3C = (u32)(state + 1);
        void* obj = *(void**)((char*)self + 0x1C);
        switch (state) {
        case 0: {
            char buf[0x40];
            void** vt = *(void***)((char*)self + 4);
            ((void (*)(void*, void*, int))vt[0x19])(self, buf, 0x40);
            ((void (*)(void*, void*, int))vt[0x7])(self, buf, 0x40);
            fn_1_167960(obj);
            fn_1_167A84(obj, self->fD8);
            *out1 = self->buf6C;
            *out2 = 0x40;
            return 1;
        }
        case 1: {
            fn_1_1679EC(obj);
            if (self->fCC == 0) {
                continue;
            }
            if (self->fD0 == 0) {
                fn_1_167A78(obj, 2);
                *out1 = self->fCC;
                *out2 = 0x1800;
            } else {
                fn_1_167A78(obj, 1);
                *out1 = self->fCC;
                *out2 = 0xC00;
            }
            return 1;
        }
        case 2: {
            if (self->fCC == 0 || self->fD0 == 0) {
                continue;
            }
            *out1 = self->fD0;
            *out2 = 0x200;
            return 1;
        }
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10: {
            int index = state - 3;
            if (index >= (int)self->fD4) {
                continue;
            }
            char* entryBase = (char*)self + index * 4;
            fn_1_167A90(obj, index, *(void**)(entryBase + 0xFC), *(void**)(entryBase + 0x11C));
            *out1 = *(void**)(entryBase + 0xDC);
            *out2 = 0x400;
            if (*(u32*)(entryBase + 0xFC) == 2) {
                *out2 <<= 1;
            }
            return 1;
        }
        case 11: {
            if (self->f13C == 0) {
                continue;
            }
            *out1 = self->f13C;
            *out2 = 0x200;
            return 1;
        }
        default:
            return 0;
        }
    }
}

extern "C" void* fn_1_14C9F0(Rel14C594Self* self, int mode, void* arg) {
    if (mode == 0) {
        self->f3C = 0;
        return arg;
    }
    return fn_1_1453D8(self, mode - 1, arg);
}

extern "C" int fn_1_14CA2C(Rel14C594Self* self, int mode, void** out1, u32* out2) {
    if (mode != 0) {
        return fn_1_145464(self, mode - 1, out1, out2);
    }
    for (;;) {
        int state = (int)self->f3C;
        self->f3C = (u32)(state + 1);
        switch (state) {
        case 0: {
            *out1 = self->buf6C;
            *out2 = 0x40;
            return 1;
        }
        case 1: {
            if (self->fCC == 0) {
                continue;
            }
            if (self->fD0 == 0) {
                *out1 = self->fCC;
                *out2 = 0x1800;
            } else {
                *out1 = self->fCC;
                *out2 = 0xC00;
            }
            return 1;
        }
        case 2: {
            if (self->fCC == 0 || self->fD0 == 0) {
                continue;
            }
            *out1 = self->fD0;
            *out2 = 0x200;
            return 1;
        }
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10: {
            int index = state - 3;
            if (index >= (int)self->fD4) {
                continue;
            }
            char* entryBase = (char*)self + index * 4;
            *out1 = *(void**)(entryBase + 0xDC);
            *out2 = 0x400;
            if (*(u32*)(entryBase + 0xFC) == 2) {
                *out2 <<= 1;
            }
            return 1;
        }
        case 11: {
            if (self->f13C == 0) {
                continue;
            }
            *out1 = self->f13C;
            *out2 = 0x200;
            return 1;
        }
        default:
            return 0;
        }
    }
}

extern "C" int fn_1_14CB80(void* self, void* arg) {
    *(void**)((char*)self + 0x50) = arg;
    *(u32*)((char*)self + 0x4C) = 1;
    TwinAllocator* a = *(TwinAllocator**)self;
    Rel14C594Node* node = (Rel14C594Node*)a->alloc(0x10);
    if (node != 0) {
        node->owner = a;
        node->vt = &lbl_1_data_1C858;
        node->vt = &lbl_1_data_1C844;
        node->vt = &lbl_1_data_1D328;
        node->f8 = self;
        node->fC = 0xFF;
    }
    *(Rel14C594Node**)((char*)self + 0xC) = node;
    return 1;
}
