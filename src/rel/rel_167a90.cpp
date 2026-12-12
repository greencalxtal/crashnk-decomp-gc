// REL unit .text 0x167A90..0x16887C: card filename search (fn_1_167AA8,
// wildcard pattern with '*' and '?' over fn_8018B898 file-info records,
// gated on the disk ID), slot-array helpers (fn_1_167A90, fn_1_167CD4),
// the write kick fn_1_167C50, the async completion state machine
// fn_1_167D2C (switch on the state word at +0x30: mount/check at 2,
// create-done at 12, write/read streaming at 13/14, status commit at
// 15, format at 19, no-op completions at 10/16/17/20), the mount
// callback fn_1_168718, and a 12-byte node pool ring fn_1_16874C.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;

typedef void (*Rel167A90Callback)(s32 result, s32 channel);

extern "C" {
extern s32 CARDCheckAsync(s32 channel, Rel167A90Callback cb, void** arg);
extern s32 CARDClose(void* file);
extern s32 CARDFreeBlocks(s32 channel, void* a, void* b);
extern s32 CARDGetSerialNo(s32 channel, void* serial);
extern s32 CARDMountAsync(s32 channel, s32 arg, void (*mountCb)(), Rel167A90Callback cb);
extern s32 CARDSetStatusAsync(s32 channel, s32 index, void* info, Rel167A90Callback cb, void* arg, void** arg2);
extern s32 CARDWriteAsync(void* file, s32 buf, s32 len, s32 offset, Rel167A90Callback cb);
extern const char* DVDGetCurrentDiskID();
extern s32 fn_8018B070(void* file, s32 a, s32 b, s32 c, Rel167A90Callback cb);
extern s32 fn_8018B898(s32 channel, s32 index, void* info);
extern s32 memcmp(const void* a, const void* b, u32 n);
extern void* memcpy(void* dst, const void* src, u32 n);
extern void fn_1_167D2C(s32 result, s32 channel);
extern void fn_1_168718();
}

struct Rel167A90Obj {
    void* f0;
    void* vt;        // 0x04
    u8 f8;           // 0x08
    u8 pad9[3];
    s32 fC;          // 0x0C
    s32 f10;         // 0x10
    u8 pad14[0x18];
    s32 f2C;         // 0x2C
    s32 f30;         // 0x30
    s32 f34;         // 0x34
    s32 f38;         // 0x38
    s32 f3C;         // 0x3C
    s32 f40;         // 0x40
    s32 f44;         // 0x44
    s32 f48;         // 0x48
    u8 pad4C[4];
    s32 f50;         // 0x50
    u32 f54;         // 0x54
    s32 f58;         // 0x58
    s32 f5C;         // 0x5C
    s32 f60;         // 0x60
    s32 f64;         // 0x64
    u8 f68;          // 0x68
    u8 pad69[0x43];
    s32 fAC;         // 0xAC
    u8 fB0;          // 0xB0
    u8 padB1[7];
    s32 fB8;         // 0xB8
    u8 padBC[12];
    s32 fC8;         // 0xC8
    s32 fCC;         // 0xCC
    s32 fD0;         // 0xD0
    s32 fD4;         // 0xD4
};

extern "C" Rel167A90Obj* lbl_1_bss_48EE0;

struct Rel167A90FileInfo {
    u8 pad0[0x2E];
    u8 f2E;              // 0x2E
    u8 pad2F;
    s32 f30;             // 0x30
    u16 f34;             // 0x34
    u16 f36;             // 0x36
    s32 f38;             // 0x38
};

extern "C" Rel167A90FileInfo lbl_1_bss_48EF0;

typedef void (*Rel167A90SlotD0_2)(void*, s32);
typedef void (*Rel167A90SlotD0_3)(void*, s32, void*);
typedef void (*Rel167A90SlotD4_1)(void*);
typedef void (*Rel167A90SlotD4_2)(void*, s32);
typedef void (*Rel167A90SlotD4_3)(void*, s32, void*);
typedef void (*Rel167A90SlotD4_4)(void*, s32, void*, s32);
typedef void (*Rel167A90Slot10)(void*);
typedef void (*Rel167A90Slot6C)(void*, s32, u32);
typedef s32 (*Rel167A90SlotA4)(void*);

#define REL167A90_VT(self) (*(void***)((char*)self + 4))
#define REL167A90_D4_1(self) ((Rel167A90SlotD4_1)REL167A90_VT(self)[0xD4 / 4])(self)
#define REL167A90_D4_3(self, r) ((Rel167A90SlotD4_3)REL167A90_VT(self)[0xD4 / 4])(self, r, &lbl_1_bss_48EE0)

extern "C" s32 fn_1_167A90(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    char* p = (char*)arg0 + arg1 * 4;
    *(s32*)(p + 0xD8) = arg2;
    *(s32*)(p + 0xF8) = arg3;
    return 1;
}

struct Rel167AA8Info {
    char name[0x28];
    u8 disk[4];      // 0x28
    u8 maker[2];     // 0x2C
};

extern "C" s32 fn_1_167AA8(Rel167A90Obj* self, const char* pattern, s32* out, s32 start) {
    const char* diskid = DVDGetCurrentDiskID();
    const char* p;
    const char* s;
    const char* starP;
    const char* starS;
    s32 idx = start;
    s32 r;
    s32 matched;
    Rel167AA8Info info;
    while (idx < 0x7F) {
        r = fn_8018B898(self->fC, idx, &info);
        if (r != 0) {
            if (r == -4) {
                idx++;
                continue;
            }
            return r;
        }
        if (memcmp(info.disk, diskid, 4) != 0 || memcmp(info.maker, diskid + 4, 2) != 0) {
            idx++;
            continue;
        }
        p = pattern;
        s = info.name;
        matched = 0;
        goto loopA;
    starLoop:
        if (*s == 0) {
            while (*p == '*') {
                p++;
            }
            matched = (*p == 0);
            goto done;
        }
        if ((s8)*p == '*') {
            p++;
            if (*p == 0) {
                matched = 1;
                goto done;
            }
            starP = p;
            starS = s + 1;
            goto starLoop;
        }
        if ((s8)*p == (s8)*s || (s8)*p == '?') {
            p++;
            s++;
            goto starLoop;
        }
        s = starS;
        p = starP;
        starS++;
        goto starLoop;
    loopA:
        if ((s8)*s == 0) {
            goto starLoop;
        }
        if ((s8)*p == '*') {
            goto starLoop;
        }
        if ((s8)*p == (s8)*s || (s8)*p == '?') {
            p++;
            s++;
            goto loopA;
        }
        matched = 0;
        goto done;
    done:
        if (matched != 0) {
            *out = idx;
            return 0;
        }
        idx++;
    }
    return -4;
}

extern "C" s32 fn_1_167C50(Rel167A90Obj* self) {
    s32 r;
    if (self->f68 != 0) {
        self->f60 = -self->f5C;
        fn_1_167D2C(self->fC, 0);
        return 0;
    }
    if (self->f60 >= 0) {
        r = CARDWriteAsync((char*)self + 0xB4, self->f58, self->f5C, self->f60, fn_1_167D2C);
        if (r != 0) {
            return r;
        }
        return 0;
    }
    fn_1_167D2C(self->fC, 0);
    return 0;
}

extern "C" void fn_1_167CD4(Rel167A90Obj* self, s8 arg1) {
    s32 i;
    self->fB0 = 1;
    self->f64 = 0;
    self->f68 = (u8)arg1;
    self->f60 = -self->f5C;
    self->fC8 = -1;
    self->fCC = -1;
    self->fD0 = 0;
    self->fD4 = 0;
    for (i = 0; i < 8; i++) {
        *(s32*)((char*)self + 0xD8 + i * 4) = 0;
        *(s32*)((char*)self + 0xF8 + i * 4) = 0;
    }
}

extern "C" void fn_1_167D2C(s32 channel, s32 result) {
    Rel167A90Obj* self = lbl_1_bss_48EE0;
    s32 r;
    switch ((u32)self->f30) {
    case 2:
        switch (self->f34) {
        case 1:
            r = CARDMountAsync(self->fC, self->f2C, fn_1_168718, fn_1_167D2C);
            if (r < 0) {
                self->f30 = -1;
                self->fC = -1;
                self->f10 = -1;
                REL167A90_D4_3(self, r);
                return;
            }
            self->f34 += 1;
            return;
        case 2:
            switch (result) {
            case -6:
            case 0:
                self->f34 += 1;
                r = CARDCheckAsync(self->fC, fn_1_167D2C, (void**)&lbl_1_bss_48EE0);
                if (r == -6) {
                    ((Rel167A90Slot10)REL167A90_VT(self)[0x10 / 4])(self);
                    self->f30 = -1;
                    ((Rel167A90SlotD0_3)REL167A90_VT(self)[0xD0 / 4])(self, 0xA, &lbl_1_bss_48EE0);
                    return;
                }
                if (r < 0) {
                    ((Rel167A90Slot10)REL167A90_VT(self)[0x10 / 4])(self);
                    self->f30 = -1;
                    REL167A90_D4_3(self, r);
                    return;
                }
                break;
            case -13:
                self->f30 = -1;
                REL167A90_D4_1(self);
                return;
            default:
                self->fC = -1;
                self->f10 = -1;
                self->f30 = -1;
                REL167A90_D4_3(self, result);
                return;
            }
            break;
        case 3:
            if (result == -6) {
                ((Rel167A90Slot10)REL167A90_VT(self)[0x10 / 4])(self);
                self->f30 = -1;
                ((Rel167A90SlotD0_3)REL167A90_VT(self)[0xD0 / 4])(self, 0xA, &lbl_1_bss_48EE0);
                goto case3cleanup;
            }
            if (result == 0) {
                result = CARDFreeBlocks(self->fC, (char*)self + 0x40, (char*)self + 0x44);
                if (result == 0) {
                    result = CARDGetSerialNo(self->fC, (char*)self + 0x48);
                    if (result == 0) {
                        self->f30 = 0;
                        return;
                    }
                }
            }
        case3cleanup:
            ((Rel167A90Slot10)REL167A90_VT(self)[0x10 / 4])(self);
            self->f30 = -1;
            REL167A90_D4_3(self, result);
            return;
        }
        break;
    case 12:
        if (result < 0) {
            self->f30 = -1;
            REL167A90_D4_1(self);
            self->fB0 = 0;
            return;
        }
        self->f30 = 0;
        self->fB0 = 1;
        self->f64 = 0;
        self->f68 = 0;
        self->f60 = -self->f5C;
        self->fC8 = -1;
        self->fCC = -1;
        self->fD0 = 0;
        self->fD4 = 0;
        {
            s32 i;
            for (i = 0; i < 8; i++) {
                *(s32*)((char*)self + 0xD8 + i * 4) = 0;
                *(s32*)((char*)self + 0xF8 + i * 4) = 0;
            }
        }
        return;
    case 15:
        if (result == 0) {
            switch (self->f34) {
            case 0:
                if (self->f68 != 0) {
                    result = CARDClose((char*)self + 0xB4);
                    if (result == 0) {
                        self->fB0 = 0;
                        self->f30 = 0;
                    }
                } else {
                    s32 idx = self->fB8;
                    result = fn_8018B898(self->fC, idx, &lbl_1_bss_48EF0);
                    if (result == 0) {
                        s32 i;
                        if (self->fC8 != -1) {
                            lbl_1_bss_48EF0.f38 = self->fC8;
                        }
                        if (self->fD0 != 0) {
                            lbl_1_bss_48EF0.f2E = (u8)((lbl_1_bss_48EF0.f2E & 0xFFFFFFFC) | self->fD0);
                        }
                        if (self->fCC != -1) {
                            lbl_1_bss_48EF0.f30 = self->fCC;
                            lbl_1_bss_48EF0.f2E = (u8)((lbl_1_bss_48EF0.f2E & 0xFFFFFFFB) | self->fD4);
                            for (i = 0; i < 8; i++) {
                                u32 mask = ~(3 << (i * 2));
                                lbl_1_bss_48EF0.f34 = (u16)((lbl_1_bss_48EF0.f34 & mask)
                                    | (*(s32*)((char*)self + 0xD8 + i * 4) << (i * 2)));
                                lbl_1_bss_48EF0.f36 = (u16)((lbl_1_bss_48EF0.f36 & mask)
                                    | (*(s32*)((char*)self + 0xF8 + i * 4) << (i * 2)));
                            }
                        }
                        self->f34 += 1;
                        result = CARDSetStatusAsync(self->fC, idx, &lbl_1_bss_48EF0, fn_1_167D2C, self, (void**)&lbl_1_bss_48EE0);
                    }
                }
                break;
            case 1:
                if (result == 0) {
                    result = CARDClose((char*)self + 0xB4);
                    if (result == 0) {
                        self->fB0 = 0;
                        self->f30 = 0;
                    }
                }
                break;
            }
        }
        if (result != 0) {
            self->fB0 = 0;
            self->f30 = -1;
            ((Rel167A90SlotD4_4)REL167A90_VT(self)[0xD4 / 4])(self, result, &lbl_1_bss_48EE0, 0);
            return;
        }
        break;
    case 20:
        if (result == 0) {
            self->f30 = 0;
            return;
        }
        self->f30 = -1;
        REL167A90_D4_1(self);
        return;
    case 10:
        if (result < 0) {
            self->f30 = -1;
            REL167A90_D4_1(self);
            return;
        }
        self->f30 = 0;
        return;
    case 19:
        if (self->f34 != 0) {
            return;
        }
        if (result == 0) {
            result = CARDGetSerialNo(self->fC, (char*)self + 0x48);
        }
        if (result < 0) {
            ((Rel167A90Slot10)REL167A90_VT(self)[0x10 / 4])(self);
            self->f30 = -1;
            REL167A90_D4_3(self, result);
            return;
        }
        self->f30 = 0;
        return;
    case 16:
        if (result == 0) {
            self->f30 = 0;
            return;
        }
        self->f30 = -1;
        REL167A90_D4_1(self);
        return;
    case 13:
        if (result == 0) {
            s32 avail = self->f64 - self->f60;
            if (avail < self->f5C) {
                u32 n = (u32)(self->f5C - avail);
                if (self->f54 < n) {
                    n = self->f54;
                }
                memcpy((void*)self->f50, (void*)(self->f58 + avail), n);
                ((Rel167A90Slot6C)REL167A90_VT(self)[0x6C / 4])(self, self->f50, n);
                self->f64 += (s32)n;
                self->f50 += (s32)n;
                self->f54 -= n;
                if (self->f54 == 0) {
                    self->f30 = 0;
                    return;
                }
                goto case13reseek;
            }
        case13reseek:
            self->f60 = self->f64;
            result = fn_8018B070((char*)self + 0xB4, self->f58, self->f5C, self->f64, fn_1_167D2C);
            if (result == 0) {
                break;
            }
        }
        self->f30 = -1;
        REL167A90_D4_3(self, result);
        return;
    case 14:
        if (result == 0) {
            s32 diff;
            u32 n;
            if (self->f60 < 0) {
                self->f60 = self->f64;
            }
            diff = self->f64 - self->f60;
            n = self->f54;
            if ((u32)(self->f5C - diff) < n) {
                n = (u32)(self->f5C - diff);
            }
            memcpy((void*)(self->f58 + diff), (void*)self->f50, n);
            self->f64 += (s32)n;
            self->f50 += (s32)n;
            self->f54 -= n;
            if (self->f64 - self->f60 >= self->f5C) {
                s32 r2;
                self->f60 = -self->f5C;
                r2 = CARDWriteAsync((char*)self + 0xB4, self->f58, self->f5C,
                                    self->f64 - ((Rel167A90SlotA4)REL167A90_VT(self)[0xA4 / 4])(self),
                                    fn_1_167D2C);
                if (r2 != 0) {
                    self->f30 = -1;
                    REL167A90_D4_3(self, r2);
                    return;
                }
            }
            if (self->f54 == 0) {
                self->f30 = 0;
                return;
            }
        } else {
            self->f30 = -1;
            REL167A90_D4_1(self);
            return;
        }
        break;
    case 17:
        if (result == 0) {
            self->f30 = 0;
            return;
        }
        self->f30 = -1;
        REL167A90_D4_1(self);
        return;
    default:
        self->f30 = 0;
        break;
    }
}

extern "C" void fn_1_168718() {
    Rel167A90Obj* self = lbl_1_bss_48EE0;
    self->fC = -1;
    self->f10 = -1;
    self->fB0 = 0;
    self->f64 = 0;
}

extern "C" {
extern char lbl_1_data_1E100;
}

struct Rel16874CPool {
    void* f0;        // 0x00 holder
    void* vt;        // 0x04
    void* f8;        // 0x08
    void* fC;        // 0x0C
    void* f10;       // 0x10 allocator holder
    void* f14;       // 0x14 pool base
    void* f18;       // 0x18 head
    void* f1C;       // 0x1C
    void* f20;       // 0x20 head copy
    u32 f24;         // 0x24
    s32 f28;         // 0x28
};

typedef void* (*Rel16874CSlot1C)(void*, u32, void*);

extern "C" Rel16874CPool* fn_1_16874C(Rel16874CPool* self, void* holder) {
    void* allocObj;
    char* base;
    char* node;
    s32 i;
    self->f0 = holder;
    self->vt = &lbl_1_data_1E100;
    self->f8 = 0;
    self->fC = 0;
    self->f10 = holder;
    self->f28 = 3;
    self->f24 = 0;
    allocObj = self->f10;
    base = (char*)((Rel16874CSlot1C)(*(void***)allocObj)[0x1C / 4])(allocObj, (self->f28 + 2) * 0xC, &lbl_1_data_1E100);
    self->f14 = base;
    self->f20 = base;
    *(void**)base = base;
    *(void**)(base + 4) = base;
    self->f18 = self->f20;
    for (i = 1; i < self->f28 + 2; i++) {
        node = base + i * 0xC;
        *(void**)(node) = node + 0xC;
        *(void**)(node + 4) = node - 0xC;
    }
    *(void**)(base + 0x10) = base + self->f28 * 0xC + 0xC;
    *(void**)(base + self->f28 * 0xC + 0xC) = base + 0xC;
    self->f1C = base + 0xC;
    return self;
}
