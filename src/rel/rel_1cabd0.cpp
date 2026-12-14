// REL unit .text 0x1CABD0..0x1CD178 (from tu_1cabd0), .ctors 0x5EC.
//
// Pool object (*lbl_1_bss_4FD8C): +4 mode, +0x18 entry array,
// +0x20 next, +0x24 vert base, +0x28 vert cursor (0x10 units),
// +0x2C push array, +0x34 push next. Entry: +0 vert base (0x10
// stride), +4 count, +8 src, +0xC/+0x10 (floats in CB4F0, s32
// dir/countdown in CBA88/BDD4), +0x14/+0x18 ref objs, +0x1C owner.
//
// fn_1_1CABD0(arg0,arg1): r5=*(arg0+0x3C); if *(r5+4)!=0 return
//   fn_80112E94(arg1, *(r5+0)) (r3=arg1 pass-through); else arg1.
// fn_1_1CAC08(arg0): if fn_8005A5AC(arg0,*4AACC)!=0 (r3 pass-through,
//   draft dropped arg0): if *(arg0+0x28): chain6 =
//   *(*(*(arg0+0x14)+0x30)+8)+8... via +0x20 list; if
//   *(*(chain6+0x20)+8)==1: idx=*(pool+0x20)++, entry=arr18[idx],
//   *(entry+0x1C)=arg0, *(entry+8)=*(*(chain6+0x20)+0x10),
//   CAD2C(entry, ptr10, arr18, chain6, pool) (r4/r5/r6/r7 set at
//   the call; CAD2C reads only r3). Else if
//   A5AC(arg0,*4AB50)!=0 && *(arg0+0x24): same without +0x1C store.
// fn_1_1CAD2C(entry, ...ignored): if *(*4FD8C+4)==1: src=
//   *(entry+8); cntSrc=*(*(src+0xC)+0xC); n=cntSrc/6u; if
//   *(pool+0x28)+n > *(s32*)(265E4+8) (signed >): base=0 else
//   *(pool+0x28)+=n, base=*(pool+0x24)+old*0x10. *(entry+0)=base,
//   *(entry+4)=n. vec=*(80239B28) vec3; A66FC(mat);
//   A72A0(mat, ro17198, ro17198, ro1719C+cfg265E4_f2C);
//   A8D9C(mat,&vec,&vec,1); A72A0(mat, ro17198, ro17198,
//   ro171A0*cfg2C/(f32)n). Loop1 i<n/2 (srawi) and loop2
//   i in [n/2,n): rnd via slot2C on &lbl_1_bss_4FDB4 (embedded
//   object; r3=&global, vt=*global+0x2C) converted (f32)/(2^31);
//   *(base+i*0x10+0xC)=(cfg18-cfg14)*rnd+cfg14;
//   t=(cfg20-cfg1C)*rnd2+cfg1C; vert={vec.x*t,vec.y*t,vec.z*t};
//   A8D9C(mat,&vec,&vec,1). Between: A72A0(mat,17198,17198,171A8),
//   A8D9C, A72A0(mat,17198,17198,171AC*cfg2C/(f32)n).
//   Tail: if *(entry+0x1C) && *(*(entry+0x1C)+0x30):
//   *(entry+0xC)=*(f32*)(that+0x24); *(entry+0x10)=ro17198;
//   sp14=*(*(*(7CA0(that)+0x1C)+0x10)) (addref); 1302C(&spC,
//   7CA0(that),0) release; 12E94(7CA0(that), *(entry+0x14));
//   12E94(*(entry+0x14),sp14); byte +0x50=1 at that; if pool mode
//   ==2: sp10 from +0x70 chain (addref), 1302C(&sp8,*(+0x70),0)
//   release, 12E94(*(own+0x70),*(entry+0x18)), 12E94(
//   *(entry+0x18),sp10), release sp10. Release sp14.
// fn_1_1CB2FC(entry): if *(entry+0): if *(entry+0)==
//   *(pool+0x24)+*(pool+0x28)*0x10-*(entry+4)*0x10 (cmplw):
//   *(pool+0x28)-=*(entry+4); *(entry+0)=0, *(entry+4)=0. If owner
//   +0x30 chain: 1302C(&sp14,7CA0(that),0) release;
//   12E94(7CA0(that), *(*(*(entry+0x14)+0x1C)+0x10));
//   1302C(&sp10,*(entry+0x14),0) release; byte+0x50=0; if mode2:
//   1302C(&spC,*(own+0x70),0) release; 12E94(*(own+0x70),
//   *(*(*(entry+0x18)+0x1C)+0x10)); 1302C(&sp8,*(entry+0x18),0)
//   release. *(entry+0x1C)=0, *(entry+8)=0.
// fn_1_1CB4F0(entry,arg1): if pool mode==1: src=*(entry+8),
//   sub=*(src+0xC); D84A4(&buf) (1-arg; r4 src is leftover);
//   buf.f0/f4/f8=0, buf.fC=*(sub+0xC); slot60(sub,&buf,0);
//   n=*(sub+0xC)/6u. Loop group: sum 6 verts + B10 vec, avg*=ro171B8;
//   A66FC(mat); A72A0(mat,17198,17198, vertC*(f32)arg1);
//   A6F18(mat,&negAvg) (2-arg); scaled vert + avg (vec2);
//   A6FB8(mat,&vec2); 6x A8D9C(mat,v,v,1) v+=stride. slot64.
//   Tail if owner chain: *(entry+0x10)+=cfg265E4_24*(f32)arg1;
//   *(entry+0xC)+=cfg265E4_28*(f32)arg1; fade=max(*(entry+0xC),
//   ro171BC) (bge keeps entryC); A72A0(*(f14+0x20), ro17198,
//   *(entry+0x10), ro17198) (f1/f2/f3 order at CB7C0); if mode2:
//   slot88(*(entry+0x18), *(entry+0x14)+0x20); A70F4(
//   *(f18+0x20), &fadeVec); A70F4(*(f14+0x20), &fadeVec).
// fn_1_1CB888(entry): zero +0/+4/+8/+0x14 (addref check on the
//   just-zeroed +0x14), +0x18/+0x1C=0; release +0x14 (zero);
//   *(entry+0x14)=80134B3C(pool58); release +0x18 (zero);
//   *(entry+0x18)=80134B3C(pool58); return entry.
// fn_1_1CB97C(entry,s16): if entry: release+clear +0x14, +0x18
//   (addic. address guards), release +0x18/+0x14 again (now null);
//   if (s16)arg1>0 fn_80006E00(entry). Return entry.
// fn_1_1CBA88(entry): if !*(entry+0) or !*(entry+0x14) return.
//   step=*(*(*(84C0)+8)+8); sign(dir=*(entry+0xC)): 0:+cfg26618_C,
//   1:-, 2:+cfg26618_10, else:-. *(s32*)(entry+0x10)-=step;
//   f31=(f32)step*sign. While *(s32*)(entry+0x10)<0: sign2(old
//   dir); dir+=(dir==3?-3:1); sign3(new dir); f31 += (f32)old*
//   sign2 + (f32)(-entry10)*sign3 (two fmadds); entry10 +=
//   (newDir<2?cfg26618_0:cfg26618_4) (s32 words). Then buf loop
//   as CBDD4 with factor=((n-1)*ro171C0)-(f32)i, vec2 =
//   {f31,f30(B10+4),f29(B10+8)} added*factor to 6 verts/group.
// fn_1_1CBDD4(entry): same guards. dir even test (lowbit^signbit
//   -signbit==0): pathA sign(dir), f29=(f32)(incr-entry10)*sign
//   (incr = dir<=1?cfg0:cfg4); pathB f29=(f32)(-entry10)*sign.
//   Buf loop as above.
// fn_1_1CC0B0(entry): obj0=*(entry+0); if obj0 && *(obj0+0x28):
//   ratio=ro171C4/cfg26618_8f; vec={ratio,ratio,ro171C4};
//   mat30=*(*(obj0+0x14)+0x30); A70F4(*(mat30+0x10)+0x20,&vec);
//   buf=1BAB18(*(*(obj0+0x28)+0x58),0x200); owner8=*(mat30+8);
//   obj30=*(owner8+0x30); if *(obj30+0x28)==0x464F4E54 ('FONT',
//   subis/cmplwi at CC164): 1E5148(obj30,buf,&sp14,&sp10) else
//   sp14=80147CD8(obj30,buf), sp10=*(f32*)(obj30+0xC).
//   sel = *( *(obj0+0x28)+0x44)&7 switch: 1->0, 2->2, 4->1, else
//   uninitialized (r28 kept). If A5AC(owner8,*55818):
//   spC=sp8=*(f32*)(*(obj0+0x28)+0x40); 1A2AF4(&spC,&sp8) (2-arg;
//   r5 obj28 leftover); 1E4284(owner8,&267EC,sel,spC);
//   1E4284(owner8,buf,sel,spC). 1B8EB8(buf); vec2={ro17198,
//   sp10*((ro171C4/ratio)-ro171C4)*ro171C0, ro17198};
//   A6F18(*(mat30+0x10)+0x20,&vec2). Tail: *(entry+0)=0,
//   *(entry+8)=0 (also the early-out path).
// fn_1_1CC2B4(entry,arg1): if *(entry+0) && !=arg1: CC0B0(entry)
//   (r3 pass-through). If !*(arg1+0x28): *(entry+4)=*(entry+0);
//   return. mat30=*(*(arg1+0x14)+0x30); chain mode
//   *(*(*(mat30+8)+8)+0x20 +8)!=1: return (no store). ptr10=
//   *(chain+0x10); *(entry+8)=*ptr10; *(entry+0)=arg1; vec={
//   cfg26618_8,cfg26618_8,ro171C4}; A70F4(*(mat30+0x10)+0x20,&vec);
//   buf=1BAB18(*(*(arg1+0x28)+0x58),0x200); obj30 as CC0B0 (FONT
//   test at CC398); *(entry+0x14)=strlen(buf); 1B8EB8(buf);
//   vec2={ro17198, (-sp8*(cfg8-ro171C4))/(ro171C8*cfg8), ro17198}
//   (stores at sp10/sp14/sp18); A6F18(*(mat30+0x10)+0x20,&vec2).
//   If *(entry+4)!=*(entry+0): *(entry+0xC)=0,
//   *(entry+0x10)=cfg26618_0word. Else CBDD4(entry). Finally
//   *(entry+4)=*(entry+0) (except the mode!=1 early return).
// fn_1_1CC468(entry): *(entry+0)=0 (+addref check), *(entry+4)=0;
//   release *(entry+0) (zero); *(entry+0)=800F5AD0(pool58).
//   Five creator objects (8008ABC0/800924F0/80089F80/8008C8E0/
//   8009ACD8, each 1-arg pool58 reloaded): slot74(o,&4FD90+4 /
//   0 / 1 / 0 / 0); 8005B9F8(*(entry0+0x20), o). sp14 =
//   80111DA8(pool58); 12E94(entry0,sp14). sp10 word = 1 (rlwinm
//   chain at CC4xx); objC=800DE390(pool58,1);
//   slot54(objC,&sp10,4,0,0). D84A4(&buf); buf 0,0,0,4; slot60.
//   verts: v0=B10 vec3, v1={17198,171CC,17198}, v2={171D0,17198,
//   17198}, v3={171D0,171CC,17198} (stride from buf+0x14). slot64.
//   obj8=8009001C(pool58); if objC addref; release *(obj8+0xC);
//   *(obj8+0xC)=objC; slot90(obj8,4,1,0); slot94(obj8,0,4);
//   8005B9F8(*(sp14+0x20),obj8); release obj8,objC,sp14, then the
//   five creator locals. Return entry.
// fn_1_1CC97C(arg0,s16): if arg0: release *arg0, *arg0=0, release
//   *arg0 again (null), if (s16)arg1>0 80006E00(arg0). Return arg0.
// fn_1_1CCA28(arg0): if *(arg0+4)==0 return. step as above;
//   *(f32*)(arg0+8)-=(f32)step; if <ro17198: *(arg0+4)++;
//   *(f32*)(arg0+8)+=(f32)*(s32*)4FD90; if *(arg0+4)==3 ||
//   *(f32*)(arg0+8)<0: *(arg0+4)=0; CCBD8(arg0,ro17198); return.
//   If *(arg0+4)==1: CCBD8(arg0, *(4FD90+0x14)*((f32)*(s32*)4FD90
//   - *(f32*)(arg0+8))); return. Else CCBD8(arg0,
//   *(4FD90+0x14)**(f32*)(arg0+8)). (CCBD8 r3 is arg0 pass-through
//   at every site.)
// fn_1_1CCB74(arg0): *(arg0+4)=1; *(f32*)(arg0+8)=(f32)*(s32*)
//   4FD90; CCBD8(arg0,ro17198).
// fn_1_1CCBD8(arg0,farg): tgt=*(*(*(arg0+0+0x20)+0x10));
//   vec4={*(4FD90+4),*(4FD90+8),*(4FD90+0xC),farg}; slot74(tgt,&vec4).
// fn_1_1CCC3C(arg0): if *arg0!=0 *arg0=0 (word).
// fn_1_1CCC54(arg0,arg1): vec=6EFC(*(arg0+0)+0x20); scale=(f32)arg1;
//   vec += {*(arg0+4),*(arg0+8),*(arg0+0xC)}*scale componentwise
//   (x+=f4, y+=f8, z+=fC at the stores); 6EE0(*(arg0+0)+0x20,&vec).
//   Both 6EFC/6EE0 are 2-arg (m,&vec); float regs are leftovers.
// fn_1_1CCD08(arg0): push helper (pool idx++ at +0x34, arr +0x2C,
//   id at +0, vec +0xC/+0x10/+0x14 floats from vecobj+0xC..):
//   A5AC(arg0,*4AB40)!=0 (arg0 pass-through): push(
//   *(*(*(arg0+0x14)+0x34)+0x10), *(arg0+0x24)); return.
//   A5AC(arg0,*4AACC): if !*(arg0+0x30): if *(arg0+0x2C) push(
//   *(*(*(arg0+0x14)+0x34)+0x10), *(arg0+0x2C)); if *(arg0+0x28)
//   push(*(*(*(arg0+0x14)+0x30)+0x10), *(arg0+0x28)); return.
//   A5AC(arg0,*4AB50): push(*(*(*(arg0+0x14)+0x30)+0x10),
//   *(arg0+0x24)); return. A5AC(arg0,*4AB48): push(
//   *(*(arg0+0x24)+0x20), *(arg0+0x24)); return. A5AC(arg0,
//   *4AA70): 4 children at +0x7C+i*4 (bounds-checked in retail):
//   if child: c14=*(child+0x14); if *(child+0x2C) push(
//   *(*(c14+0x34)+0x10), *(child+0x2C)); if *(child+0x28) push(
//   *(*(c14+0x30)+0x10), *(child+0x28)); if *(child+0x30) push(
//   *(*(child+0x30)+0x20), *(child+0x30)).
// fn_1_1CD0A4(arg0): if A5AC(arg0,*4AA70)!=0 1BDF74(arg0).
// fn_1_1CD0EC(void): *(4F7D8+0x5DC)=&C10,=&BE0; floats at
//   +0x188/+0x18C/+0x190 = __float_epsilon/max/min; +0x5DC=&AAC0;
//   *(+0x5DC+4)=*(+0x5DC+8)=1; __register_global_object(
//   base+0x5DC, &fn_1_4C430, base+0x5D0, &AAC0, &BE0, base,
//   __float_max, __float_epsilon) (r3..r8/f1/f2 at CD0EC).
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/offsets/stores
// as retail; s32->f32 conversions are C casts (retail's
// 0x4330... double trick), igRef pairs are explicit helpers.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef short s16;
typedef float f32;

extern "C" void fn_1_1CD0EC(void);
#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref_1cabd0 = (void*)fn_1_1CD0EC;
#pragma force_active off

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Entry {
    f32* verts0;   // 0x00
    s32 count4;    // 0x04
    void* src8;    // 0x08
    u32 fC;        // 0x0C (f32 in CB4F0, s32 dir in CBA88/BDD4)
    u32 f10;       // 0x10 (f32 in CB4F0, s32 countdown in CBA88)
    RefObj* f14;   // 0x14
    RefObj* f18;   // 0x18
    void* f1C;     // 0x1C
};

struct Pool {
    char pad0[4];
    s32 mode4;     // 0x04
    char pad8[0x10];
    void** arr18;  // 0x18
    s32 next20;    // 0x20
    void* verts24; // 0x24
    s32 cur28;     // 0x28
    void** arr2C;  // 0x2C
    char pad30[4];
    s32 next34;    // 0x34
};

struct VertBuf {
    s32 f0, f4, f8, fC;
    f32* verts10;  // 0x10
    s32 stride14;  // 0x14
};

struct Vec3 {
    f32 x, y, z;
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_4FD8C;
extern char lbl_1_bss_4FD90[];
extern char lbl_1_bss_4FDB4[];
extern char lbl_1_bss_4F7D8[];
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4AACC;
extern void* lbl_1_bss_4AB40;
extern void* lbl_1_bss_4AB48;
extern void* lbl_1_bss_4AB50;
extern void* lbl_1_bss_4AA70;
extern void* lbl_1_bss_55818;
extern char lbl_1_data_265E4[];
extern char lbl_1_data_26618[];
extern char lbl_1_data_267EC[];
extern char lbl_1_data_AAC0[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];
extern char lbl_80239B10[];
extern char lbl_80239B28[];
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern f32 lbl_1_rodata_17198;
extern f32 lbl_1_rodata_1719C;
extern f32 lbl_1_rodata_171A0;
extern f32 lbl_1_rodata_171A4;
extern f32 lbl_1_rodata_171A8;
extern f32 lbl_1_rodata_171AC;
extern f32 lbl_1_rodata_171B8;
extern f32 lbl_1_rodata_171BC;
extern f32 lbl_1_rodata_171C0;
extern f32 lbl_1_rodata_171C4;
extern f32 lbl_1_rodata_171C8;
extern f32 lbl_1_rodata_171CC;
extern f32 lbl_1_rodata_171D0;

void* fn_80112E94(void* a, void* b);
void fn_8011318C(void* a, void* b);
u8 fn_8005A5AC(void* a, void* b);
void fn_800590E4(void* p);
void fn_8005B9F8(void* owner, void* obj);
void fn_80006E00(void* a);
void* fn_800F5AD0(void* a);
void* fn_80134B3C(void* a);
void fn_8011302C(void** out, void* obj, s32 idx);
s32 fn_1_1C7CA0(void* a);
void fn_800A66FC(void* a);
void fn_800A72A0(void* out, f32 x, f32 y, f32 z);
void fn_800A8D9C(void* m, void* in, void* out, s32 count);
void fn_800A6F18(void* m, void* v);
void fn_800A6FB8(void* m, void* v);
void fn_800A70F4(void* m, void* s);
void fn_800A6EFC(void* m, void* v);
void fn_800A6EE0(void* m, void* v);
void fn_800D84A4(void* buf);
void* fn_8008ABC0(void* a);
void* fn_800924F0(void* a);
void* fn_80089F80(void* a);
void* fn_8008C8E0(void* a);
void* fn_8009ACD8(void* a);
void* fn_80111DA8(void* a);
void* fn_800DE390(void* a, s32 b);
void* fn_8009001C(void* a);
char* fn_1_1BAB18(void* a, s32 b);
void fn_1_1B8EB8(void* p);
void fn_1_1BDF74(void* a);
void fn_1_1E4284(void* a, char* b, s32 c, f32 d);
void fn_1_1E5148(void* a, char* b, f32* c, f32* d);
f32 fn_80147CD8(void* a, char* b);
void fn_1_1A2AF4(f32* a, f32* b);
void __register_global_object(void* object, void* dtor, void* node,
                              void* a, void* b, void* c, f32 f1, f32 f2);
void fn_1_4C430(void);
u32 strlen(char* s);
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

static inline f32 sign26618(s32 dir) {
    char* cfg = lbl_1_data_26618;

    switch (dir) {
    case 0:
        return *(f32*)(cfg + 0xC);
    case 1:
        return -*(f32*)(cfg + 0xC);
    case 2:
        return *(f32*)(cfg + 0x10);
    default:
        return -*(f32*)(cfg + 0x10);
    }
}

static inline void pushCCD08(Pool* pool, s32 id, void* vecObj) {
    s32 idx = pool->next34;
    void* dst;

    pool->next34 = idx + 1;
    dst = pool->arr2C[idx];
    *(s32*)dst = id;
    *(f32*)((char*)dst + 4) = *(f32*)((char*)vecObj + 0xC);
    *(f32*)((char*)dst + 8) = *(f32*)((char*)vecObj + 0x10);
    *(f32*)((char*)dst + 0xC) = *(f32*)((char*)vecObj + 0x14);
}

extern "C" void fn_1_1CCBD8(void* arg0, f32 farg);
extern "C" void fn_1_1CBDD4(Entry* entry);
extern "C" void fn_1_1CAD2C(void* entry, void* a2, void* a3, void* a4, void* a5);
extern "C" void fn_1_1CC0B0(Entry* entry);

extern "C" void* fn_1_1CABD0(void* arg0, void* arg1) {
    void* r5 = *(void**)((char*)arg0 + 0x3C);

    if (*(s32*)((char*)r5 + 4) != 0) {
        return fn_80112E94(arg1, *(void**)r5);
    }
    return arg1;
}

extern "C" void fn_1_1CAC08(void* arg0) {
    if (fn_8005A5AC(arg0, lbl_1_bss_4AACC) != 0) {
        if (*(u32*)((char*)arg0 + 0x28) != 0) {
            void* chain6 = *(void**)((char*)*(void**)((char*)*(void**)((char*)arg0 + 0x14) + 0x30) + 8);
            void* list20;

            chain6 = *(void**)((char*)chain6 + 8);
            list20 = *(void**)((char*)chain6 + 0x20);
            if (*(s32*)((char*)list20 + 8) == 1) {
                Pool* pool = (Pool*)lbl_1_bss_4FD8C;
                s32 idx = pool->next20;
                void* entry = pool->arr18[idx];
                void* ptr10 = *(void**)((char*)list20 + 0x10);

                pool->next20 = idx + 1;
                *(void**)((char*)entry + 0x1C) = arg0;
                *(s32*)((char*)entry + 8) = *(s32*)ptr10;
                fn_1_1CAD2C(entry, ptr10, pool->arr18, chain6, pool);
            }
        }
        return;
    }
    if (fn_8005A5AC(arg0, lbl_1_bss_4AB50) != 0 &&
        *(u32*)((char*)arg0 + 0x24) != 0) {
        void* chain6 = *(void**)((char*)*(void**)((char*)*(void**)((char*)arg0 + 0x14) + 0x30) + 8);
        void* list20;

        chain6 = *(void**)((char*)chain6 + 8);
        list20 = *(void**)((char*)chain6 + 0x20);
        if (*(s32*)((char*)list20 + 8) == 1) {
            Pool* pool = (Pool*)lbl_1_bss_4FD8C;
            s32 idx = pool->next20;
            void* entry = pool->arr18[idx];
            void* ptr10 = *(void**)((char*)list20 + 0x10);

            pool->next20 = idx + 1;
            *(s32*)((char*)entry + 8) = *(s32*)ptr10;
            fn_1_1CAD2C(entry, ptr10, pool->arr18, chain6, pool);
        }
    }
}

extern "C" void fn_1_1CAD2C(void* entryP, void* a2, void* a3, void* a4, void* a5) {
    Entry* entry = (Entry*)entryP;
    Pool* pool = (Pool*)lbl_1_bss_4FD8C;
    char* cfg = lbl_1_data_265E4;
    char mat[0x40];
    Vec3 vec;
    u32 n;
    u32 half;
    s32 i;
    s32 off;

    (void)a2; (void)a3; (void)a4; (void)a5;
    if (pool->mode4 == 1) {
        void* src = entry->src8;
        u32 cntSrc = *(u32*)((char*)*(void**)((char*)src + 0xC) + 0xC);
        s32 cur;
        f32* verts;

        n = cntSrc / 6;
        cur = pool->cur28;
        if (cur + (s32)n > *(s32*)(cfg + 8)) {
            entry->verts0 = 0;
        } else {
            pool->cur28 = cur + (s32)n;
            entry->verts0 = (f32*)((char*)pool->verts24 + cur * 0x10);
        }
        entry->count4 = (s32)n;
        vec.x = *(f32*)(lbl_80239B28 + 0);
        vec.y = *(f32*)(lbl_80239B28 + 4);
        vec.z = *(f32*)(lbl_80239B28 + 8);
        fn_800A66FC(mat);
        fn_800A72A0(mat, lbl_1_rodata_17198, lbl_1_rodata_17198,
                    lbl_1_rodata_1719C + *(f32*)(cfg + 0x2C));
        fn_800A8D9C(mat, &vec, &vec, 1);
        fn_800A72A0(mat, lbl_1_rodata_17198, lbl_1_rodata_17198,
                    lbl_1_rodata_171A0 * *(f32*)(cfg + 0x2C) / (f32)n);
        half = n >> 1;
        verts = entry->verts0;
        for (i = 0, off = 0; i < (s32)half; i++, off += 0x10) {
            s32 r1;
            s32 r2;
            f32 lo1, hi1, v1, lo2, hi2, v2, t;
            void** vt = *(void***)lbl_1_bss_4FDB4;
            f32* vert;

            r1 = ((s32 (*)(void*))vt[0x2C / 4])(lbl_1_bss_4FDB4);
            lo1 = *(f32*)(cfg + 0x14);
            hi1 = *(f32*)(cfg + 0x18);
            v1 = hi1 - lo1;
            *(f32*)((char*)verts + off + 0xC) =
                v1 * ((f32)r1 / 2147483648.0f) + lo1;
            vt = *(void***)lbl_1_bss_4FDB4;
            r2 = ((s32 (*)(void*))vt[0x2C / 4])(lbl_1_bss_4FDB4);
            lo2 = *(f32*)(cfg + 0x1C);
            hi2 = *(f32*)(cfg + 0x20);
            v2 = hi2 - lo2;
            t = v2 * ((f32)r2 / 2147483648.0f) + lo2;
            vert = (f32*)((char*)verts + off);
            vert[0] = vec.x * t;
            vert[1] = vec.y * t;
            vert[2] = vec.z * t;
            fn_800A8D9C(mat, &vec, &vec, 1);
        }
        fn_800A72A0(mat, lbl_1_rodata_17198, lbl_1_rodata_17198,
                    lbl_1_rodata_171A8);
        fn_800A8D9C(mat, &vec, &vec, 1);
        fn_800A72A0(mat, lbl_1_rodata_17198, lbl_1_rodata_17198,
                    lbl_1_rodata_171AC * *(f32*)(cfg + 0x2C) / (f32)n);
        for (i = (s32)half, off = (s32)half * 0x10; i < (s32)n; i++, off += 0x10) {
            s32 r1;
            s32 r2;
            f32 lo1, hi1, v1, lo2, hi2, v2, t;
            void** vt = *(void***)lbl_1_bss_4FDB4;
            f32* vert;

            r1 = ((s32 (*)(void*))vt[0x2C / 4])(lbl_1_bss_4FDB4);
            lo1 = *(f32*)(cfg + 0x14);
            hi1 = *(f32*)(cfg + 0x18);
            v1 = hi1 - lo1;
            *(f32*)((char*)verts + off + 0xC) =
                v1 * ((f32)r1 / 2147483648.0f) + lo1;
            vt = *(void***)lbl_1_bss_4FDB4;
            r2 = ((s32 (*)(void*))vt[0x2C / 4])(lbl_1_bss_4FDB4);
            lo2 = *(f32*)(cfg + 0x1C);
            hi2 = *(f32*)(cfg + 0x20);
            v2 = hi2 - lo2;
            t = v2 * ((f32)r2 / 2147483648.0f) + lo2;
            vert = (f32*)((char*)verts + off);
            vert[0] = vec.x * t;
            vert[1] = vec.y * t;
            vert[2] = vec.z * t;
            fn_800A8D9C(mat, &vec, &vec, 1);
        }
    }
    if (entry->f1C != 0 &&
        *(void***)((char*)entry->f1C + 0x30) != 0) {
        void* own30 = *(void**)((char*)entry->f1C + 0x30);
        void* sp14;
        void* sp10;

        *(f32*)((char*)entry + 0xC) = *(f32*)((char*)own30 + 0x24);
        *(f32*)((char*)entry + 0x10) = lbl_1_rodata_17198;
        {
            void* t = (void*)fn_1_1C7CA0(own30);
            void* a = *(void**)((char*)t + 0x1C);
            void* b = *(void**)((char*)a + 0x10);

            sp14 = *(void**)b;
        }
        refAdd(sp14);
        {
            void* spC;
            void* t = (void*)fn_1_1C7CA0(own30);

            spC = 0;
            fn_8011302C(&spC, t, 0);
            refRelease(spC);
        }
        fn_80112E94((void*)fn_1_1C7CA0(own30), entry->f14);
        fn_80112E94(entry->f14, sp14);
        *(u8*)((char*)own30 + 0x50) = 1;
        if (pool->mode4 == 2) {
            void* own70 = *(void**)((char*)entry->f1C + 0x70);

            sp10 = *(void**)((char*)*(void**)((char*)*(void**)((char*)own70 + 0x1C) + 0x10));
            refAdd(sp10);
            {
                void* sp8 = 0;

                fn_8011302C(&sp8, own70, 0);
                refRelease(sp8);
            }
            fn_80112E94(own70, entry->f18);
            fn_80112E94(entry->f18, sp10);
            refRelease(sp10);
        }
        refRelease(sp14);
    }
}

extern "C" void fn_1_1CB2FC(Entry* entry) {
    Pool* pool = (Pool*)lbl_1_bss_4FD8C;

    if (entry->verts0 != 0) {
        s32 idx = entry->count4;

        if (entry->verts0 ==
            (f32*)((char*)pool->verts24 + pool->cur28 * 0x10 - idx * 0x10)) {
            pool->cur28 = pool->cur28 - idx;
        }
        entry->verts0 = 0;
        entry->count4 = 0;
    }
    if (entry->f1C != 0 &&
        *(void***)((char*)entry->f1C + 0x30) != 0) {
        void* own30 = *(void**)((char*)entry->f1C + 0x30);
        void* sp14 = 0;
        void* sp10 = 0;

        fn_8011302C(&sp14, (void*)fn_1_1C7CA0(own30), 0);
        refRelease(sp14);
        {
            void* a14 = *(void**)((char*)entry->f14 + 0x1C);
            void* b10 = *(void**)((char*)a14 + 0x10);

            fn_80112E94((void*)fn_1_1C7CA0(own30), *(void**)b10);
        }
        fn_8011302C(&sp10, entry->f14, 0);
        refRelease(sp10);
        *(u8*)((char*)own30 + 0x50) = 0;
        if (pool->mode4 == 2) {
            void* own70 = *(void**)((char*)entry->f1C + 0x70);
            void* spC = 0;
            void* sp8 = 0;

            fn_8011302C(&spC, own70, 0);
            refRelease(spC);
            {
                void* a18 = *(void**)((char*)entry->f18 + 0x1C);
                void* b10 = *(void**)((char*)a18 + 0x10);

                fn_80112E94(own70, *(void**)b10);
            }
            fn_8011302C(&sp8, entry->f18, 0);
            refRelease(sp8);
        }
    }
    entry->f1C = 0;
    entry->src8 = 0;
}

extern "C" void fn_1_1CB4F0(Entry* entry, s32 arg1) {
    Pool* pool = (Pool*)lbl_1_bss_4FD8C;
    char* cfg = lbl_1_data_265E4;

    if (pool->mode4 == 1) {
        void* src = entry->src8;
        void* sub = *(void**)((char*)src + 0xC);
        VertBuf buf;
        char mat[0x40];
        u32 n;
        s32 i;
        s32 off;
        f32 arg1f = (f32)arg1;

        fn_800D84A4(&buf);
        buf.f0 = 0;
        buf.f4 = 0;
        buf.f8 = 0;
        buf.fC = *(s32*)((char*)sub + 0xC);
        {
            void** vt = *(void***)sub;
            ((void (*)(void*, void*, s32))vt[0x60 / 4])(sub, &buf, 0);
        }
        n = *(u32*)((char*)sub + 0xC) / 6;
        for (i = 0, off = 0; i < (s32)n; i++, off += 0x10) {
            f32 sx, sy, sz, ax, ay, az;
            f32* v = buf.verts10;
            s32 j;
            Vec3 neg;
            Vec3 scaled;
            Vec3 vec2;
            f32* vert;

            sx = *(f32*)(lbl_80239B10 + 0);
            sy = *(f32*)(lbl_80239B10 + 4);
            sz = *(f32*)(lbl_80239B10 + 8);
            v = (f32*)((char*)buf.verts10 + i * 6 * buf.stride14);
            for (j = 0; j < 6; j++) {
                sx += v[0];
                sy += v[1];
                sz += v[2];
                v = (f32*)((char*)v + buf.stride14);
            }
            ax = sx * lbl_1_rodata_171B8;
            ay = sy * lbl_1_rodata_171B8;
            az = sz * lbl_1_rodata_171B8;
            v = (f32*)((char*)buf.verts10 + i * 6 * buf.stride14);
            fn_800A66FC(mat);
            fn_800A72A0(mat, lbl_1_rodata_17198, lbl_1_rodata_17198,
                        *(f32*)((char*)entry->verts0 + off + 0xC) * arg1f);
            neg.x = -ax;
            neg.y = -ay;
            neg.z = -az;
            fn_800A6F18(mat, &neg);
            vert = (f32*)((char*)entry->verts0 + off);
            scaled.x = vert[0] * arg1f;
            scaled.y = vert[1] * arg1f;
            scaled.z = vert[2] * arg1f;
            vec2.x = ax + scaled.x;
            vec2.y = ay + scaled.y;
            vec2.z = az + scaled.z;
            fn_800A6FB8(mat, &vec2);
            for (j = 0; j < 6; j++) {
                fn_800A8D9C(mat, v, v, 1);
                v = (f32*)((char*)v + buf.stride14);
            }
        }
        {
            void** vt = *(void***)sub;
            ((void (*)(void*, void*, s32))vt[0x64 / 4])(sub, &buf, 0);
        }
    }
    if (entry->f1C != 0 &&
        *(void***)((char*)entry->f1C + 0x30) != 0) {
        f32 fade;
        Vec3 fadeVec;
        f32 arg1f = (f32)arg1;

        *(f32*)((char*)entry + 0x10) =
            *(f32*)(cfg + 0x24) * arg1f + *(f32*)((char*)entry + 0x10);
        *(f32*)((char*)entry + 0xC) =
            *(f32*)(cfg + 0x28) * arg1f + *(f32*)((char*)entry + 0xC);
        fade = lbl_1_rodata_171BC;
        if (*(f32*)((char*)entry + 0xC) >= fade) {
            fade = *(f32*)((char*)entry + 0xC);
        }
        fn_800A72A0((char*)entry->f14 + 0x20, lbl_1_rodata_17198,
                    *(f32*)((char*)entry + 0x10), lbl_1_rodata_17198);
        if (pool->mode4 == 2) {
            void** vt = *(void***)entry->f18;

            ((void (*)(void*, void*))vt[0x88 / 4])(
                entry->f18, (char*)entry->f14 + 0x20);
            fadeVec.x = fade;
            fadeVec.y = fade;
            fadeVec.z = fade;
            fn_800A70F4((char*)entry->f18 + 0x20, &fadeVec);
        }
        fadeVec.x = fade;
        fadeVec.y = fade;
        fadeVec.z = fade;
        fn_800A70F4((char*)entry->f14 + 0x20, &fadeVec);
    }
}

extern "C" Entry* fn_1_1CB888(Entry* entry) {
    void* pool58;

    entry->verts0 = 0;
    entry->count4 = 0;
    entry->src8 = 0;
    entry->f14 = 0;
    refAdd(entry->f14);
    entry->f18 = 0;
    entry->f1C = 0;
    refRelease(entry->f14);
    pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);
    entry->f14 = (RefObj*)fn_80134B3C(pool58);
    refRelease(entry->f18);
    pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);
    entry->f18 = (RefObj*)fn_80134B3C(pool58);
    return entry;
}

extern "C" Entry* fn_1_1CB97C(Entry* entry, s16 arg1) {
    if (entry != 0) {
        refRelease(entry->f14);
        entry->f14 = 0;
        refRelease(entry->f18);
        entry->f18 = 0;
        refRelease(entry->f18);
        refRelease(entry->f14);
        if (arg1 > 0) {
            fn_80006E00(entry);
        }
    }
    return entry;
}

extern "C" void fn_1_1CBA88(Entry* entry) {
    if (entry->verts0 == 0 || entry->f14 == 0) {
        return;
    }
    {
        s32 step = *(s32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 8);
        f32 f31v;
        f32 f30v = *(f32*)(lbl_80239B10 + 4);
        f32 f29v = *(f32*)(lbl_80239B10 + 8);
        char* cfg = lbl_1_data_26618;
        void* src;
        void* sub;
        VertBuf buf;
        u32 n;
        s32 i;

        f31v = (f32)step * sign26618(*(s32*)&entry->fC);
        *(s32*)&entry->f10 = *(s32*)&entry->f10 - step;
        while (*(s32*)&entry->f10 < 0) {
            s32 old10 = *(s32*)&entry->f10;
            s32 dir = *(s32*)&entry->fC;
            s32 ndir;
            s32 incr;

            f31v = f31v + (f32)old10 * sign26618(dir);
            ndir = dir + (dir == 3 ? -3 : 1);
            entry->fC = (u32)ndir;
            f31v = f31v + (f32)(-old10) * sign26618(ndir);
            incr = (ndir < 2) ? *(s32*)(cfg + 0) : *(s32*)(cfg + 4);
            *(s32*)&entry->f10 = *(s32*)&entry->f10 + incr;
        }
        src = entry->src8;
        sub = *(void**)((char*)src + 0xC);
        fn_800D84A4(&buf);
        buf.f0 = 0;
        buf.f4 = 0;
        buf.f8 = 0;
        buf.fC = *(s32*)((char*)sub + 0xC);
        {
            void** vt = *(void***)sub;
            ((void (*)(void*, void*, s32))vt[0x60 / 4])(sub, &buf, 0);
        }
        n = *(u32*)((char*)sub + 0xC) / 6;
        for (i = 0; i < (s32)n; i++) {
            f32 factor = ((f32)((s32)n - 1) * lbl_1_rodata_171C0) - (f32)i;
            f32* v = (f32*)((char*)buf.verts10 + i * 6 * buf.stride14);
            s32 j;

            for (j = 0; j < 6; j++) {
                v[0] += f31v * factor;
                v[1] += f30v * factor;
                v[2] += f29v * factor;
                v = (f32*)((char*)v + buf.stride14);
            }
        }
        {
            void** vt = *(void***)sub;
            ((void (*)(void*, void*, s32))vt[0x64 / 4])(sub, &buf, 0);
        }
    }
}

extern "C" void fn_1_1CBDD4(Entry* entry) {
    if (entry->verts0 == 0 || entry->f14 == 0) {
        return;
    }
    {
        s32 dir = *(s32*)&entry->fC;
        u32 udir = (u32)dir;
        u32 signbit = udir >> 31;
        u32 lowbit = udir & 1;
        f32 f29v;
        f32 f31v = *(f32*)(lbl_80239B10 + 4);
        f32 f30v = *(f32*)(lbl_80239B10 + 8);
        char* cfg = lbl_1_data_26618;
        void* src;
        void* sub;
        VertBuf buf;
        u32 n;
        s32 i;

        if (((lowbit ^ signbit) - signbit) == 0) {
            s32 incr = (dir <= 1) ? *(s32*)(cfg + 0) : *(s32*)(cfg + 4);

            f29v = (f32)(incr - *(s32*)&entry->f10) * sign26618(dir);
        } else {
            f29v = (f32)(-(s32)*(s32*)&entry->f10) * sign26618(dir);
        }
        src = entry->src8;
        sub = *(void**)((char*)src + 0xC);
        fn_800D84A4(&buf);
        buf.f0 = 0;
        buf.f4 = 0;
        buf.f8 = 0;
        buf.fC = *(s32*)((char*)sub + 0xC);
        {
            void** vt = *(void***)sub;
            ((void (*)(void*, void*, s32))vt[0x60 / 4])(sub, &buf, 0);
        }
        n = *(u32*)((char*)sub + 0xC) / 6;
        for (i = 0; i < (s32)n; i++) {
            f32 factor = ((f32)((s32)n - 1) * lbl_1_rodata_171C0) - (f32)i;
            f32* v = (f32*)((char*)buf.verts10 + i * 6 * buf.stride14);
            s32 j;

            for (j = 0; j < 6; j++) {
                v[0] += f29v * factor;
                v[1] += f31v * factor;
                v[2] += f30v * factor;
                v = (f32*)((char*)v + buf.stride14);
            }
        }
        {
            void** vt = *(void***)sub;
            ((void (*)(void*, void*, s32))vt[0x64 / 4])(sub, &buf, 0);
        }
    }
}

extern "C" void fn_1_1CC0B0(Entry* entry) {
    void* obj0 = entry->verts0;
    char* cfg = lbl_1_data_26618;

    if (obj0 != 0 && *(void**)((char*)obj0 + 0x28) != 0) {
        f32 ratio;
        Vec3 vec;
        void* mat30;
        char* buf;
        void* owner8;
        void* obj30;
        f32 sp14f;
        f32 sp10f;
        s32 sel;
        s32 mask;

        ratio = lbl_1_rodata_171C4 / *(f32*)(cfg + 8);
        vec.x = ratio;
        vec.y = ratio;
        vec.z = lbl_1_rodata_171C4;
        mat30 = *(void**)((char*)*(void**)((char*)obj0 + 0x14) + 0x30);
        fn_800A70F4((char*)*(void**)((char*)mat30 + 0x10) + 0x20, &vec);
        buf = fn_1_1BAB18(*(void**)((char*)*(void**)((char*)obj0 + 0x28) + 0x58), 0x200);
        owner8 = *(void**)((char*)mat30 + 8);
        obj30 = *(void**)((char*)owner8 + 0x30);
        if (*(u32*)((char*)obj30 + 0x28) == 0x464F4E54u) {
            fn_1_1E5148(obj30, buf, &sp14f, &sp10f);
        } else {
            sp14f = fn_80147CD8(obj30, buf);
            sp10f = *(f32*)((char*)obj30 + 0xC);
        }
        mask = *(s32*)((char*)*(void**)((char*)obj0 + 0x28) + 0x44) & 7;
        switch (mask) {
        case 1:
            sel = 0;
            break;
        case 2:
            sel = 2;
            break;
        case 4:
            sel = 1;
            break;
        default:
            break;
        }
        if (fn_8005A5AC(owner8, lbl_1_bss_55818) != 0) {
            f32 spC = *(f32*)((char*)*(void**)((char*)obj0 + 0x28) + 0x40);
            f32 sp8 = *(f32*)((char*)*(void**)((char*)obj0 + 0x28) + 0x40);

            fn_1_1A2AF4(&spC, &sp8);
            fn_1_1E4284(owner8, lbl_1_data_267EC, sel, spC);
            fn_1_1E4284(owner8, buf, sel, spC);
        }
        fn_1_1B8EB8(buf);
        {
            Vec3 v2;

            v2.x = lbl_1_rodata_17198;
            v2.y = sp10f * ((lbl_1_rodata_171C4 / ratio) - lbl_1_rodata_171C4) *
                   lbl_1_rodata_171C0;
            v2.z = lbl_1_rodata_17198;
            fn_800A6F18((char*)*(void**)((char*)mat30 + 0x10) + 0x20, &v2);
        }
    }
    entry->verts0 = 0;
    entry->src8 = 0;
}

extern "C" void fn_1_1CC2B4(Entry* entry, void* arg1) {
    char* cfg = lbl_1_data_26618;

    if (entry->verts0 != 0 && entry->verts0 != (f32*)arg1) {
        fn_1_1CC0B0(entry);
    }
    if (*(void**)((char*)arg1 + 0x28) == 0) {
        entry->count4 = (s32)entry->verts0;
        return;
    }
    {
        void* mat30 = *(void**)((char*)*(void**)((char*)arg1 + 0x14) + 0x30);
        void* chain;
        void* ptr10;
        Vec3 vec;
        char* buf;
        void* owner8;
        void* obj30;
        f32 spCf;
        f32 sp8f;

        chain = *(void**)((char*)*(void**)((char*)*(void**)((char*)mat30 + 8) + 8) + 0x20);
        if (*(s32*)((char*)chain + 8) != 1) {
            return;
        }
        ptr10 = *(void**)((char*)chain + 0x10);
        entry->src8 = *(void**)ptr10;
        entry->verts0 = (f32*)arg1;
        vec.x = *(f32*)(cfg + 8);
        vec.y = *(f32*)(cfg + 8);
        vec.z = lbl_1_rodata_171C4;
        fn_800A70F4((char*)*(void**)((char*)mat30 + 0x10) + 0x20, &vec);
        buf = fn_1_1BAB18(*(void**)((char*)*(void**)((char*)arg1 + 0x28) + 0x58), 0x200);
        owner8 = *(void**)((char*)mat30 + 8);
        obj30 = *(void**)((char*)owner8 + 0x30);
        if (*(u32*)((char*)obj30 + 0x28) == 0x464F4E54u) {
            fn_1_1E5148(obj30, buf, &spCf, &sp8f);
        } else {
            spCf = fn_80147CD8(obj30, buf);
            sp8f = *(f32*)((char*)obj30 + 0xC);
        }
        entry->f14 = (RefObj*)(u32)strlen(buf);
        fn_1_1B8EB8(buf);
        {
            Vec3 v2;
            f32 denom = lbl_1_rodata_171C8 * vec.y;

            v2.x = lbl_1_rodata_17198;
            v2.y = (-sp8f * (vec.y - lbl_1_rodata_171C4)) / denom;
            v2.z = lbl_1_rodata_17198;
            fn_800A6F18((char*)*(void**)((char*)mat30 + 0x10) + 0x20, &v2);
        }
        if (entry->count4 != (s32)entry->verts0) {
            entry->fC = 0;
            *(s32*)&entry->f10 = *(s32*)(cfg + 0);
        } else {
            fn_1_1CBDD4(entry);
        }
    }
    entry->count4 = (s32)entry->verts0;
}

extern "C" Entry* fn_1_1CC468(Entry* entry) {
    void* pool58;
    RefObj* sp28;
    RefObj* sp24;
    RefObj* sp20;
    RefObj* sp1C;
    RefObj* sp18;
    RefObj* sp14;
    RefObj* objC;
    RefObj* obj8;
    s32 sp10w;
    VertBuf buf;
    f32* vert;
    s32 stride;

    entry->verts0 = 0;
    refAdd(entry->verts0);
    entry->count4 = 0;
    refRelease(entry->verts0);
    pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);
    entry->verts0 = (f32*)fn_800F5AD0(pool58);
    sp28 = (RefObj*)fn_8008ABC0(*(void**)((char*)lbl_1_bss_730 + 0x58));
    {
        void** vt = *(void***)sp28;
        ((void (*)(void*, void*))vt[0x74 / 4])(sp28, lbl_1_bss_4FD90 + 4);
    }
    fn_8005B9F8(*(void**)((char*)entry->verts0 + 0x20), sp28);
    sp24 = (RefObj*)fn_800924F0(*(void**)((char*)lbl_1_bss_730 + 0x58));
    {
        void** vt = *(void***)sp24;
        ((void (*)(void*, void*))vt[0x74 / 4])(sp24, 0);
    }
    fn_8005B9F8(*(void**)((char*)entry->verts0 + 0x20), sp24);
    sp20 = (RefObj*)fn_80089F80(*(void**)((char*)lbl_1_bss_730 + 0x58));
    {
        void** vt = *(void***)sp20;
        ((void (*)(void*, void*))vt[0x74 / 4])(sp20, (void*)1);
    }
    fn_8005B9F8(*(void**)((char*)entry->verts0 + 0x20), sp20);
    sp1C = (RefObj*)fn_8008C8E0(*(void**)((char*)lbl_1_bss_730 + 0x58));
    {
        void** vt = *(void***)sp1C;
        ((void (*)(void*, void*))vt[0x74 / 4])(sp1C, 0);
    }
    fn_8005B9F8(*(void**)((char*)entry->verts0 + 0x20), sp1C);
    sp18 = (RefObj*)fn_8009ACD8(*(void**)((char*)lbl_1_bss_730 + 0x58));
    {
        void** vt = *(void***)sp18;
        ((void (*)(void*, void*))vt[0x74 / 4])(sp18, 0);
    }
    fn_8005B9F8(*(void**)((char*)entry->verts0 + 0x20), sp18);
    sp14 = (RefObj*)fn_80111DA8(*(void**)((char*)lbl_1_bss_730 + 0x58));
    fn_80112E94(entry->verts0, sp14);
    sp10w = 1;
    objC = (RefObj*)fn_800DE390(*(void**)((char*)lbl_1_bss_730 + 0x58), 1);
    {
        void** vt = *(void***)objC;
        ((void (*)(void*, void*, s32, s32, s32))vt[0x54 / 4])(objC, &sp10w, 4, 0, 0);
    }
    fn_800D84A4(&buf);
    buf.f0 = 0;
    buf.f4 = 0;
    buf.f8 = 0;
    buf.fC = 4;
    {
        void** vt = *(void***)objC;
        ((void (*)(void*, void*, s32))vt[0x60 / 4])(objC, &buf, 0);
    }
    stride = buf.stride14;
    vert = buf.verts10;
    vert[0] = *(f32*)(lbl_80239B10 + 0);
    vert[1] = *(f32*)(lbl_80239B10 + 4);
    vert[2] = *(f32*)(lbl_80239B10 + 8);
    vert = (f32*)((char*)vert + stride);
    vert[0] = lbl_1_rodata_17198;
    vert[1] = lbl_1_rodata_171CC;
    vert[2] = lbl_1_rodata_17198;
    vert = (f32*)((char*)vert + stride);
    vert[0] = lbl_1_rodata_171D0;
    vert[1] = lbl_1_rodata_17198;
    vert[2] = lbl_1_rodata_17198;
    vert = (f32*)((char*)vert + stride);
    vert[0] = lbl_1_rodata_171D0;
    vert[1] = lbl_1_rodata_171CC;
    vert[2] = lbl_1_rodata_17198;
    {
        void** vt = *(void***)objC;
        ((void (*)(void*, void*, s32))vt[0x64 / 4])(objC, &buf, 0);
    }
    obj8 = (RefObj*)fn_8009001C(*(void**)((char*)lbl_1_bss_730 + 0x58));
    refAdd(objC);
    refRelease(*(RefObj**)((char*)obj8 + 0xC));
    *(void**)((char*)obj8 + 0xC) = objC;
    {
        void** vt = *(void***)obj8;
        ((void (*)(void*, s32, s32, s32))vt[0x90 / 4])(obj8, 4, 1, 0);
    }
    {
        void** vt = *(void***)obj8;
        ((void (*)(void*, s32, s32))vt[0x94 / 4])(obj8, 0, 4);
    }
    fn_8005B9F8(*(void**)((char*)sp14 + 0x20), obj8);
    refRelease(obj8);
    refRelease(objC);
    refRelease(sp14);
    refRelease(sp18);
    refRelease(sp1C);
    refRelease(sp20);
    refRelease(sp24);
    refRelease(sp28);
    return entry;
}

extern "C" void* fn_1_1CC97C(void** arg0, s16 arg1) {
    if (arg0 != 0) {
        refRelease(*arg0);
        *arg0 = 0;
        refRelease(*arg0);
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}

extern "C" void fn_1_1CCA28(void* arg0) {
    f32 stepF;
    f32 periodF;

    if (*(s32*)((char*)arg0 + 4) == 0) {
        return;
    }
    stepF = (f32)*(s32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 8);
    *(f32*)((char*)arg0 + 8) = *(f32*)((char*)arg0 + 8) - stepF;
    if (*(f32*)((char*)arg0 + 8) < lbl_1_rodata_17198) {
        *(s32*)((char*)arg0 + 4) = *(s32*)((char*)arg0 + 4) + 1;
        periodF = (f32)*(s32*)lbl_1_bss_4FD90;
        *(f32*)((char*)arg0 + 8) = *(f32*)((char*)arg0 + 8) + periodF;
        if (*(s32*)((char*)arg0 + 4) == 3 ||
            *(f32*)((char*)arg0 + 8) < lbl_1_rodata_17198) {
            *(s32*)((char*)arg0 + 4) = 0;
            fn_1_1CCBD8(arg0, lbl_1_rodata_17198);
            return;
        }
    }
    if (*(s32*)((char*)arg0 + 4) == 1) {
        periodF = (f32)*(s32*)lbl_1_bss_4FD90;
        fn_1_1CCBD8(arg0, *(f32*)(lbl_1_bss_4FD90 + 0x14) *
                              (periodF - *(f32*)((char*)arg0 + 8)));
        return;
    }
    fn_1_1CCBD8(arg0, *(f32*)(lbl_1_bss_4FD90 + 0x14) *
                          *(f32*)((char*)arg0 + 8));
}

extern "C" void fn_1_1CCB74(void* arg0) {
    *(s32*)((char*)arg0 + 4) = 1;
    *(f32*)((char*)arg0 + 8) = (f32)*(s32*)lbl_1_bss_4FD90;
    fn_1_1CCBD8(arg0, lbl_1_rodata_17198);
}

extern "C" void fn_1_1CCBD8(void* arg0, f32 farg) {
    void* tgt = *(void**)((char*)*(void**)((char*)(char*)*(void**)((char*)arg0 + 0) + 0x20) + 0x10);
    f32 vec[4];
    void** vt;

    tgt = *(void**)tgt;
    vec[0] = *(f32*)(lbl_1_bss_4FD90 + 4);
    vec[1] = *(f32*)(lbl_1_bss_4FD90 + 8);
    vec[2] = *(f32*)(lbl_1_bss_4FD90 + 0xC);
    vec[3] = farg;
    vt = *(void***)tgt;
    ((void (*)(void*, f32*))vt[0x74 / 4])(tgt, vec);
}

extern "C" void fn_1_1CCC3C(u32* arg0) {
    if (*arg0 != 0) {
        *arg0 = 0;
    }
}

extern "C" void fn_1_1CCC54(void* arg0, s32 arg1) {
    Vec3 vec;
    f32 scale = (f32)arg1;

    fn_800A6EFC((char*)*(void**)((char*)arg0 + 0) + 0x20, &vec);
    vec.x = vec.x + *(f32*)((char*)arg0 + 4) * scale;
    vec.y = vec.y + *(f32*)((char*)arg0 + 8) * scale;
    vec.z = vec.z + *(f32*)((char*)arg0 + 0xC) * scale;
    fn_800A6EE0((char*)*(void**)((char*)arg0 + 0) + 0x20, &vec);
}

extern "C" void fn_1_1CCD08(void* arg0) {
    Pool* pool = (Pool*)lbl_1_bss_4FD8C;

    if (fn_8005A5AC(arg0, lbl_1_bss_4AB40) != 0) {
        void* o14 = *(void**)((char*)arg0 + 0x14);
        s32 id = *(s32*)((char*)*(void**)((char*)o14 + 0x34) + 0x10);

        pushCCD08(pool, id, *(void**)((char*)arg0 + 0x24));
        return;
    }
    if (fn_8005A5AC(arg0, lbl_1_bss_4AACC) != 0) {
        if (*(void**)((char*)arg0 + 0x30) == 0) {
            void* o14 = *(void**)((char*)arg0 + 0x14);

            if (*(void**)((char*)arg0 + 0x2C) != 0) {
                s32 id = *(s32*)((char*)*(void**)((char*)o14 + 0x34) + 0x10);

                pushCCD08(pool, id, *(void**)((char*)arg0 + 0x2C));
            }
            if (*(void**)((char*)arg0 + 0x28) != 0) {
                s32 id = *(s32*)((char*)*(void**)((char*)o14 + 0x30) + 0x10);

                pushCCD08(pool, id, *(void**)((char*)arg0 + 0x28));
            }
        }
        return;
    }
    if (fn_8005A5AC(arg0, lbl_1_bss_4AB50) != 0) {
        void* o14 = *(void**)((char*)arg0 + 0x14);
        s32 id = *(s32*)((char*)*(void**)((char*)o14 + 0x30) + 0x10);

        pushCCD08(pool, id, *(void**)((char*)arg0 + 0x24));
        return;
    }
    if (fn_8005A5AC(arg0, lbl_1_bss_4AB48) != 0) {
        void* v24 = *(void**)((char*)arg0 + 0x24);
        s32 id = *(s32*)((char*)v24 + 0x20);

        pushCCD08(pool, id, v24);
        return;
    }
    if (fn_8005A5AC(arg0, lbl_1_bss_4AA70) != 0) {
        s32 i;

        for (i = 0; i < 4; i++) {
            void* child = *(void**)((char*)arg0 + 0x7C + i * 4);

            if (child != 0) {
                void* c14 = *(void**)((char*)child + 0x14);

                if (*(void**)((char*)child + 0x2C) != 0) {
                    s32 id = *(s32*)((char*)*(void**)((char*)c14 + 0x34) + 0x10);

                    pushCCD08(pool, id, *(void**)((char*)child + 0x2C));
                }
                if (*(void**)((char*)child + 0x28) != 0) {
                    s32 id = *(s32*)((char*)*(void**)((char*)c14 + 0x30) + 0x10);

                    pushCCD08(pool, id, *(void**)((char*)child + 0x28));
                }
                if (*(void**)((char*)child + 0x30) != 0) {
                    void* v30 = *(void**)((char*)child + 0x30);
                    s32 id = *(s32*)((char*)v30 + 0x20);

                    pushCCD08(pool, id, v30);
                }
            }
        }
    }
}

extern "C" void fn_1_1CD0A4(void* arg0) {
    if (fn_8005A5AC(arg0, lbl_1_bss_4AA70) != 0) {
        fn_1_1BDF74(arg0);
    }
}

extern "C" void fn_1_1CD0EC(void) {
    char* base = lbl_1_bss_4F7D8;

    *(void**)(base + 0x5DC) = lbl_1_data_C10;
    *(void**)(base + 0x5DC) = lbl_1_data_BE0;
    *(f32*)(base + 0x188) = __float_epsilon;
    *(f32*)(base + 0x18C) = __float_max;
    *(f32*)(base + 0x190) = __float_min;
    *(void**)(base + 0x5DC) = lbl_1_data_AAC0;
    *(s32*)(base + 0x5DC + 4) = 1;
    *(s32*)(base + 0x5DC + 8) = 1;
    __register_global_object(base + 0x5DC, (void*)&fn_1_4C430, base + 0x5D0,
                             lbl_1_data_AAC0, lbl_1_data_BE0, base,
                             __float_max, __float_epsilon);
}
