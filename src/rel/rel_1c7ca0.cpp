// REL unit .text 0x1C7CA0..0x1C8420 (from tu_1c7ca0).
//
// fn_1_1C7CA0(arg0): return the seven-load chain
//   *(*(*(arg0+0x20)+0x1C)+0x10)->f1C->f10 word (all word loads).
// fn_1_1C7CC0(arg0, arg1): tmp = slotC(arg0) (vtable slot 0xC of
//   *arg0, this = arg0 itself in r3 at retail); sub = *(tmp+0x1C);
//   cnt = sub ? *(sub+8) : 0; if arg1: if cnt==1:
//   fn_8011302C(&sp8local, tmp, 0) (r5=0); release sp8 if set
//   (reloaded stack slot); fn_80112E94(tmp, arg1).
// fn_1_1C7D74(arg0, arg1): var = arg1 ? *(arg1+0x68) : 0; tmp30 =
//   the 7-deref chain from arg0 (as in 7CA0, final load into r30);
//   addref var if set (CR from its null test preserved across the
//   chain loads); release *(tmp30+0x68) if set; *(tmp30+0x68) =
//   var.
// fn_1_1C7E10(void): locals[2] at sp+0x14 initialized from
//   lbl_1_rodata_17190 words [0]/[1]; mode = *(28B0val+0x60);
//   switch (mode): 10: locals[0] = *(4F1B8+0x600), count28 = 1;
//   2: locals[0] = *(4F1B8+0x5F4), count28 = 1; 6: locals[0] =
//   *(4F1B8+0x5F8); if (*(28B0+0x180)==0 && *(28B0+0x184)==0
//   (second test at 7EB4; the bne at 7EDC is a dead duplicate of
//   the first CR): locals[1] = *(4F1B8+0x5FC), count28 = 2; else
//   count28 = 1. Default: count28 is left uninitialized (retail
//   keeps caller's r28). Bases kept: r30 = &26370, r26 = &28B0
//   global, r25 = &locals[0], r22 = &sp48buf, r23 = &sp34buf,
//   r24 = &sp20buf. Outer loop i29 < count28 (byte off r31):
//   entry = locals[i]; if entry: cnt20 = *(entry+0x10); if cnt20 >
//   0: var16 = fn_1_1B8D58(0x14); if var16: *(var16+8) =
//   &26504; *(var16+0) = cnt20; *(var16+0xC) = 1; switch
//   (*(var16+0xC)): 0: fn_1_1B8D78(cnt20*0x14); 1: fn_1_1B8D58;
//   2: fn_1_1B8E40 -> *(var16+4); *(var16+8) = &264F4;
//   *(var16+0x10) = 0; *(var16+8) = &264E4.
//   *(26370+0xBC+i*4) = var16 (also when alloc returned null).
//   Inner j < cnt20 (reloads locals[i] and bounds-checks j
//   against *(entry+0x10) each iteration, entry16 = *(entry+4) +
//   j*0x20 or 0): res = fn_1_1C9A88(entry16) stored to sp44 slot;
//   addref res unconditionally (no null check in retail, refs at
//   res+4); len = strlen(entry16) - 2 (ctr = len+1, blt skip if
//   len<0); scan backwards from entry16+len for '\\' (0x5C) or
//   '/' (0x2F) with (s8)byte != 0 artifact, path = found+1 or
//   entry16; buf = fn_1_1B8E40(0x100); fn_1_1A1D54(buf, path,
//   0x100) (dst, src, size); strstr(buf, &26370+0xD4): if found
//   *found = 0; fn_1_1A1D54(&sp48buf, buf, 0x10);
//   fn_1_1B8EB8(buf); slotC via *(dest+8) table (dest =
//   *(26370+0xBC+i*4)) with (dest, &sp44res). Then if mode==6 &&
//   *(28B0+0x180)==0 && *(28B0+0x184)==0: var17 =
//   fn_1_1B8D58(0x14) init as above with count 1 / alloc 0x14;
//   *(26370+0xC4+i*4) = var17; sp30 = fn_1_1135DC(*46584);
//   tmpF5 = fn_800F5AD0(*(730val+0x58)); tmp924 =
//   fn_800924F0(*(730val+0x58)); slot74(tmp924, 0);
//   fn_8005B9F8(*(tmpF5+0x20), tmp924); fn_80112E94(tmpF5, sp30);
//   sp30 = tmpF5 (stack slot overwritten, addref tmpF5);
//   fn_1_13A2DC(&sp34buf, 0x10, &26370+0xD8, oldrefs, tmpF5)
//   (variadic; refs read before the increment); slotC via
//   *(destC4+8) with (destC4, &sp30); release tmp924 (spC slot
//   reload) and tmpF5 (sp30 slot reload). Then if mode==6 &&
//   *(u8*)(*3B46C+0xC) != 0: var18 = fn_1_1B8D58(0x14) init with
//   count 8 / alloc 0xA0; *(26370+0xC4+i*4) = var18; do 8 times:
//   fn_1_FCAF0(&sp8slot, *3B46C, idx); sp1C = sp8 (stored before
//   the release test); release sp8 if set (reload); addref sp1C
//   unconditionally (refs via sp1C slot reload); fn_1_13A2DC(
//   &sp20buf, 0x10, &26370+0xE4, idx+1, oldrefs, sp1C); slotC via
//   *(destC4+8) with (destC4, &sp1C). Return 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct RefLocal {
    RefObj* p;  // 0x00
};

struct Var {
    s32 f0;    // 0x00
    void* f4;  // 0x04
    void* f8;  // 0x08
    s32 fC;    // 0x0C
    s32 f10;   // 0x10
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3B46C;
extern void* lbl_1_bss_46584;
extern void* lbl_1_bss_730;
extern char lbl_1_bss_4F1B8[];
extern char lbl_1_data_26370[];
extern char lbl_1_data_264E4[];
extern char lbl_1_data_264F4[];
extern char lbl_1_data_26504[];
extern u32 lbl_1_rodata_17190[];
void fn_800590E4(void* p);
void fn_8011302C(void** a, void* b, s32 c);
void fn_80112E94(void* a, void* b);
void* fn_800F5AD0(void* a);
void* fn_800924F0(void* a);
void fn_8005B9F8(void* a, void* b);
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* a);
void* fn_1_1135DC(void* a);
void* fn_1_1C9A88(void* a);
void fn_1_FCAF0(void** a, void* b, s32 c);
void fn_1_13A2DC(void* a, s32 b, void* c, ...);
void fn_1_1A1D54(void* dst, const char* src, s32 size);
u32 strlen(const char* a);
char* strstr(const char* a, const char* b);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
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

static inline void* chain7CA0(void* arg0) {
    void* p = *(void**)((char*)arg0 + 0x20);
    p = *(void**)((char*)p + 0x1C);
    p = *(void**)((char*)p + 0x10);
    p = *(void**)p;
    p = *(void**)((char*)p + 0x1C);
    p = *(void**)((char*)p + 0x10);
    return *(void**)p;
}

extern "C" s32 fn_1_1C7CA0(void* arg0) {
    return (s32)chain7CA0(arg0);
}

extern "C" void fn_1_1C7CC0(void* arg0, void* arg1) {
    void** vt = *(void***)arg0;
    void* tmp = ((void* (*)(void*))vt[0xC / 4])(arg0);
    void* sub = *(void**)((char*)tmp + 0x1C);
    s32 cnt = (sub != 0) ? *(s32*)((char*)sub + 8) : 0;

    if (arg1 != 0) {
        if (cnt == 1) {
            RefLocal local;

            fn_8011302C((void**)&local, tmp, 0);
            refRelease(local.p);
        }
        fn_80112E94(tmp, arg1);
    }
}

extern "C" void fn_1_1C7D74(void* arg0, void* arg1) {
    RefObj* var = (arg1 != 0) ? *(RefObj**)((char*)arg1 + 0x68) : 0;
    void* tmp30 = chain7CA0(arg0);

    refAdd(var);
    refRelease(*(RefObj**)((char*)tmp30 + 0x68));
    *(RefObj**)((char*)tmp30 + 0x68) = var;
}

static inline Var* makeVar7E10(s32 count, s32 allocSize) {
    Var* v = (Var*)fn_1_1B8D58(0x14);

    if (v != 0) {
        v->f8 = lbl_1_data_26504;
        v->f0 = count;
        v->fC = 1;
        switch (v->fC) {
        case 0:
            v->f4 = fn_1_1B8D78(allocSize);
            break;
        case 1:
            v->f4 = fn_1_1B8D58(allocSize);
            break;
        case 2:
            v->f4 = fn_1_1B8E40(allocSize);
            break;
        }
        v->f8 = lbl_1_data_264F4;
        v->f10 = 0;
        v->f8 = lbl_1_data_264E4;
    }
    return v;
}

#ifdef PORT
#include <stdio.h>
#include <stdlib.h>
#endif

extern "C" s32 fn_1_1C7E10(void) {
    void* locals[2];
    void* obj28 = lbl_1_bss_28B0;
    s32 mode = *(s32*)((char*)obj28 + 0x60);
    s32 count28;
    s32 i;
    s32 off;
    char* base26370 = lbl_1_data_26370;
    char* g4F1B8 = lbl_1_bss_4F1B8;

    locals[0] = (void*)(u32)lbl_1_rodata_17190[0];
    locals[1] = (void*)(u32)lbl_1_rodata_17190[1];
    switch (mode) {
    case 10:
        locals[0] = *(void**)(g4F1B8 + 0x600);
        count28 = 1;
        break;
    case 2:
        locals[0] = *(void**)(g4F1B8 + 0x5F4);
        count28 = 1;
        break;
    case 6:
        locals[0] = *(void**)(g4F1B8 + 0x5F8);
        if (*(s32*)((char*)obj28 + 0x180) == 0 &&
            *(s32*)((char*)obj28 + 0x184) == 0) {
            locals[1] = *(void**)(g4F1B8 + 0x5FC);
            count28 = 2;
        } else {
            count28 = 1;
        }
        break;
    default:
        break;
    }
    off = 0;
    for (i = 0; i < count28; i++) {
        void* entry = locals[i];

        if (entry != 0) {
            s32 cnt20 = *(s32*)((char*)entry + 0x10);

            if (cnt20 > 0) {
                Var* v = makeVar7E10(cnt20, cnt20 * 0x14);

                *(Var**)(base26370 + 0xBC + off) = v;
            }
            {
                s32 j;
                s32 eoff = 0;

                for (j = 0; j < cnt20; j++) {
                    void* res;
                    s32 len;
                    s32 ctr;
                    s32 k;
                    char* path = 0;
                    char* buf;
                    char sp48buf[0x10];
                    void* sp44res;

                    {
                        void* e16 = (j >= 0 && j < *(s32*)((char*)entry + 0x10))
                                        ? (void*)((char*)*(void**)((char*)entry + 4) + eoff)
                                        : 0;

                        res = fn_1_1C9A88(e16);
#ifdef PORT
                        if (getenv("PORT_CSV_LOG"))
                            fprintf(stderr, "csvlog: menu mode %d entry %d/%d: %s -> %p\n", (int)mode, (int)j,
                                    (int)cnt20, e16 ? (char*)e16 : "(null)", res);
#endif
                        sp44res = res;
                        ((RefObj*)res)->refs = ((RefObj*)res)->refs + 1;
                        len = (s32)strlen((char*)e16) - 2;
                        ctr = len + 1;
                        if (len >= 0) {
                            for (k = len; ; k--) {
                                s8 byte = *(s8*)((char*)e16 + k);

                                if (byte == 0x5C || byte == 0x2F) {
                                    path = (char*)e16 + k + 1;
                                    break;
                                }
                                ctr--;
                                if (ctr == 0) {
                                    break;
                                }
                            }
                        }
                        if (path == 0) {
                            path = (char*)e16;
                        }
                        buf = (char*)fn_1_1B8E40(0x100);
                        fn_1_1A1D54(buf, path, 0x100);
                        {
                            char* hit = strstr(buf, base26370 + 0xD4);

                            if (hit != 0) {
                                *hit = 0;
                            }
                        }
                        fn_1_1A1D54(sp48buf, buf, 0x10);
                        fn_1_1B8EB8(buf);
                        {
                            Var* dest = *(Var**)(base26370 + 0xBC + off);
                            void** vt = (void**)dest->f8;

                            ((void (*)(void*, void*))vt[0xC / 4])(
                                dest, &sp44res);
                        }
                    }
                    eoff += 0x20;
                }
            }
        }
        if (mode == 6 &&
            *(s32*)((char*)obj28 + 0x180) == 0 &&
            *(s32*)((char*)obj28 + 0x184) == 0) {
            Var* v17 = makeVar7E10(1, 0x14);
            void* sp30;
            void* tmpF5;
            void* tmp924;
            void* sp10v;
            void* oldRefs;
            char sp34buf[0x10];

            *(Var**)(base26370 + 0xC4 + off) = v17;
            sp30 = fn_1_1135DC(lbl_1_bss_46584);
            tmpF5 = fn_800F5AD0(*(void**)((char*)lbl_1_bss_730 + 0x58));
            tmp924 = fn_800924F0(*(void**)((char*)lbl_1_bss_730 + 0x58));
            {
                void** vt = *(void***)tmp924;
                ((void (*)(void*, s32))vt[0x74 / 4])(tmp924, 0);
            }
            fn_8005B9F8(*(void**)((char*)tmpF5 + 0x20), tmp924);
            fn_80112E94(tmpF5, sp30);
            sp30 = tmpF5;
            sp10v = tmpF5;
            oldRefs = *(void**)((char*)sp10v + 4);
            ((RefObj*)sp10v)->refs = ((RefObj*)sp10v)->refs + 1;
            fn_1_13A2DC(sp34buf, 0x10, base26370 + 0xD8,
                        (s32)(u32)oldRefs, sp10v);
            {
                Var* dest = *(Var**)(base26370 + 0xC4 + off);
                void** vt = (void**)dest->f8;

                ((void (*)(void*, void*))vt[0xC / 4])(dest, &sp30);
            }
            refRelease((RefObj*)tmp924);
            refRelease((RefObj*)tmpF5);
        }
        if (mode == 6 && *(u8*)((char*)lbl_1_bss_3B46C + 0xC) != 0) {
            Var* v18 = makeVar7E10(8, 0xA0);
            s32 idx;

            *(Var**)(base26370 + 0xC4 + off) = v18;
            for (idx = 0; idx < 8; idx++) {
                RefLocal local;
                void* sp1C;
                void* oldRefs;
                char sp20buf[0x10];
                Var* dest;
                void** vt;

                fn_1_FCAF0((void**)&local, lbl_1_bss_3B46C, idx);
                sp1C = local.p;
                refRelease(local.p);
                oldRefs = *(void**)((char*)sp1C + 4);
                ((RefObj*)sp1C)->refs = ((RefObj*)sp1C)->refs + 1;
                fn_1_13A2DC(sp20buf, 0x10, base26370 + 0xE4, idx + 1,
                            (s32)(u32)oldRefs, sp1C);
                dest = *(Var**)(base26370 + 0xC4 + off);
                vt = (void**)dest->f8;
                ((void (*)(void*, void*))vt[0xC / 4])(dest, &sp1C);
            }
        }
        off += 4;
    }
    return 1;
}
