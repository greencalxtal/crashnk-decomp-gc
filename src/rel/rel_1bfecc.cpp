// REL unit .text 0x1BFECC..0x1C35D4 (GUI screen registry builders):
//   fn_1_1BFECC(screen): zeroes the fn_1_1A2A14 byte buffer (count =
//     *(fn_1_1A29F0()+8)/4), registers it via fn_1_1C35F4(screen,
//     &fn_1_1BDBC0, &sp8), chains fn_1_1A2A68 objects with
//     fn_80112E94/fn_1_1C4D7C, then walks buffer entries (stride
//     0x10) raising thresholds (0x10/0xA defaults, arg0+0x2C/+0x30/
//     +0x34/+0x38 signed -> 7/7/7/6) against
//     *(fn_8013672C(entry0,0)+0xC)+8, firing fn_1_1CF1E4/
//     fn_1_1D2BE4/fn_1_1D36D8/fn_1_1B011C and E94/C4D7C chains;
//     tail flushes pending thresholds + fn_1_1D480C(*53058,cur,
//     arg0+0x34) + fn_1_1CABD0(*4FD8C,cur).
//   fn_1_1C014C(owner, id): index of id in the (+0x10)+0x30 list,
//     else -1.
//   fn_1_1C0194(owner, name): first fn_801433D0 entry passing
//     fn_8005A5AC(entry, *4AA70) with strcmp(entry+0x38, name)==0.
//   fn_1_1C022C(owner, idx): idx-th A5AC-passing entry.
//   fn_1_1C02C0(owner, id, value): id==0 -> fn_8014B264(
//     *(fn_8014880C(owner)+0xC), 0); else dummy search, then
//     slot-0x78 swap of value into *(owner+0x34)+0xC +0x10 and
//     fn_8014B264(..., id).
//   fn_1_1C0380(owner): owner+0x24==1 -> value from (+0x10)+0x30
//     list at arg0+0x28; zero -> B264(...,0), else slot-0x78 swap
//     of arg0+0x2C + B264(...,value); then fn_1_1C35F4(owner+0x18,
//     &fn_1_1BDAAC, 0); always owner+0x24=0, fn_1_1BE8E4(owner).
//   fn_1_1C048C(owner, node): fn_1_1E3C4C(owner,node); gated on
//     node+8 == lbl_80242864, owner+0x34, *(owner+0x34+0x28):
//     text = fn_1_1BAB18(sel, 0x200) (sel picks +0x54/+0x44 by
//     owner+8 byte +0x24), dyn = fn_1_1B18D4(text),
//     dyn2 = fn_1_1B196C(text), fn_1_1B8EB8(text);
//     fn_1_1E39E8(owner+0x34, dyn); fn_8014E830(*(owner+0x34+8),
//     vec(dyn2+0,+0xC), vec(dyn2+8,+4)).
//   fn_1_1C0594(owner, node, tex, path, leaf): pops pool objects
//     (502AC+0x1E4/0x1F8/0x20C/0x220[/0x234/0x248/0x248]),
//     sp20+0x2C = node, fn_1_1E4350(sp20, fn_1_F765C(path)),
//     fn_1_1E4284(sp20, "nothing", 0, 1.0f), fn_80144ADC(sp1C,
//     sp20), assign tex into sp1C+0xC, pushes *(fn_1_F765C(path)
//     +0x14) list into sp18+0x20 via fn_8005B9F8, slot74(sp14,0)
//     push, optional leaf chain (E94 x3 + assign +0x70 of arg4),
//     fn_1_1A23D0(sp1C, bank, sp18, sp1C+0x10, node+0x18),
//     fn_1_1E3DB0, float-1.0 slot-0x54 stamp, A5AC(*55818/*4ABB4/
//     *4AB58) assign to owner+0x30/+0x34/+0x38.
//   fn_1_1C11E0(owner, node, tex): like C0594 (pools
//     0x25C/0x270/0x284/0x20C/0x298/0x220/0x2AC) with
//     fn_8014E830(sp28, node+0x2C, node+0x3C),
//     fn_1_1A2AF4 scaling, fn_8014E7E4, and fn_80144990 colour
//     build (default tex from node+0x1C via fn_1_1A0D5C).
//   fn_1_1C1FC0(owner, node): pools 0x270/0x20C[/0x220]/0x2FC/
//     0x310; addrefs (*4C070+0xC) list, fn_8002878C(sp14+0x20,
//     count, array), fn_1_1C483C(spC, node+0x20),
//     fn_80144ADC(sp18, spC), assign sp8 into sp18+0xC, then
//     A23D0/E3DB0/A5AC-assign tail like C0594.
//   fn_1_1C28D4(out, src): pops 0x108/0x130/0x144/0xB8, copies
//     non-zero src+0x28/+0x2C/+0x30 into sp24, delegates to
//     C11E0/C0594/C1FC0, register chain via fn_1_1A5C84, copies
//     src fields +0x24..+0x6E (bytes at +0x6C/+0x6E) into sp24,
//     *out = sp24 (+addref), releases locals.
//   fn_1_1C30BC(owner, limit) / fn_1_1C33A4(owner, idx): search/
//     remap helpers over the (+0x10)+0x30 id list (fields +0x34/
//     +0x38/+0x40/+0x44), slot-0x78 swap + fn_8014B264 apply;
//     C30BC also clamps owner+0x38/+0x44 and replays
//     fn_80150FCC/fn_80151084.
//   fn_1_1C3558(owner): fn_8014AFAC(owner); assign owner+0x24
//     into *(owner+8)+0xC (addref/release).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// igRef pool locals and scheduling/register allocation differ
// (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct Pool {
    s32 cap;      // 0x00
    s32 idx;      // 0x04
    u8 pad08[4];
    RefObj** arr; // 0x0C
};

extern "C" {
extern void* lbl_1_bss_4AA70;
extern void* lbl_1_bss_4AB58;
extern void* lbl_1_bss_4ABB4;
extern void* lbl_1_bss_4C070;
extern void* lbl_1_bss_4FD8C;
extern void* lbl_1_bss_502AC;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_55818;
extern u32 lbl_80242864;
extern char lbl_1_data_25684[];
extern f32 lbl_1_rodata_170F0;
extern f32 lbl_1_rodata_17118;
void fn_1_1BDAAC();
void fn_1_1BDBC0();
void* fn_1_1A29F0();
void* fn_1_1A2A14();
void* fn_1_1A2A38();
void* fn_1_1A2A68();
void fn_1_1A2AF4(f32* a, f32* b);
void fn_1_1A5C84(void** a, void** b, void** c, void** d);
void fn_1_1A0D5C(void* a, s32* b);
void fn_1_1A23D0(void* a, void* b, void* c, void* d, s32 e);
char* fn_1_1BAB18(void* a, s32 b);
void* fn_1_1B18D4(char* a);
void* fn_1_1B196C(char* a);
void fn_1_1B8EB8(void* a);
void fn_1_1BE8E4(void* a);
void fn_1_1B011C(void* a);
void fn_1_1C35F4(void* a, void* b, void* c);
void fn_1_1C4D7C(void* a);
void fn_1_1C483C(void* a, void* b);
void fn_1_1CABD0(void* a, void* b);
void fn_1_1CF1E4(void* a, s32 b);
void fn_1_1D2BE4(void* a);
s32 fn_1_1D36D8(void* a, s32 b);
void fn_1_1D480C(void* a, void* b, s32 c);
void* fn_1_F765C(void* a);
void fn_1_1E39E8(void* a, void* b);
void fn_1_1E3C4C(void* a, void* b);
void fn_1_1E3DB0(void* a, void* b);
void fn_1_1E4284(void* a, char* b, s32 c, f32 d);
void fn_1_1E4350(void* a, void* b);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* a, void* b);
void fn_8005B9F8(void* a, void* b);
void fn_8002878C(void* a, s32 b, void* c);
s32 fn_801433C0(void* a);
void* fn_801433D0(void* a, s32 b);
void fn_80144ADC(void* a, void* b);
void fn_80144990(void* a, s32 b, s32 c, s32 d, void* e);
s32 strcmp(const char* a, const char* b);
void fn_80112E94(void* a, void* b);
void* fn_8013672C(void* a, s32 b);
void* fn_8014880C(void* a);
void fn_8014AFAC(void* a);
void fn_8014B264(void* a, u32 b);
void fn_8014E7E4(void* a, void* b);
void fn_8014E830(void* a, void* b, void* c);
void fn_80150FCC(void* a, u32 b);
void fn_80151084(void* a, s32 b);
}

static inline s32 W32(void* p, s32 off) { return *(s32*)((char*)p + off); }
static inline void* WPtr(void* p, s32 off) { return *(void**)((char*)p + off); }
static inline f32 WF(void* p, s32 off) { return *(f32*)((char*)p + off); }
static inline void setW(void* p, s32 off, s32 v) { *(s32*)((char*)p + off) = v; }

static inline void refAdd(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs + 1;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void assignRef(void** slot, void* nv) {
    refAdd((RefObj*)nv);
    refRelease((RefObj*)*slot);
    *slot = nv;
}

static inline RefObj* popPool(s32 off) {
    void* b = lbl_1_bss_502AC;
    if (b == 0) {
        return 0;
    }
    Pool* pool = (Pool*)((char*)b + off);
    RefObj* result = 0;
    s32 idx = pool->idx;
    if (idx < pool->cap) {
        pool->idx = idx + 1;
        result = pool->arr[idx];
        refAdd(result);
    } else {
        for (s32 i = 0; i < pool->cap; i++) {
            RefObj* e = pool->arr[i];
            if ((RefObj*)e != 0 && (s32)(e->refs & 0x7FFFFF) == 1) {
                refAdd(e);
                result = e;
                break;
            }
        }
    }
    return result;
}

static inline void slotCall(void* o, s32 slot, s32 arg) {
    void** vt = *(void***)o;
    ((void (*)(void*, s32))vt[slot / 4])(o, arg);
}

static inline void slot78(void* o) {
    void** vt = *(void***)o;
    ((void (*)(void*))vt[0x78 / 4])(o);
}

static inline void stampFloats(void* t) {
    f32 one = lbl_1_rodata_170F0;
    if (WF(t, 0x18) == one) {
        *(f32*)((char*)t + 0x18) = one;
        *(f32*)((char*)t + 0x1C) = one;
        *(f32*)((char*)t + 0x20) = one;
        *(f32*)((char*)t + 0x24) = one;
        void** vt = *(void***)t;
        ((void (*)(void*))vt[0x54 / 4])(t);
    }
}

static inline void assignByMeta(void* owner, void* t, RefObj* src) {
    if (fn_8005A5AC(t, lbl_1_bss_55818) != 0) {
        assignRef((void**)((char*)owner + 0x30), src);
    } else if (fn_8005A5AC(t, lbl_1_bss_4ABB4) != 0) {
        assignRef((void**)((char*)owner + 0x34), src);
    } else if (fn_8005A5AC(t, lbl_1_bss_4AB58) != 0) {
        assignRef((void**)((char*)owner + 0x38), src);
    }
}

static inline s32 findIdx(void* owner10, u32 val) {
    void* c = WPtr(owner10, 0x30);
    s32 n = W32(c, 8);
    for (s32 i = 0; i < n; i++) {
        if ((u32)((void**)WPtr(c, 0x10))[i] == val) {
            return i;
        }
    }
    return -1;
}

extern "C" void fn_1_1BFECC(void* arg0) {
    void* root = fn_1_1A29F0();
    char* sp8 = (char*)fn_1_1A2A14();
    s32 spC = W32(root, 8) / 4;
    void* t18 = fn_1_1A2A38();
    for (s32 i = 0; i < spC; i++) {
        sp8[i] = 0;
    }
    fn_1_1C35F4(arg0, (void*)fn_1_1BDBC0, &sp8);
    fn_1_1C4D7C(t18);
    void* t1 = fn_1_1A2A68();
    fn_1_1C4D7C(t1);
    void* t2 = fn_1_1A2A68();
    fn_80112E94(t18, t2);
    void* cur = fn_1_1A2A68();

    s32 th2C = (W32(arg0, 0x2C) >= 0) ? 7 : 0x10;
    s32 th30 = (W32(arg0, 0x30) >= 0) ? 7 : 0x10;
    s32 th34 = (W32(arg0, 0x34) >= 0) ? 7 : 0x10;
    s32 th38 = (W32(arg0, 0x38) >= 0) ? 6 : 0x10;
    s32 thD8 = 0xA;

    s32 off = 0;
    for (s32 i = 0; i < spC; i++) {
        if ((u8)sp8[i] != 0) {
            void* entry = (char*)WPtr(root, 0x10) + off;
            void* e0 = WPtr(entry, 0);
            void* e4 = WPtr(entry, 4);
            void* e8 = WPtr(entry, 8);
            void* eC = WPtr(entry, 0xC);
            void* ko = fn_8013672C(e0, 0);
            s32 key = W32(WPtr(ko, 0xC), 8);
            if (key >= th2C) {
                fn_1_1CF1E4(cur, W32(arg0, 0x2C));
                th2C = 0x10;
            }
            if (key >= th30) {
                fn_1_1D2BE4(cur);
                th30 = 0x10;
            }
            if ((key >= thD8) && (fn_1_1D36D8(cur, 0) != 0)) {
                thD8 = 0x10;
            }
            if (key >= th38) {
                fn_1_1B011C(cur);
                th38 = 0x10;
            }
            fn_80112E94(cur, e4);
            fn_1_1C4D7C(e4);
            fn_80112E94(e4, e8);
            fn_1_1C4D7C(e8);
            fn_80112E94(e8, eC);
        }
        off += 0x10;
    }
    if (th2C < 0x10) {
        fn_1_1CF1E4(cur, W32(arg0, 0x2C));
    }
    if (th30 < 0x10) {
        fn_1_1D2BE4(cur);
    }
    if (thD8 < 0x10) {
        fn_1_1D36D8(cur, 1);
    }
    if (th34 < 0x10) {
        fn_1_1D480C(lbl_1_bss_53058, cur, W32(arg0, 0x34));
    }
    if (th38 < 0x10) {
        fn_1_1B011C(cur);
    }
    fn_1_1CABD0(lbl_1_bss_4FD8C, cur);
}

extern "C" s32 fn_1_1C014C(void* arg0, u32 arg1) {
    void* o10 = WPtr(arg0, 0x10);
    void* c = WPtr(o10, 0x30);
    s32 n = W32(c, 8);
    for (s32 i = 0; i < n; i++) {
        if ((u32)((void**)WPtr(c, 0x10))[i] == arg1) {
            return i;
        }
    }
    return -1;
}

extern "C" void* fn_1_1C0194(void* arg0, const char* arg1) {
    s32 count = fn_801433C0(arg0);
    for (s32 i = 0; i < count; i++) {
        void* o = fn_801433D0(arg0, i);
        if ((fn_8005A5AC(o, lbl_1_bss_4AA70) != 0) && (strcmp((const char*)((char*)o + 0x38), arg1) == 0)) {
            return o;
        }
    }
    return 0;
}

extern "C" void* fn_1_1C022C(void* arg0, s32 arg1) {
    s32 count = fn_801433C0(arg0);
    s32 found = 0;
    for (s32 i = 0; i < count; i++) {
        void* o = fn_801433D0(arg0, i);
        if (fn_8005A5AC(o, lbl_1_bss_4AA70) != 0) {
            if (found == arg1) {
                return o;
            }
            found++;
        }
    }
    return 0;
}

#ifdef PORT
extern "C" void fn_1_1C02C0(void* arg0, u32 arg1, s32 arg2) {
    if (arg1 == 0) {
        fn_8014B264(WPtr(fn_8014880C(arg0), 0xC), 0);
        return;
    }
    void* o10 = WPtr(arg0, 0x10);
    (void)findIdx(o10, arg1);
    void* p34 = *(void**)((char*)arg0 + 0x34);
    void* t = p34 ? *(void**)((char*)p34 + 0xC) : 0;
    if (t == 0) return;
    s32 old = W32(t, 0x10);
    setW(t, 0x10, arg2);
    slot78(t);
    setW(t, 0x10, old);
    {
        void* h = fn_8014880C(arg0);
        if (h) fn_8014B264(WPtr(h, 0xC), arg1);
    }
}
#else
extern "C" void fn_1_1C02C0(void* arg0, u32 arg1, s32 arg2) {
    if (arg1 == 0) {
        fn_8014B264(WPtr(fn_8014880C(arg0), 0xC), 0);
        return;
    }
    void* o10 = WPtr(arg0, 0x10);
    (void)findIdx(o10, arg1);
    void* t = WPtr(WPtr(arg0, 0x34), 0xC);
    s32 old = W32(t, 0x10);
    setW(t, 0x10, arg2);
    slot78(t);
    setW(t, 0x10, old);
    fn_8014B264(WPtr(fn_8014880C(arg0), 0xC), arg1);
}
#endif

#ifdef PORT
extern "C" void fn_1_1C0380(void* arg0) {
    if (W32(arg0, 0x24) == 1) {
        void* o10 = WPtr(arg0, 0x10);
        void* c = o10 ? WPtr(o10, 0x30) : 0;
        void* c10 = c ? WPtr(c, 0x10) : 0;
        u32 val = c10 ? (u32)((void**)c10)[W32(arg0, 0x28)] : 0;
        if (val == 0) {
            void* h = fn_8014880C(arg0);
            if (h) fn_8014B264(WPtr(h, 0xC), 0);
        } else {
            (void)findIdx(o10, val);
            void* p34 = *(void**)((char*)arg0 + 0x34);
            void* t = p34 ? *(void**)((char*)p34 + 0xC) : 0;
            if (t != 0) {
                s32 old = W32(t, 0x10);
                setW(t, 0x10, W32(arg0, 0x2C));
                slot78(t);
                setW(t, 0x10, old);
            }
            void* h = fn_8014880C(arg0);
            if (h) fn_8014B264(WPtr(h, 0xC), val);
        }
        fn_1_1C35F4(WPtr(arg0, 0x18), (void*)fn_1_1BDAAC, 0);
    }
    setW(arg0, 0x24, 0);
    fn_1_1BE8E4(arg0);
}
#else
extern "C" void fn_1_1C0380(void* arg0) {
    if (W32(arg0, 0x24) == 1) {
        void* o10 = WPtr(arg0, 0x10);
        void* c = WPtr(o10, 0x30);
        u32 val = (u32)((void**)WPtr(c, 0x10))[W32(arg0, 0x28)];
        if (val == 0) {
            fn_8014B264(WPtr(fn_8014880C(arg0), 0xC), 0);
        } else {
            (void)findIdx(o10, val);
            void* t = WPtr(WPtr(arg0, 0x34), 0xC);
            s32 old = W32(t, 0x10);
            setW(t, 0x10, W32(arg0, 0x2C));
            slot78(t);
            setW(t, 0x10, old);
            fn_8014B264(WPtr(fn_8014880C(arg0), 0xC), val);
        }
        fn_1_1C35F4(WPtr(arg0, 0x18), (void*)fn_1_1BDAAC, 0);
    }
    setW(arg0, 0x24, 0);
    fn_1_1BE8E4(arg0);
}
#endif

extern "C" void fn_1_1C048C(void* arg0, void* arg1) {
    fn_1_1E3C4C(arg0, arg1);
    if (((u32)W32(arg1, 8) == lbl_80242864) && (WPtr(arg0, 0x34) != 0)) {
        void* t30 = WPtr(arg0, 0x34);
        if (W32(t30, 0x28) == 0) {
            return;
        }
        void* o8 = WPtr(arg0, 8);
        void* base = WPtr(o8, 0x20);
        void* child = WPtr(base, 0x2C);
        s32 sel;
        if (*(u8*)((char*)o8 + 0x24) != 0) {
            sel = W32(child, 0x54);
        } else {
            sel = W32(child, 0x44);
        }
        char* text = fn_1_1BAB18((void*)(u32)sel, 0x200);
        void* dyn = fn_1_1B18D4(text);
        void* dyn2 = fn_1_1B196C(text);
        fn_1_1B8EB8(text);
        if (dyn != 0) {
            fn_1_1E39E8(t30, dyn);
        }
        if (dyn2 != 0) {
            f32 sp10[2];
            f32 sp8v[2];
            sp8v[0] = WF(dyn2, 8);
            sp8v[1] = WF(dyn2, 4);
            sp10[0] = WF(dyn2, 0);
            sp10[1] = WF(dyn2, 0xC);
            fn_8014E830(WPtr(t30, 8), sp10, sp8v);
        }
    }
}

extern "C" void fn_1_1C0594(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4) {
    RefObj* sp20 = popPool(0x1E4);
    setW(sp20, 0x2C, (s32)arg1);
    void* t = fn_1_F765C(arg3);
    fn_1_1E4350(sp20, t);
    fn_1_1E4284(sp20, lbl_1_data_25684, 0, lbl_1_rodata_170F0);

    RefObj* sp1C = popPool(0x1F8);
    fn_80144ADC(sp1C, sp20);
    assignRef((void**)((char*)sp1C + 0xC), arg2);

    RefObj* sp18 = popPool(0x20C);
    void* bank = WPtr(sp20, 8);

    void* holder = WPtr(t, 0x14);
    s32 hn = W32(holder, 8);
    for (s32 i = 0; i < hn; i++) {
        fn_8005B9F8(WPtr(sp18, 0x20), ((void**)WPtr(holder, 0x10))[i]);
    }

    RefObj* sp14 = popPool(0x220);
    slotCall(sp14, 0x74, 0);
    fn_8005B9F8(WPtr(sp18, 0x20), sp14);

    if ((arg4 != 0) && (W32(arg4, 0x30) != 0)) {
        RefObj* sp10 = popPool(0x234);
        RefObj* spC = popPool(0x248);
        RefObj* sp8 = popPool(0x248);
        fn_80112E94(sp10, spC);
        fn_80112E94(spC, sp8);
        fn_80112E94(sp8, bank);
        bank = sp10;
        assignRef((void**)((char*)arg4 + 0x70), sp10);
        refRelease(sp8);
        refRelease(spC);
        refRelease(sp10);
    }

    fn_1_1A23D0(sp1C, bank, sp18, WPtr(sp1C, 0x10), W32(arg1, 0x18));
    fn_1_1E3DB0(arg0, sp1C);
    void* t8 = WPtr(sp1C, 8);
    stampFloats(t8);
    assignByMeta(arg0, t8, sp1C);

    refRelease(sp14);
    refRelease(sp18);
    refRelease(sp1C);
    refRelease(sp20);
}

extern "C" void fn_1_1C11E0(void* arg0, void* arg1, void* arg2) {
    RefObj* sp28 = popPool(0x25C);
    fn_8014E830(sp28, (char*)arg1 + 0x2C, (char*)arg1 + 0x3C);
    f32 f34 = WF(arg1, 0x34);
    f32 f38 = WF(arg1, 0x38);
    f32 sp30 = f38 - WF(arg1, 0x28);
    f32 sp2C = f34 - WF(arg1, 0x24);
    fn_1_1A2AF4(&sp2C, &sp30);
    fn_8014E7E4(sp28, &sp2C);

    RefObj* sp24 = popPool(0x270);
    fn_80144ADC(sp24, sp28);

    RefObj* sp20 = (RefObj*)arg2;
    if (sp20 != 0) {
        refAdd(sp20);
    }
    if (sp20 == 0) {
        RefObj* sp1C = popPool(0x284);
        s32 col = 0;
        fn_1_1A0D5C((char*)arg1 + 0x1C, &col);
        u32 c = (u32)col;
        f32 scale = lbl_1_rodata_17118;
        f32 vec[4];
        vec[0] = (f32)(u8)c * scale;
        vec[1] = (f32)(u8)(c >> 8) * scale;
        vec[2] = (f32)(u8)(c >> 16) * scale;
        vec[3] = (f32)(u8)(c >> 24) * scale;
        fn_80144990(sp1C, 0, 0, 0, vec);
        fn_80144990(sp1C, 0, 1, 0, vec);
        fn_80144990(sp1C, 1, 0, 0, vec);
        fn_80144990(sp1C, 1, 1, 0, vec);
        fn_80144990(sp1C, 0, 0, 1, vec);
        if (sp1C != 0) {
            refAdd(sp1C);
        }
        refRelease(sp20);
        sp20 = sp1C;
        refRelease(sp1C);
    }
    assignRef((void**)((char*)sp24 + 0xC), sp20);

    RefObj* sp14 = popPool(0x20C);
    void* bank = WPtr(sp28, 8);

    RefObj* sp10 = popPool(0x298);
    slotCall(sp10, 0x74, 1);
    fn_8005B9F8(WPtr(sp14, 0x20), sp10);

    RefObj* spC = popPool(0x220);
    slotCall(spC, 0x74, *(u8*)((char*)arg1 + 0x48));
    fn_8005B9F8(WPtr(sp14, 0x20), spC);

    RefObj* sp8 = popPool(0x2AC);
    slotCall(sp8, 0x74, 1);
    slotCall(sp8, 0x58, 0);
    fn_8005B9F8(WPtr(sp14, 0x20), sp8);

    assignRef((void**)((char*)sp24 + 0x28), sp14);

    fn_1_1A23D0(sp24, bank, sp14, WPtr(sp24, 0x10), W32(arg1, 0x18));
    fn_1_1E3DB0(arg0, sp24);
    void* t8 = WPtr(sp24, 8);
    stampFloats(t8);
    assignByMeta(arg0, t8, sp24);

    refRelease(sp8);
    refRelease(spC);
    refRelease(sp10);
    refRelease(sp14);
    refRelease(sp20);
    refRelease(sp24);
    refRelease(sp28);
}

extern "C" void fn_1_1C1FC0(void* arg0, void* arg1) {
    RefObj* sp18 = popPool(0x270);
    RefObj* sp14 = popPool(0x20C);

    void* gc = WPtr(lbl_1_bss_4C070, 0xC);
    s32 gn = W32(gc, 8);
    for (s32 i = 0; i < gn; i++) {
        refAdd((RefObj*)((void**)WPtr(gc, 0x10))[i]);
    }
    fn_8002878C(WPtr(sp14, 0x20), gn, WPtr(gc, 0x10));

    if (*(u8*)((char*)arg1 + 0x40) != 0) {
        RefObj* sp10 = popPool(0x220);
        slotCall(sp10, 0x74, 0);
        fn_8005B9F8(WPtr(sp14, 0x20), sp10);
        refRelease(sp10);
    }

    RefObj* spC = popPool(0x2FC);
    fn_1_1C483C(spC, WPtr(arg1, 0x20));
    fn_80144ADC(sp18, spC);

    RefObj* sp8 = popPool(0x310);
    assignRef((void**)((char*)sp18 + 0xC), sp8);

    fn_1_1A23D0(sp18, WPtr(arg1, 0x20), sp14, WPtr(sp18, 0x10), W32(arg1, 0x18));
    fn_1_1E3DB0(arg0, sp18);
    void* t8 = WPtr(sp18, 8);
    stampFloats(t8);
    assignByMeta(arg0, t8, sp18);

    refRelease(sp8);
    refRelease(spC);
    refRelease(sp14);
    refRelease(sp18);
}

extern "C" void fn_1_1C28D4(void** arg0, void* arg1) {
    RefObj* sp24 = popPool(0x108);
    if (W32(arg1, 0x28) != 0) {
        setW(sp24, 0x28, W32(arg1, 0x28));
    }
    if (WPtr(arg1, 0x2C) != 0) {
        *(void**)((char*)sp24 + 0x2C) = WPtr(arg1, 0x2C);
    }
    if (W32(arg1, 0x30) != 0) {
        setW(sp24, 0x30, W32(arg1, 0x30));
    }

    RefObj* sp20 = popPool(0x130);
    RefObj* sp1C = popPool(0x144);
    RefObj* sp18 = popPool(0xB8);

    void* src14 = WPtr(arg1, 0x14);
    if (WPtr(sp24, 0x2C) != 0) {
        void* t34 = WPtr(src14, 0x34);
        void* v5 = (t34 != 0) ? WPtr(t34, 0xC) : 0;
        fn_1_1C11E0(sp18, WPtr(sp24, 0x2C), v5);
    }
    if (W32(sp24, 0x28) != 0) {
        void* v28 = WPtr(sp24, 0x28);
        void* v5 = WPtr(WPtr(src14, 0x30), 0xC);
        fn_1_1C0594(sp18, v28, v5, (char*)v28 + 0x1C, sp24);
    }
    if (WPtr(sp24, 0x30) != 0) {
        fn_1_1C1FC0(sp18, WPtr(sp24, 0x30));
    }

    RefObj* sp14 = sp24;
    refAdd(sp14);
    RefObj* sp10 = sp20;
    refAdd(sp10);
    RefObj* spC = sp1C;
    refAdd(spC);
    RefObj* sp8 = sp18;
    refAdd(sp8);
    fn_1_1A5C84((void**)&sp14, (void**)&sp10, (void**)&spC, (void**)&sp8);
    refRelease(sp8);
    refRelease(spC);
    refRelease(sp10);
    refRelease(sp14);

    setW(sp24, 0x24, W32(arg1, 0x24));
    setW(sp24, 0x34, W32(arg1, 0x34));
    *(f32*)((char*)sp24 + 0x38) = WF(arg1, 0x38);
    setW(sp24, 0x3C, W32(arg1, 0x3C));
    setW(sp24, 0x40, W32(arg1, 0x40));
    setW(sp24, 0x44, W32(arg1, 0x44));
    setW(sp24, 0x48, W32(arg1, 0x48));
    setW(sp24, 0x4C, W32(arg1, 0x4C));
    setW(sp24, 0x50, W32(arg1, 0x50));
    setW(sp24, 0x54, W32(arg1, 0x54));
    setW(sp24, 0x58, W32(arg1, 0x58));
    setW(sp24, 0x5C, W32(arg1, 0x5C));
    setW(sp24, 0x60, W32(arg1, 0x60));
    setW(sp24, 0x64, W32(arg1, 0x64));
    setW(sp24, 0x68, W32(arg1, 0x68));
    *(u8*)((char*)sp24 + 0x6C) = *(u8*)((char*)arg1 + 0x6C);
    *(u8*)((char*)sp24 + 0x6E) = *(u8*)((char*)arg1 + 0x6E);

    *arg0 = sp24;
    refAdd((RefObj*)*arg0);
    refRelease(sp18);
    refRelease(sp1C);
    refRelease(sp20);
    refRelease(sp24);
}

static inline s32 remapIdx(void* o10, s32 idx, s32* outDelta) {
    *outDelta = 0;
    if (idx == -1) {
        return idx;
    }
    void* c30 = WPtr(o10, 0x30);
    s32 cnt = W32(c30, 8);
    s32 f40 = W32(o10, 0x40);
    if (idx < f40) {
        idx = (cnt - W32(o10, 0x38)) + idx + 1;
    } else {
        s32 tmp = cnt - W32(o10, 0x38);
        if (idx > W32(o10, 0x44) + tmp) {
            idx -= tmp + 1;
        }
    }
    s32 f34 = W32(o10, 0x34);
    if (idx < f34 + f40) {
        *outDelta = (idx - f34) - f40;
    } else {
        s32 f44 = W32(o10, 0x44);
        if (idx > f34 + f44) {
            *outDelta = (idx - f34) - f44;
        }
    }
    return idx;
}

extern "C" void fn_1_1C30BC(void* arg0, s32 arg1) {
    void* r29 = WPtr(arg0, 0x20);
    void* c3C = WPtr(arg0, 0x3C);
    s32 count = W32(c3C, 8);
    s32 limit;
    {
        s32 m = (arg1 < count) ? arg1 : count;
        if (m <= 1) {
            limit = 1;
        } else if (arg1 < count) {
            limit = arg1;
        } else {
            limit = count;
        }
    }
    void* c30o = WPtr(arg0, 0x30);
    s32 cnt30 = W32(c30o, 8);

    u32 val7;
    if (W32(r29, 0x24) == 1) {
        void* c10 = WPtr(c30o, 0x10);
        u32 v = (u32)WPtr(c10, W32(r29, 0x28) * 4);
        setW(r29, 0x24, -1);
        val7 = v;
    } else {
        val7 = (u32)W32(r29, 0x68);
    }

    if (val7 != 0) {
        void* o10 = WPtr(r29, 0x10);
        s32 idx = findIdx(o10, val7);
        if (idx >= limit) {
            void* arr30 = WPtr(c30o, 0x10);
            u32 target = (u32)WPtr(arr30, (limit * 4) - 4);
            s32 idx2 = findIdx(o10, target);
            s32 delta = 0;
            s32 r8 = idx2;
            if (idx2 != -1) {
                r8 = remapIdx(o10, idx2, &delta);
            }
            u32 r26 = (u32)WPtr(arr30, r8 * 4);
            if (r26 == 0) {
                fn_8014B264(WPtr(fn_8014880C(r29), 0xC), 0);
            } else {
                (void)findIdx(o10, r26);
                void* t = WPtr(WPtr(r29, 0x34), 0xC);
                s32 old = W32(t, 0x10);
                setW(t, 0x10, delta);
                slot78(t);
                setW(t, 0x10, old);
                fn_8014B264(WPtr(fn_8014880C(r29), 0xC), r26);
            }
        }
    }

    s32 new38 = (limit < W32(arg0, 0x48)) ? limit : W32(arg0, 0x48);
    setW(arg0, 0x38, new38);
    setW(arg0, 0x44, new38 - 1);
    for (s32 i = cnt30; i < limit; i++) {
        fn_80150FCC(arg0, (u32)WPtr(WPtr(c3C, 0x10), i * 4));
    }
    for (s32 i = limit; i < cnt30; i++) {
        fn_80151084(arg0, limit);
    }
}

extern "C" void fn_1_1C33A4(void* arg0, s32 arg1) {
    void* r31 = WPtr(arg0, 0x20);
    void* c30o = WPtr(arg0, 0x30);
    void* o10 = WPtr(r31, 0x10);
    u32 target = (u32)WPtr(WPtr(c30o, 0x10), arg1 * 4);
    s32 idx = findIdx(o10, target);
    s32 delta = 0;
    s32 r9 = idx;
    if (idx != -1) {
        r9 = remapIdx(o10, idx, &delta);
    }
    u32 r29v = (u32)WPtr(WPtr(c30o, 0x10), r9 * 4);
    if (r29v == 0) {
        fn_8014B264(WPtr(fn_8014880C(r31), 0xC), 0);
        return;
    }
    (void)findIdx(o10, r29v);
    void* t = WPtr(WPtr(r31, 0x34), 0xC);
    s32 old = W32(t, 0x10);
    setW(t, 0x10, delta);
    slot78(t);
    setW(t, 0x10, old);
    fn_8014B264(WPtr(fn_8014880C(r31), 0xC), r29v);
}

extern "C" void fn_1_1C3558(void* arg0) {
    fn_8014AFAC(arg0);
    RefObj* v = (RefObj*)WPtr(arg0, 0x24);
    refAdd(v);
    void* t8 = WPtr(arg0, 8);
    refRelease((RefObj*)WPtr(t8, 0xC));
    *(void**)((char*)t8 + 0xC) = v;
}
