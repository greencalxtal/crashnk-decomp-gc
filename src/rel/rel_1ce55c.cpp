// REL unit .text 0x1CE55C..0x1D024C (from tu_1ce55c).
//
// Char-select screen state in the embedded lbl_1_bss_50790 object:
// scale floats at +0x5C4/+0x5C8, timers at +0x5A4 (f32[4]) / slot
// indices at +0x5B4 (s32[4]), float table at +0x5CC (4 rows of
// stride 0x94: 1 + 4*9 floats, cols stride 0x24), heads at
// +0x81C/+0x820/+0x824, render objects at +0x834/+0x844/+0x854/
// +0x864, name table at +0x928 (16 entries stride 8: char* name,
// ref obj), main object at +0x9B4, slot objects at +0x9C4 (8
// entries stride 0x18: +0/+4/+8 ref objs, +0xC/+0x10 ref objs,
// +0x14 ref obj).
//
// csvFloat helper (inlined at every site in retail): ok = 
// fn_1_179F34(obj,row,col)!=0 || fn_1_179FEC(obj,row,col)!=0
// (FEC short-circuited; byte tests via clrlwi 24); return ok ?
// fn_1_1798B0(obj,row,col) : deflt.
// fn_1_1CE55C(void): +0x5C4/+0x5C8 = ro171E8. holder =
//   fn_1_6EE4(*E78, &26F40); if !holder return. +0x824 =
//   csv(0,1), +0x81C = csv(1,1), +0x820 = csv(2,1) (deflt ro171E0).
//   4 rows (rowIdx = row+4): first = csv(rowIdx,1) -> group+0.
//   Per col (csv cols 2..10): stores at +4, +8 = ro171E4 - v,
//   +0xC, +0x10, +0x14 = 480 - v, +0x18, +0x1C, +0x20 = 480 - v,
//   +0x24; after the 3rd/6th/9th pairs scale +4/+0xC? at the
//   three fmuls sites: *(+4)*=+0x5C4, *(+8)*=+0x5C8 (after +0xC),
//   *(+0x10)*=5C4, *(+0x14)*=5C8 (after +0x18), *(+0x1C)*=5C4,
//   *(+0x20)*=5C8 (at col end). 179630(holder,-1);
//   slot2C(*holder, holder).
// fn_1_1CEBEC(void): *(u8*)4D0F1=1; r=1C9A88(&26F54) (1-arg; r4/r5
//   are lis leftovers); if r addref; release+store +0x9B4=r.
//   16 entries +0x928: t=1C9A88(*(e+0) name); if t addref;
//   release *(e+4); *(e+4)=t. release+assign +0x834 =
//   80093924(pool58) (1-arg); A66FC(mat); A7450(mat,
//   *(base+0x824), ro171EC, ro171EC) (f1/f2/f3); slot74(obj,&mat).
//   +0x844 = 80094BD8(pool58); A786C(mat, ro171EC, ro171F0,
//   ro171EC, ro171E4, ro171F4, ro171F8) (f1..f6); slot74.
//   +0x854 = 800924F0(pool58); slot74(obj,0). +0x864 =
//   8008C8E0(pool58); slot74(obj,1) (r4=1). 8 entries +0x9C4:
//   release *(e+0); *(e+0)=80134B3C(pool58 reloaded); release
//   *(e+4); *(e+4)=800F5AD0(pool58) (lwzu store site); 8005B9F8(
//   *( *(e+4)+0x20), +0x834/+0x844/+0x854/+0x864). 4x:
//   *(f32*)(+0x5A4+i*4)=ro171E0; *(s32*)(+0x5B4+i*4)=-1.
//   *(u8*)4D0F1=0.
// fn_1_1CEFBC(void): 16x release+clear *(+0x928+i*8+4);
//   release+clear +0x9B4; 8x at +0x9C4 release+clear +8,+4,+0
//   (in that order); release+clear +0x834,+0x844,+0x854,+0x864.
// fn_1_1CF1E4(arg0,arg1): group=+0x5CC+arg1*0x94; vecScale =
//   (*group, *group, *group) at sp20/24/28. stepF =
//   ro171FC*(f32)stepWord84C0 (double-trick conversion in retail);
//   f27 = stepF * *(base+0x81C). 4 iters (i, byteoff4, byteoff18):
//   f1 = *(base+0x820)*(stepF - *(f32*)(+0x5A4+i*4)); fade =
//   clamp01(f1) (min with ro171E8 then max with ro171EC logic at
//   CF2D0/CF2F8). If fade==ro171E8 (1.0, fcmpu): e=+0x9C4+i*0x18;
//   release *(e+0x14), clear it; if *(e+8)==0: *(s32*)(+0x5B4+i*4)
//   = -1. sel: mode=*(1A2CC4()+0x2C) (0-arg call); idx = (mode==1
//   ||mode==3) ? *(+0x5B4+i*4) : i; vecPtr = idx==-1?0:group+4+
//   idx*0x24. If *(e+8): 12E94(arg0,*(e+4)); 1C4D7C(*(e+4));
//   12E94(*(e+4),*(e+0)); 1C4D7C(*(e+0)); 12E94(*(e+0),*(e+8));
//   12E94(*(e+0),*(base+0x9B4)); A7450(*(e+0)+0x20, ro17200, f27,
//   ro171EC); A70F4(*(e+0)+0x20,&vecScale); if vecPtr: lerp
//   dst={v0+(vC-v0)*fade, v4+(v10-v4)*fade, v8+(v14-v8)*fade} at
//   sp2C (diffs also stored at sp14/18/1C, unread by 6EE0);
//   A6EE0(*(e+0)+0x20,&dst). If *(e+0x14): same chain for
//   +0x10/+0xC/+0x14 (12E94(arg0,*(e+0x10)) etc.), A7450/A70F4,
//   lerp dst2={vC+(v18-vC)*fade, v10+(v1C-v10)*fade,
//   v14+(v20-v14)*fade}.
// fn_1_1CF5EC(void): 4BC60(base26DB8+0x1A4,1); 4x: 4B730(
//   *(base+0x178+i*4), 1A2B38(base+0x1B0)) (1A2B38 re-called per
//   iteration in retail). Return 0.
// fn_1_1CF660(arg0): limit=4B37C(base+0x1DC,0). match=0. 4x:
//   id=1BB3CC(arg0, *(base+0x178+i*4)); search arg0 entries
//   (+4 array stride 0xC: id+0, ptr+4, byte+8, count +0x10) for
//   id -> flagByte. If flagByte: second search -> foundStr (entry
//   +4 when byte8!=0); if foundStr && (s8)*foundStr!=0 &&
//   8003D81C(foundStr, base+0x1B0)!=0 (r3 is foundStr pass-through
//   at the first call - draft dropped it) && 8003D81C(foundStr,
//   base+0x1E8)!=0: match++. After: mgr=*(1A2CC4()+0x3C); sel =
//   A5AC(mgr,*4AA60)!=0 ? *(mgr+0x9C) : *(mgr+0x90); ptr =
//   &base+0x1EC; if limit<=match && sel==match: ptr =
//   *(base+0x1CC+sel*4-4). 4B730(base+0x1F0, 1A2B38(ptr)).
//   Return 0. (arg0 entries: +4 array, +0x10 count.)
// fn_1_1CF860(void): stepF as CF1E4. 4x at 51154+i*0x18: old8 =
//   *(e+8); if old8 addref; release *(e+0x14); *(e+0x14)=old8;
//   release *(e+8); *(e+8)=0; *(f32*)(50D34+i*4)=stepF. Return 0.
// fn_1_1CF998(arg0): stepF as above (f31). mgr3C =
//   *(1A2CC4()+0x3C) (call with r3=arg0 leftover, 0-arg callee).
//   4x i (byteoff4, off18): if slot58(mgr3C,i)!=0 (r4=i): id =
//   1BB3CC(arg0, *(base26DB8+0xF0+i*4)); searches as CF660 ->
//   foundStr (skip i if flagByte==0). Lookup foundStr in +0x928
//   table (strcmp vs *(e+0), value *(e+4), else 0). e=+0x9C4+
//   i*0x18; if found != *(e+8): addref *(e+8); release+
//   *(e+0x14)=*(e+8); if found addref; release *(e+8);
//   *(e+8)=found; *(f32*)(+0x5A4+i*4)=stepF; if *(s32*)(+0x5B4+
//   i*4)==-1: used=1B8E40(4); memset(used,0,4); mark used[idx]=1
//   for the 4 slot words in range; sel=first free or -1;
//   1B8EB8(used); store sel. sel2=(mode==1||3)?storedSel:i;
//   4B730(*(base+0x240+sel2*4), 1A2B38(base+0x324));
//   r=4B4AC(*(base+0x290+i*4),0) (r5 at retail is the &base+0x240
//   pass-through; 2-arg form per equiv_48bc4);
//   4B730(*(base+0x2C0+storedSel*4), 1A2B38((char*)r));
//   r=4B4AC(*(base+0x144+i*4),0);
//   4B730(*(base+0x314+storedSel*4), 1A2B38((char*)r)). Return 0.
// fn_1_1CFD88(void): mgr04=*(*4C070+4); mgr30=*(mgr04+8);
//   res=1A2A38() (0-arg; r3/r4 at retail are mgr04/ha leftovers).
//   vec1={ro171E8 x3} at sp18. do { 10598(&sp8,*4604);
//   t=slot2A4(slot8C(sp8)) (second call's r3 is slot8C return);
//   release sp8; } while ((u8)t==0) (cntlzw trick). 16x:
//   *(u8*)4D0F1=1; release spC; spC=80134B3C(pool58); release
//   sp10; sp10=800F5AD0(pool58); B9F8(*(sp10+0x20), +0x834/844/
//   854/864); nameObj=*(+0x928+i*8+4); *(u8*)4D0F1=0; if nameObj
//   addref; release sp14; sp14=nameObj; 12E94(res,sp10);
//   1C4D7C(sp10); 12E94(sp10,spC); 1C4D7C(spC); 12E94(spC,sp14);
//   12E94(spC,*(base+0x9B4)); A7450(spC+0x20, ro17200, ro171EC,
//   ro171EC); A70F4(spC+0x20,&vec1); slot58(mgr30); slot5C(mgr30);
//   release sp14/sp10/spC, clear locals. Final releases of
//   sp14/sp10/spC (address-guard checks are on the stack slots).
// fn_1_1D0170(arg0,s16): if arg0: guarded (addic. arg0+off)
//   releases of +8,+4,+0; if (s16)arg1>0 80006E00(arg0). Return arg0.
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/offsets/stores;
// igRef pairs explicit; searches written as loops (retail ctr
// loops); clamp01 via rodata constants.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef short s16;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Vec3 {
    f32 x, y, z;
};

struct ArgEntry {
    s32 id0;    // 0x00
    void* ptr4; // 0x04
    u8 byte8;   // 0x08
    char pad9[3];
};

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4C070;
extern void* lbl_1_bss_4AA60;
extern void* lbl_1_bss_55818;
extern u8 lbl_1_bss_4D0F1;
extern char lbl_1_bss_50790[];
extern char lbl_1_bss_51154[];
extern char lbl_1_bss_50D34[];
extern char lbl_1_data_26DB8[];
extern char lbl_1_data_26F40[];
extern char lbl_1_data_26F54[];
extern f32 lbl_1_rodata_171E0;
extern f32 lbl_1_rodata_171E4;
extern f32 lbl_1_rodata_171E8;
extern f32 lbl_1_rodata_171EC;
extern f32 lbl_1_rodata_171F0;
extern f32 lbl_1_rodata_171F4;
extern f32 lbl_1_rodata_171F8;
extern f32 lbl_1_rodata_171FC;
extern f32 lbl_1_rodata_17200;

void* fn_1_6EE4(void* a, void* b);
void fn_1_179630(void* a, s32 b);
s32 fn_1_179F34(void* a, s32 b, s32 c);
s32 fn_1_179FEC(void* a, s32 b, s32 c);
f32 fn_1_1798B0(void* a, s32 b, s32 c);
void* fn_1_1C9A88(char* name);
void* fn_80093924(void* a);
void* fn_80094BD8(void* a);
void* fn_800924F0(void* a);
void* fn_8008C8E0(void* a);
void* fn_800F5AD0(void* a);
void* fn_80134B3C(void* a);
void fn_8005B9F8(void* owner, void* obj);
void fn_800590E4(void* p);
void fn_800A66FC(void* a);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
void fn_800A786C(void* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_800A70F4(void* m, void* s);
void fn_800A6EE0(void* m, void* v);
void fn_80006E00(void* a);
void* fn_80112E94(void* a, void* b);
void fn_1_1C4D7C(void* a);
void* fn_1_1A2CC4(void);
void* fn_1_1A2A38(void);
void fn_1_10598(void** out, void* boot);
void fn_1_4BC60(void* a, s32 b);
s32 fn_1_4B37C(void* a, s32 b);
void* fn_1_4B4AC(void* a, s32 b);
void fn_1_4B730(void* a, void* b);
char* fn_1_1A2B38(char* name);
s32 fn_1_1BB3CC(void* a, char* b);
s32 fn_8003D81C(void* a, void* b);
u8 fn_8005A5AC(void* a, void* b);
u8* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* p);
void* memset(void* dst, s32 val, u32 n);
s32 strcmp(char* a, char* b);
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

static inline f32 csvFloat(void* obj, s32 row, s32 col, f32 deflt) {
    u8 ok = 0;

    if (fn_1_179F34(obj, row, col) != 0 || fn_1_179FEC(obj, row, col) != 0) {
        ok = 1;
    }
    if (ok != 0) {
        return fn_1_1798B0(obj, row, col);
    }
    return deflt;
}

static inline s32 stepWord84C0(void) {
    void* obj = lbl_1_bss_84C0;
    void* sub = *(void**)((char*)obj + 8);

    return *(s32*)((char*)sub + 0xC);
}

static inline void* pool58(void) {
    return *(void**)((char*)lbl_1_bss_730 + 0x58);
}

extern "C" void fn_1_1CE55C(void) {
    char* base = lbl_1_bss_50790;
    void* holder;
    f32 f480;
    s32 row;
    s32 rowoff;

    *(f32*)(base + 0x5C4) = lbl_1_rodata_171E8;
    *(f32*)(base + 0x5C8) = lbl_1_rodata_171E8;
    holder = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_26F40);
    if (holder == 0) {
        return;
    }
    *(f32*)(base + 0x824) =
        csvFloat(holder, 0, 1, lbl_1_rodata_171E0);
    *(f32*)(base + 0x81C) =
        csvFloat(holder, 1, 1, lbl_1_rodata_171E0);
    *(f32*)(base + 0x820) =
        csvFloat(holder, 2, 1, lbl_1_rodata_171E0);
    f480 = lbl_1_rodata_171E4;
    for (row = 0, rowoff = 0; row < 4; row++, rowoff += 0x94) {
        s32 rowIdx = row + 4;
        char* group = base + 0x5CC + rowoff;
        s32 col;
        s32 coloff;
        s32 csvcol;

        *(f32*)group =
            csvFloat(holder, rowIdx, 1, lbl_1_rodata_171E0);
        for (col = 0, coloff = 0, csvcol = 2; col < 4; col++, coloff += 0x24) {
            char* e = group + coloff;

            *(f32*)(e + 4) =
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 8) = f480 -
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0xC) =
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 4) = *(f32*)(e + 4) * *(f32*)(base + 0x5C4);
            *(f32*)(e + 8) = *(f32*)(e + 8) * *(f32*)(base + 0x5C8);
            *(f32*)(e + 0x10) =
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0x14) = f480 -
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0x18) =
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0x10) = *(f32*)(e + 0x10) * *(f32*)(base + 0x5C4);
            *(f32*)(e + 0x14) = *(f32*)(e + 0x14) * *(f32*)(base + 0x5C8);
            *(f32*)(e + 0x1C) =
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0x20) = f480 -
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0x24) =
                csvFloat(holder, rowIdx, csvcol, lbl_1_rodata_171E0);
            csvcol++;
            *(f32*)(e + 0x1C) = *(f32*)(e + 0x1C) * *(f32*)(base + 0x5C4);
            *(f32*)(e + 0x20) = *(f32*)(e + 0x20) * *(f32*)(base + 0x5C8);
        }
    }
    fn_1_179630(holder, -1);
    {
        void* realObj = *(void**)holder;
        void** vt = *(void***)realObj;

        ((void (*)(void*, void*))vt[0x2C / 4])(realObj, holder);
    }
}

extern "C" void fn_1_1CEBEC(void) {
    char* base = lbl_1_bss_50790;
    void* r;
    s32 i;
    s32 off;
    char mat[0x40];

    lbl_1_bss_4D0F1 = 1;
    r = fn_1_1C9A88(lbl_1_data_26F54);
    refAdd(r);
    refRelease(*(void**)(base + 0x9B4));
    *(void**)(base + 0x9B4) = r;
    for (i = 0, off = 0; i < 0x10; i++, off += 8) {
        char* e = base + 0x928 + off;
        void* t = fn_1_1C9A88(*(char**)e);

        refAdd(t);
        refRelease(*(void**)(e + 4));
        *(void**)(e + 4) = t;
    }
    refRelease(*(void**)(base + 0x834));
    *(void**)(base + 0x834) = fn_80093924(pool58());
    fn_800A66FC(mat);
    fn_800A7450(mat, *(f32*)(base + 0x824), lbl_1_rodata_171EC,
                lbl_1_rodata_171EC);
    {
        void* o = *(void**)(base + 0x834);
        void** vt = *(void***)o;

        ((void (*)(void*, void*))vt[0x74 / 4])(o, mat);
    }
    refRelease(*(void**)(base + 0x844));
    *(void**)(base + 0x844) = fn_80094BD8(pool58());
    fn_800A786C(mat, lbl_1_rodata_171EC, lbl_1_rodata_171F0,
                lbl_1_rodata_171EC, lbl_1_rodata_171E4,
                lbl_1_rodata_171F4, lbl_1_rodata_171F8);
    {
        void* o = *(void**)(base + 0x844);
        void** vt = *(void***)o;

        ((void (*)(void*, void*))vt[0x74 / 4])(o, mat);
    }
    refRelease(*(void**)(base + 0x854));
    *(void**)(base + 0x854) = fn_800924F0(pool58());
    {
        void* o = *(void**)(base + 0x854);
        void** vt = *(void***)o;

        ((void (*)(void*, void*))vt[0x74 / 4])(o, 0);
    }
    refRelease(*(void**)(base + 0x864));
    *(void**)(base + 0x864) = fn_8008C8E0(pool58());
    {
        void* o = *(void**)(base + 0x864);
        void** vt = *(void***)o;

        ((void (*)(void*, void*))vt[0x74 / 4])(o, (void*)1);
    }
    for (i = 0, off = 0; i < 8; i++, off += 0xC) {
        char* e = base + 0x9C4 + off;

        refRelease(*(void**)e);
        *(void**)e = fn_80134B3C(pool58());
        refRelease(*(void**)(e + 4));
        *(void**)(e + 4) = fn_800F5AD0(pool58());
        fn_8005B9F8(*(void**)((char*)*(void**)(e + 4) + 0x20),
                    *(void**)(base + 0x834));
        fn_8005B9F8(*(void**)((char*)*(void**)(e + 4) + 0x20),
                    *(void**)(base + 0x844));
        fn_8005B9F8(*(void**)((char*)*(void**)(e + 4) + 0x20),
                    *(void**)(base + 0x854));
        fn_8005B9F8(*(void**)((char*)*(void**)(e + 4) + 0x20),
                    *(void**)(base + 0x864));
    }
    for (i = 0; i < 4; i++) {
        *(f32*)(base + 0x5A4 + i * 4) = lbl_1_rodata_171E0;
        *(s32*)(base + 0x5B4 + i * 4) = -1;
    }
    lbl_1_bss_4D0F1 = 0;
}

extern "C" void fn_1_1CEFBC(void) {
    char* base = lbl_1_bss_50790;
    s32 i;
    s32 off;

    for (i = 0, off = 0; i < 0x10; i++, off += 8) {
        char* e = base + 0x928 + off;

        refRelease(*(void**)(e + 4));
        *(void**)(e + 4) = 0;
    }
    refRelease(*(void**)(base + 0x9B4));
    *(void**)(base + 0x9B4) = 0;
    for (i = 0, off = 0; i < 8; i++, off += 0xC) {
        char* e = base + 0x9C4 + off;

        refRelease(*(void**)(e + 8));
        *(void**)(e + 8) = 0;
        refRelease(*(void**)(e + 4));
        *(void**)(e + 4) = 0;
        refRelease(*(void**)e);
        *(void**)e = 0;
    }
    refRelease(*(void**)(base + 0x834));
    *(void**)(base + 0x834) = 0;
    refRelease(*(void**)(base + 0x844));
    *(void**)(base + 0x844) = 0;
    refRelease(*(void**)(base + 0x854));
    *(void**)(base + 0x854) = 0;
    refRelease(*(void**)(base + 0x864));
    *(void**)(base + 0x864) = 0;
}

extern "C" void fn_1_1CF1E4(void* arg0, s32 arg1) {
    char* base = lbl_1_bss_50790;
    char* group = base + 0x5CC + arg1 * 0x94;
    f32 stepF = lbl_1_rodata_171FC * (f32)(u32)stepWord84C0();
    f32 f27 = stepF * *(f32*)(base + 0x81C);
    Vec3 vecScale;
    s32 i;
    s32 off4;
    s32 off18;

    vecScale.x = *(f32*)group;
    vecScale.y = *(f32*)group;
    vecScale.z = *(f32*)group;
    for (i = 0, off4 = 0, off18 = 0; i < 4; i++, off4 += 4, off18 += 0x18) {
        f32 f1 = *(f32*)(base + 0x820) *
                 (stepF - *(f32*)(base + 0x5A4 + off4));
        f32 fade = f1;
        char* vecPtr;
        s32 selIdx;
        s32 mode;
        char* e = base + 0x9C4 + off18;

        if (fade > lbl_1_rodata_171E8) {
            fade = lbl_1_rodata_171E8;
        }
        if (fade <= lbl_1_rodata_171EC) {
            fade = lbl_1_rodata_171EC;
        }
        if (fade == lbl_1_rodata_171E8) {
            refRelease(*(void**)(e + 0x14));
            *(void**)(e + 0x14) = 0;
            if (*(void**)(e + 8) == 0) {
                *(s32*)(base + 0x5B4 + off4) = -1;
            }
        }
        mode = *(s32*)((char*)fn_1_1A2CC4() + 0x2C);
        selIdx = (mode == 1 || mode == 3)
                     ? *(s32*)(base + 0x5B4 + off4)
                     : i;
        vecPtr = 0;
        if (selIdx != -1) {
            vecPtr = group + 4 + selIdx * 0x24;
        }
        if (*(void**)(e + 8) != 0) {
            Vec3 dst;

            fn_80112E94(arg0, *(void**)(e + 4));
            fn_1_1C4D7C(*(void**)(e + 4));
            fn_80112E94(*(void**)(e + 4), *(void**)e);
            fn_1_1C4D7C(*(void**)e);
            fn_80112E94(*(void**)e, *(void**)(e + 8));
            fn_80112E94(*(void**)e, *(void**)(base + 0x9B4));
            fn_800A7450((char*)*(void**)e + 0x20, lbl_1_rodata_17200, f27,
                        lbl_1_rodata_171EC);
            fn_800A70F4((char*)*(void**)e + 0x20, &vecScale);
            if (vecPtr != 0) {
                dst.x = *(f32*)vecPtr +
                        (*(f32*)(vecPtr + 0xC) - *(f32*)vecPtr) * fade;
                dst.y = *(f32*)(vecPtr + 4) +
                        (*(f32*)(vecPtr + 0x10) - *(f32*)(vecPtr + 4)) * fade;
                dst.z = *(f32*)(vecPtr + 8) +
                        (*(f32*)(vecPtr + 0x14) - *(f32*)(vecPtr + 8)) * fade;
                fn_800A6EE0((char*)*(void**)e + 0x20, &dst);
            }
        }
        if (*(void**)(e + 0x14) != 0) {
            Vec3 dst;

            fn_80112E94(arg0, *(void**)(e + 0x10));
            fn_1_1C4D7C(*(void**)(e + 0x10));
            fn_80112E94(*(void**)(e + 0x10), *(void**)(e + 0xC));
            fn_1_1C4D7C(*(void**)(e + 0xC));
            fn_80112E94(*(void**)(e + 0xC), *(void**)(e + 0x14));
            fn_80112E94(*(void**)(e + 0xC), *(void**)(base + 0x9B4));
            fn_800A7450((char*)*(void**)(e + 0xC) + 0x20, lbl_1_rodata_17200,
                        f27, lbl_1_rodata_171EC);
            fn_800A70F4((char*)*(void**)(e + 0xC) + 0x20, &vecScale);
            if (vecPtr != 0) {
                dst.x = *(f32*)(vecPtr + 0xC) +
                        (*(f32*)(vecPtr + 0x18) - *(f32*)(vecPtr + 0xC)) * fade;
                dst.y = *(f32*)(vecPtr + 0x10) +
                        (*(f32*)(vecPtr + 0x1C) - *(f32*)(vecPtr + 0x10)) * fade;
                dst.z = *(f32*)(vecPtr + 0x14) +
                        (*(f32*)(vecPtr + 0x20) - *(f32*)(vecPtr + 0x14)) * fade;
                fn_800A6EE0((char*)*(void**)(e + 0xC) + 0x20, &dst);
            }
        }
    }
}

extern "C" s32 fn_1_1CF5EC(void) {
    char* base = lbl_1_data_26DB8;
    s32 i;

    fn_1_4BC60(base + 0x1A4, 1);
    for (i = 0; i < 4; i++) {
        fn_1_4B730(*(void**)(base + 0x178 + i * 4),
                   fn_1_1A2B38(base + 0x1B0));
    }
    return 0;
}

static inline u8 findFlagByte(void* arg0, s32 id, void** outStr) {
    ArgEntry* entries = *(ArgEntry**)((char*)arg0 + 4);
    s32 count = *(s32*)((char*)arg0 + 0x10);
    u8 flag = 0;
    s32 j;

    *outStr = 0;
    for (j = 0; j < count; j++) {
        if (entries[j].id0 == id) {
            flag = entries[j].byte8;
            break;
        }
    }
    if (flag == 0) {
        return 0;
    }
    for (j = 0; j < count; j++) {
        if (entries[j].id0 == id) {
            if (entries[j].byte8 != 0) {
                *outStr = entries[j].ptr4;
            }
            break;
        }
    }
    return flag;
}

extern "C" s32 fn_1_1CF660(void* arg0) {
    char* base = lbl_1_data_26DB8;
    s32 limit = fn_1_4B37C(base + 0x1DC, 0);
    s32 match = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 id = fn_1_1BB3CC(arg0, *(char**)(base + 0x178 + i * 4));
        void* foundStr = 0;
        u8 flag = findFlagByte(arg0, id, &foundStr);

        if (flag != 0 && foundStr != 0 && *(s8*)foundStr != 0 &&
            fn_8003D81C(foundStr, base + 0x1B0) != 0 &&
            fn_8003D81C(foundStr, base + 0x1E8) != 0) {
            match++;
        }
    }
    {
        void* mgr3C = *(void**)((char*)fn_1_1A2CC4() + 0x3C);
        s32 sel = (fn_8005A5AC(mgr3C, lbl_1_bss_4AA60) != 0)
                      ? *(s32*)((char*)mgr3C + 0x9C)
                      : *(s32*)((char*)mgr3C + 0x90);
        char* ptr = base + 0x1EC;

        if (limit <= match && sel == match) {
            ptr = *(char**)(base + 0x1CC + sel * 4 - 4);
        }
        fn_1_4B730(base + 0x1F0, fn_1_1A2B38(ptr));
    }
    return 0;
}

extern "C" s32 fn_1_1CF860(void) {
    char* base51154 = lbl_1_bss_51154;
    char* base50D34 = lbl_1_bss_50D34;
    f32 stepF = lbl_1_rodata_171FC * (f32)(u32)stepWord84C0();
    s32 i;

    for (i = 0; i < 4; i++) {
        char* e = base51154 + i * 0x18;
        void* old8 = *(void**)(e + 8);

        refAdd(old8);
        refRelease(*(void**)(e + 0x14));
        *(void**)(e + 0x14) = old8;
        refRelease(*(void**)(e + 8));
        *(void**)(e + 8) = 0;
        *(f32*)(base50D34 + i * 4) = stepF;
    }
    return 0;
}

extern "C" s32 fn_1_1CF998(void* arg0) {
    char* base = lbl_1_data_26DB8;
    char* gbase = lbl_1_bss_50790;
    f32 stepF = lbl_1_rodata_171FC * (f32)(u32)stepWord84C0();
    void* mgr3C = *(void**)((char*)fn_1_1A2CC4() + 0x3C);
    s32 i;
    s32 off4;
    s32 off18;

    for (i = 0, off4 = 0, off18 = 0; i < 4; i++, off4 += 4, off18 += 0x18) {
        void** vt = *(void***)mgr3C;
        s32 res = ((s32 (*)(void*, s32))vt[0x58 / 4])(mgr3C, i);

        if ((u8)res != 0) {
            s32 id = fn_1_1BB3CC(arg0, *(char**)(base + 0xF0 + off4));
            void* foundStr = 0;
            u8 flag = findFlagByte(arg0, id, &foundStr);

            if (flag != 0) {
                void* foundObj = 0;
                s32 j;
                s32 joff;
                char* e = gbase + 0x9C4 + off18;

                for (j = 0, joff = 0; j < 0x10; j++, joff += 8) {
                    char* te = gbase + 0x928 + joff;

                    if (strcmp((char*)foundStr, *(char**)te) == 0) {
                        foundObj = *(void**)(te + 4);
                        break;
                    }
                }
                if (foundObj != *(void**)(e + 8)) {
                    s32 selStored;
                    s32 sel2;
                    s32 mode;
                    void* r1;
                    void* r2;

                    refAdd(*(void**)(e + 8));
                    refRelease(*(void**)(e + 0x14));
                    *(void**)(e + 0x14) = *(void**)(e + 8);
                    refAdd(foundObj);
                    refRelease(*(void**)(e + 8));
                    *(void**)(e + 8) = foundObj;
                    *(f32*)(gbase + 0x5A4 + off4) = stepF;
                    if (*(s32*)(gbase + 0x5B4 + off4) == -1) {
                        u8* used = fn_1_1B8E40(4);
                        s32 sel = -1;
                        s32 k;

                        memset(used, 0, 4);
                        for (k = 0; k < 4; k++) {
                            s32 idx = *(s32*)(gbase + 0x5B4 + k * 4);

                            if (idx >= 0 && idx < 4) {
                                used[idx] = 1;
                            }
                        }
                        for (k = 0; k < 4; k++) {
                            if (used[k] == 0) {
                                sel = k;
                                break;
                            }
                        }
                        fn_1_1B8EB8(used);
                        *(s32*)(gbase + 0x5B4 + off4) = sel;
                    }
                    mode = *(s32*)((char*)fn_1_1A2CC4() + 0x2C);
                    selStored = *(s32*)(gbase + 0x5B4 + off4);
                    sel2 = (mode == 1 || mode == 3) ? selStored : i;
                    fn_1_4B730(*(void**)(base + 0x240 + sel2 * 4),
                               fn_1_1A2B38(base + 0x324));
                    r1 = fn_1_4B4AC(*(void**)(base + 0x290 + off4), 0);
                    fn_1_4B730(*(void**)(base + 0x2C0 + selStored * 4),
                               fn_1_1A2B38((char*)r1));
                    r2 = fn_1_4B4AC(*(void**)(base + 0x144 + off4), 0);
                    fn_1_4B730(*(void**)(base + 0x314 + selStored * 4),
                               fn_1_1A2B38((char*)r2));
                }
            }
        }
    }
    return 0;
}

extern "C" void fn_1_1CFD88(void) {
    char* base = lbl_1_bss_50790;
    void* mgr04 = *(void**)((char*)lbl_1_bss_4C070 + 4);
    void* mgr30 = *(void**)((char*)mgr04 + 8);
    void* res = fn_1_1A2A38();
    Vec3 vec1;
    void* spC = 0;
    void* sp10 = 0;
    void* sp14 = 0;
    s32 i;
    s32 off;

    vec1.x = lbl_1_rodata_171E8;
    vec1.y = lbl_1_rodata_171E8;
    vec1.z = lbl_1_rodata_171E8;
    for (;;) {
        void* sp8 = 0;
        void* resObj;
        s32 t;
        void** vt;

        fn_1_10598(&sp8, lbl_1_bss_4604);
        vt = *(void***)sp8;
        resObj = ((void* (*)(void*))vt[0x8C / 4])(sp8);
        vt = *(void***)resObj;
        t = ((s32 (*)(void*))vt[0x2A4 / 4])(resObj);
        refRelease(sp8);
        if ((u8)t != 0) {
            break;
        }
    }
    for (i = 0, off = 0; i < 0x10; i++, off += 8) {
        void* nameObj;

        lbl_1_bss_4D0F1 = 1;
        refRelease(spC);
        spC = fn_80134B3C(pool58());
        refRelease(sp10);
        sp10 = fn_800F5AD0(pool58());
        fn_8005B9F8(*(void**)((char*)sp10 + 0x20), *(void**)(base + 0x834));
        fn_8005B9F8(*(void**)((char*)sp10 + 0x20), *(void**)(base + 0x844));
        fn_8005B9F8(*(void**)((char*)sp10 + 0x20), *(void**)(base + 0x854));
        fn_8005B9F8(*(void**)((char*)sp10 + 0x20), *(void**)(base + 0x864));
        nameObj = *(void**)(base + 0x928 + off + 4);
        lbl_1_bss_4D0F1 = 0;
        refAdd(nameObj);
        refRelease(sp14);
        sp14 = nameObj;
        fn_80112E94(res, sp10);
        fn_1_1C4D7C(sp10);
        fn_80112E94(sp10, spC);
        fn_1_1C4D7C(spC);
        fn_80112E94(spC, sp14);
        fn_80112E94(spC, *(void**)(base + 0x9B4));
        fn_800A7450((char*)spC + 0x20, lbl_1_rodata_17200,
                    lbl_1_rodata_171EC, lbl_1_rodata_171EC);
        fn_800A70F4((char*)spC + 0x20, &vec1);
        {
            void** vt = *(void***)mgr30;

            ((void (*)(void*))vt[0x58 / 4])(mgr30);
        }
        {
            void** vt = *(void***)mgr30;

            ((void (*)(void*, void*))vt[0x5C / 4])(mgr30, &vec1);
        }
        refRelease(sp14);
        sp14 = 0;
        refRelease(sp10);
        sp10 = 0;
        refRelease(spC);
        spC = 0;
    }
    refRelease(sp14);
    refRelease(sp10);
    refRelease(spC);
}

extern "C" void* fn_1_1D0170(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        refRelease(*(void**)((char*)arg0 + 8));
        refRelease(*(void**)((char*)arg0 + 4));
        refRelease(*(void**)((char*)arg0 + 0));
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
