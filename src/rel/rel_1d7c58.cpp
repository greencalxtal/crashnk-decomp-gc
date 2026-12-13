// REL unit .text 0x1D7C58..0x1D8038 (from tu_1d7c58).
//
// fn_1_1D7C58(void): bases &lbl_1_bss_53620 (r27), &lbl_1_bss_53648
//   (r28), &lbl_802399F0 (r29) kept across the loop; do {
//   *(53620+i*4) = -1; fn_800A6E3C(53648+i*0x40, &802399F0); } while
//   (++i < 0xA). tmp = fn_80100948(0) (sp8 stack slot, also r26);
//   if *lbl_1_bss_53290 == 0 or ((*53290+0x24) & 4) == 0 (rlwinm bit
//   0x04 test): fn_1_1D60B8(); fn_801361BC(tmp, *lbl_1_bss_53290,
//   &fn_1_1D6858, &lbl_1_bss_53290); release sp8 (reloaded).
// fn_1_1D7D48(arg0, arg1): sp10 = *lbl_1_bss_53908 (stack slot);
//   addref sp10 if set. If arg1==-1 or *lbl_1_bss_53618==0:
//   *arg0 = sp10; addref *arg0 if set; release sp10; return. Else:
//   *(*lbl_1_bss_53908+8) = 0 (fresh global load); var =
//   *(*( *(53618)+0x1C)+0x10 + arg1*4); if !var or
//   fn_8005A5AC(var, *lbl_1_bss_53260)==0: var=0; spC=var; addref
//   var if set. If spC==0: *arg0=sp10; addref *arg0; release spC
//   (dead); release sp10; return. Else sp8 = *(spC+0x28); addref sp8
//   if set; loop i < *(sp8+8) (reloaded): entry =
//   *(sp8->items[i]); if !entry or fn_8005A5AC(entry,*53260)==0:
//   entry=0; val = *(entry+0x20) (no null check in retail);
//   count = *(sp10+8); if count < *(sp10+0xC): *(sp10+8) = count+1
//   else fn_800282F4(sp10, count+1, 4); *(sp10->items[count]) =
//   val. Then *arg0 = sp10; addref *arg0; release sp8, spC, sp10.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct List10_8 {
    char pad0[8];
    s32 f8;          // 0x08
    s32 fC;          // 0x0C
    void** items;    // 0x10
};

extern "C" {
extern s32 lbl_1_bss_53620[];
extern char lbl_1_bss_53648[];
extern char lbl_802399F0[];
extern void* lbl_1_bss_53290;
extern void* lbl_1_bss_53618;
extern void* lbl_1_bss_53908;
extern void* lbl_1_bss_53260;
void fn_1_1D6858(void);
void fn_800A6E3C(void* a, void* b);
void* fn_80100948(s32 a);
void fn_1_1D60B8(void);
void fn_801361BC(void* a, void* b, void* c, void* d);
u8 fn_8005A5AC(void* a, void* b);
void fn_800282F4(void* a, s32 b, s32 c);
void fn_800590E4(void* p);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1D7C58(void) {
    s32* tbl53620 = lbl_1_bss_53620;
    char* tbl53648 = lbl_1_bss_53648;
    char* arg399F0 = lbl_802399F0;
    s32 i = 0;
    s32 off1 = 0;
    s32 off2 = 0;
    void* sp8;
    void* g;

    do {
        *(s32*)((char*)tbl53620 + off1) = -1;
        fn_800A6E3C(tbl53648 + off2, arg399F0);
        i++;
        off1 += 4;
        off2 += 0x40;
    } while (i < 0xA);
    sp8 = fn_80100948(0);
    g = lbl_1_bss_53290;
    if (g == 0 || (*(u32*)((char*)g + 0x24) & 4) == 0) {
        fn_1_1D60B8();
    }
    fn_801361BC(sp8, lbl_1_bss_53290, (void*)&fn_1_1D6858, &lbl_1_bss_53290);
    refRelease(sp8);
}

extern "C" void fn_1_1D7D48(void** arg0, s32 arg1) {
    RefObj* sp10 = (RefObj*)lbl_1_bss_53908;
    RefObj* spC;
    RefObj* sp8;

    refAdd(sp10);
    if (arg1 == -1 || lbl_1_bss_53618 == 0) {
        *arg0 = sp10;
        refAdd(*arg0);
        refRelease(sp10);
        return;
    }
    *(s32*)((char*)lbl_1_bss_53908 + 8) = 0;
    {
        void* inner1 = *(void**)((char*)lbl_1_bss_53618 + 0x1C);
        void* inner2 = *(void**)((char*)inner1 + 0x10);
        RefObj* var = (RefObj*)(*(void**)((char*)inner2 + arg1 * 4));
        if (var == 0 || fn_8005A5AC(var, lbl_1_bss_53260) == 0) {
            var = 0;
        }
        spC = var;
        refAdd(var);
    }
    if (spC == 0) {
        *arg0 = sp10;
        refAdd(*arg0);
        refRelease(spC);
        refRelease(sp10);
        return;
    }
    sp8 = (RefObj*)*(void**)((char*)spC + 0x28);
    refAdd(sp8);
    {
        List10_8* dst = (List10_8*)sp10;
        s32 i;
        s32 off = 0;
        for (i = 0; i < *(s32*)((char*)sp8 + 8); i++) {
            RefObj* entry = (RefObj*)(*(void**)((char*)*(void**)((char*)sp8 + 0x10) + off));
            void* val;
            s32 count;
            if (entry == 0 || fn_8005A5AC(entry, lbl_1_bss_53260) == 0) {
                entry = 0;
            }
            val = *(void**)((char*)entry + 0x20);
            count = dst->f8;
            if (count < dst->fC) {
                dst->f8 = count + 1;
            } else {
                fn_800282F4(dst, count + 1, 4);
            }
            off += 4;
            dst->items[count] = val;
        }
    }
    *arg0 = sp10;
    refAdd(*arg0);
    refRelease(sp8);
    refRelease(spC);
    refRelease(sp10);
}
