// REL unit .text 0x1BF924..0x1BFA8C + helpers + 0x1BFCA8..0x1BFECC:
//   fn_1_1BF924(arg0, arg1): takes two addref'd copies of
//     *lbl_1_bss_4C070, fn_1_1BFC38(arg0, &copy2), drains the first
//     through fn_8014339C from the fn_801433C0 count down,
//     fn_80143354(first, *arg1), fn_1_1BFBC8(arg0, &copy2), then for
//     each fn_801433D0(*arg1, i) entry passing
//     fn_8005A5AC(entry, *lbl_1_bss_4AA70), walks its +0x10/+0x30
//     sub-entries clearing +0x6D/+0x24 bytes and firing
//     fn_8014F1B4(t3, &ev{2,0,lbl_80242864}, &lbl_80242864, 2, 0)
//     when fn_8005A5AC(sub, *lbl_1_bss_4AACC) and bytes +0x6E/+0x24
//     are set. Ends with fn_1_1BC32C(*arg1), releases, returns 1.
//   fn_1_1BFBC8(fn_1_1BFC38): addref'd arg0+0xC/+0xA4 passed to
//     fn_80143354 (fn_80143378), then released.
//   fn_1_1BFCA8(arg0, idx, nth, dir, excl): nth entry (stride 4 ptr
//     array at arg0+0x10/+0x30/+0x10) walking by dir (1/-1) from idx
//     while passing fn_801486D8 and not equal to any of the four
//     exclusion words at arg0+0x6C unless excl == -1; returns the
//     entry after releasing the local ref, or null.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_4AA70;
extern s32 lbl_1_bss_4AACC;
extern void** lbl_1_bss_4C070;
extern s32 lbl_80242864;
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* p, s32 meta);
void fn_80143354(void* a, void* b);
void fn_80143378(void* a, void* b);
void fn_8014339C(void* a, s32 b);
s32 fn_801433C0(void* a);
void* fn_801433D0(void* a, s32 b);
u8 fn_801486D8(void* a);
void fn_8014F1B4(void* obj, void* ev, void* a, s32 b, void* data);
void fn_1_1BC32C(void* a);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refs = o->refs - 1;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

static inline void addref(RefObj* o) {
    if (o != 0) {
        o->refs = o->refs + 1;
    }
}

struct HolderC {
    u8 pad0[0xC];
    void* fC;  // 0x0C
};

struct InnerList {
    u8 pad0[8];
    s32 count;     // 0x08
    u8 padC[4];
    void** array;  // 0x10
};

struct Inner {
    u8 pad0[0x10];
    InnerList* f10;  // 0x10
};

struct SubEntry {
    u8 pad0[0x10];
    void* f10;  // 0x10
    u8 pad14[0x56];
    u8 b6E;     // 0x6E
    u8 pad6F[0x1C];
    u8 b8C;     // 0x8C (unused here)
};

struct SubInner {
    u8 pad0[0x24];
    u8 b24;  // 0x24
};

extern "C" void fn_1_1BFBC8(HolderC* arg0, void** arg1) {
    RefObj* sp8 = (RefObj*)(*(void**)((char*)*(void**)((char*)arg0 + 0xC) + 0xA4));
    addref(sp8);
    fn_80143354(sp8, *arg1);
    releaseRef(sp8);
}

extern "C" void fn_1_1BFC38(HolderC* arg0, void** arg1) {
    RefObj* sp8 = (RefObj*)(*(void**)((char*)*(void**)((char*)arg0 + 0xC) + 0xA4));
    addref(sp8);
    fn_80143378(sp8, *arg1);
    releaseRef(sp8);
}

extern "C" s32 fn_1_1BF924(void* arg0, void** arg1) {
    RefObj* sp14 = (RefObj*)*lbl_1_bss_4C070;
    addref(sp14);
    RefObj* sp10 = (RefObj*)*lbl_1_bss_4C070;
    addref(sp10);
    RefObj* spC = sp10;
    addref(spC);
    fn_1_1BFC38((HolderC*)arg0, (void**)&spC);
    releaseRef(spC);
    s32 count = fn_801433C0(sp14);
    for (s32 i = 0; i < count; i++) {
        fn_8014339C(sp14, (count - i) - 1);
    }
    fn_80143354(sp14, *arg1);
    RefObj* sp8 = sp10;
    addref(sp8);
    fn_1_1BFBC8((HolderC*)arg0, (void**)&sp8);
    releaseRef(sp8);
    for (s32 i = 0; i < fn_801433C0(*arg1); i++) {
        void* entry = fn_801433D0(*arg1, i);
        if (fn_8005A5AC(entry, (s32)(u32)lbl_1_bss_4AA70) != 0) {
            Inner* inner = (Inner*)((char*)entry + 0x10);
            void* sub = *(void**)((char*)entry + 0x10);
            (void)inner;
            InnerList* list = (InnerList*)((char*)sub + 0x30);
            for (s32 j = 0; j < list->count; j++) {
                SubEntry* se = (SubEntry*)list->array[j];
                if ((fn_8005A5AC(se, lbl_1_bss_4AACC) != 0) && (se->b6E != 0)) {
                    SubInner* si = (SubInner*)se->f10;
                    if (si->b24 != 0) {
                        ((u8*)se)[0x6D] = 0;
                        si->b24 = 0;
                        s32 ev[3];
                        ev[0] = 2;
                        ev[1] = 0;
                        ev[2] = lbl_80242864;
                        fn_8014F1B4(si, ev, &lbl_80242864, 2, 0);
                    }
                }
            }
        }
    }
    fn_1_1BC32C(*arg1);
    releaseRef(sp10);
    releaseRef(sp14);
    return 1;
}

struct FindInner {
    u8 pad0[0x30];
    InnerList* f30;  // 0x30
};

struct FindHolder {
    u8 pad0[0x10];
    FindInner* f10;  // 0x10
    u8 pad14[0x58];
    u32 excl[4];  // 0x6C
};

extern "C" void* fn_1_1BFCA8(FindHolder* arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    FindInner* inner = arg0->f10;
    RefObj* sp8 = 0;
    s32 found = 0;
    s32 step = -1;
    s32 limit = -1;
    s32 count = inner->f30->count;
    if (arg3 != 0) {
        step = 1;
        limit = count;
    }
    if ((arg1 < 0) || (arg1 >= count)) {
        releaseRef(sp8);
        return 0;
    }
    s32 i = arg1;
    for (;;) {
        if (i == limit) {
            releaseRef(sp8);
            return 0;
        }
        RefObj* e = (RefObj*)inner->f30->array[i];
        addref(e);
        releaseRef(sp8);
        sp8 = e;
        s32 ok;
        if (fn_801486D8(e) == 0) {
            ok = 0;
        } else if (arg4 != -1) {
            ok = 1;
            for (s32 j = 0; j < 4; j++) {
                if (j == arg4) {
                    continue;
                }
                if ((void*)arg0->excl[j] == (void*)e) {
                    ok = 0;
                    break;
                }
            }
        } else {
            ok = 1;
        }
        if (ok != 0) {
            if (found == arg2) {
                releaseRef(sp8);
                return sp8;
            }
            found++;
        }
        i += step;
    }
}
