// REL unit .text 0x1C5340..0x1C7124 (from tu_1c5340).
//
// Diorama-screen object (Self): +0x08/+0x0C/+0x10/+0x14 ref fields,
// +0x18 container (fn_80007024 in the ctor), +0x20 list object
// (count at +8, items at +0x10; each item: name at +8, obj at +0x68),
// +0x24 current index, +0x28 scene object, +0x2C mode, +0x30 byte,
// handle arrays at +0x34 (2x3), +0x60/+0x78 (2x3).
//
// fn_1_1C5340(self, name): holder = fn_1_6EE4(*E78, name) (r4 is the
//   pass-through name); if !holder return 0. var =
//   fn_8005BF04(holder, *802336C4, &261E4) (r3 is the holder
//   pass-through); if !var or fn_8005A5AC(var, *802413B0)==0: var=0.
//   spC=var (addref); if !spC return 0 (holder not released there in
//   retail); release holder. Loop over *(spC+0x1C) list (count +8,
//   items +0x10): if fn_8011273C(item)>=2: retry fn_80112640(item)
//   while it is non-null and fn_8005A5AC(it,*802422C8)==0; if null
//   fn_801126F4(item); keep it only if fn_8005A5AC(it,*802422C8)!=0
//   (else null, then the +0x68 load/slot calls are unguarded in
//   retail). obj2 = *(kept+0x68), kept only if
//   fn_8005A5AC(obj2,*80242298)!=0. count=slot90(obj2); for i<count:
//   fn_800A66FC(&sp10), slot80(obj2,i,&sp10),
//   fn_800A82D4(&sp8,&sp10,&sp10), slot7C(obj2,i,&sp10).
//   fn_8005B9F8(*(self+0x20), kept). Release spC; return 1.
// fn_1_1C55D0(self): if *(self+8) return. pool58=*(*730+0x58),
//   mode=*(*28B0+0x60). mode==0xD: *(f32*)(self+4)=ro17130,
//   name=base25F88+0x268; else ro17134 / +0x284. Release *(self+0x20);
//   *(self+0x20)=fn_8013531C(pool58). fn_1_1C5C80(&sp14,self,name):
//   assign sp14 (addref) to +8 (release old, release local).
//   sp1C=fn_1_19FB98(pool58); fn_800A66FC(sp1C+0x20);
//   fn_80112E94(sp1C,*(self+8)) (r4 is *(self+8)); assign to +0xC
//   (addref, release old, addref again) and to +8 (release old).
//   sp18=fn_800F5AD0(pool58); fn_80112E94(sp18,*(self+8)) (r3 is
//   the F5AD0 return pass-through); assign to +8 (addref, release
//   old). If mode==0xD: fn_1_1C5340(self,+0x29C); release+assign
//   +0x10=fn_801134F8(pool58); fn_1_1C5C80(&sp10,self,+0x2B0);
//   fn_80112E94(*(self+0x10),sp10); release sp10; loop i<3 while
//   i<*lbl_1_bss_D274: fn_1_1C5E34(self, base5180+i*0x40, i+1).
//   Else: fn_1_1C5340(self,+0x2C4); release+assign
//   +0x14=fn_801134F8(pool58); 5C80(+0x2D8)/12E94(+0x14) and
//   5C80(+0x2F0)/12E94(+0x14) with local release each;
//   5340(+0x308)/(+0x320)/(+0x338); 2x3 loop: release+assign
//   *(self+0x18+row*4)=fn_80130168(pool58), 13A2DC(&sp20,0x20,
//   +0x358, *(void**)(base+0xEC+row*0xC+col*4)),
//   *(self+0x34+row*0xC+col*4)=fn_1_68E30(*16CB0,&sp20,1),
//   byte 1 at **handle+0x108, fn_80112E94(*(self+0x18+row*4),
//   **handle). Release sp18, sp1C.
// fn_1_1C5B1C(void): alloc=fn_1_136A10(*(*730+0x54),1) (2 args; r5
//   is the base load), pool58=*(*730+0x58); five times
//   fn_1_6DD8(*E78, base+off, alloc, pool58, pool58, 0,0,0,0) for
//   off = 0x2D8/0x2F0/0x308/0x320/0x338 (9 args; last is the stack
//   zero at 8(r1)).
// fn_1_1C5C80(out, selfIgnored, name): out-param form of 5340's
//   lookup: holder=6EE4(*E78,name); if !holder: *out=0 (addref
//   check). var=5BF04(holder,*802336C4,&261E4), gated by
//   A5AC(var,*802413B0); sp8=var (addref). If !sp8: *out=0
//   (addref check), release sp8. Else release holder;
//   var2=*(sp8+0x14) gated by A5AC(var2,*80240A60); *out=var2
//   (addref); release sp8. (r4 self is never read.)
// fn_1_1C5E34(self, name, index): *(self+0x48+index*4) =
//   fn_1_68E30(*16CB0, name, 1) (r4 name pass-through); byte 1 at
//   **that+0x108; fn_1_6C160(handle,0,0). obj =
//   fn_80134B3C(*(*730+0x58)). Switch(index): 1: A7450(obj+0x20,
//   ro17138,ro17138,ro1713C), A6FB8(obj+0x20,&vec{17140,17144,
//   17148}); 2: A7450(...,17138,17138,1713C), vec{1714C,17150,
//   17154}; 3: A7450(...,17138,17138,17158), vec{1715C,17160,
//   17164}. (A6FB8 is 2-arg; its f1/f2 are vec-component leftovers.)
//   12E94(*(self+0x10),obj); 12E94(obj,**handle48); release obj.
// fn_1_1C601C(self, val): if val>0: if *(self+0x2C)==0:
//   12E94(*(self+0xC),*(self+0x14)) and 12E94(*(self+0xC),
//   *(self+0x18+i*4)) for i<2. 2x3: 6C160(*(self+0x34+...),0,1).
//   67C4(self, val==1?base+0x38C:base+0x398, 1,0,0x401). Else:
//   11318C(*(self+0xC),*(self+0x18+i*4)) for i=1,0, then
//   11318C(*(self+0xC),*(self+0x14)); 67C4(self,base+0x378,0,0,
//   0x401). *(self+0x2C)=val; *(u8*)(self+0x30)=0.
// fn_1_1C6160(self): for i<3: 6C160(*(self+0x28+mode*0xC+i*4),2,0)
//   (mode=*(self+0x2C)); 13A2DC(&sp8,0x20,&26330,
//   *(void**)(26074+mode*0xC+i*4-0xC)); 1031B8(*43CDC,&sp8,0,0,0,
//   ro17138,ro17168). *(u8*)(self+0x30)=1.
// fn_1_1C6240(self): if !*(self+8) return. mode=*(*28B0+0x60).
//   mode==0xD: 12E94(*(self+0xC),*(self+0x10));
//   67C4(self,+0x36C,0,0,0x401). Else 601C(self,1) (r3 pass-through).
//   If !*(self+0x28): *(u8*)4D0F1=1; pool58=*(*730+0x58); release
//   *(self+0x28); *(self+0x28)=fn_1_198C6C(pool58);
//   *(u32*)(*(*(self28+0x14)+0x44)+0xC)|=4; *(u8*)4D0F1=0.
//   A66FC(&sp14); A7A00(&sp14, ro1716C**(f32*)(self+4), ro17170,
//   ro17174*ro460C, ro17168, ro17178) (float args f1..f5);
//   A6E3C(node28+0x1C,&sp14); A66FC(&sp14); A6E3C(node28+0x5C,&sp14).
//   Assign *(self+8) (addref) to *(node28+0xC) (release old).
//   node=*(*(*4604+8)); sp10=intern(+0x3C0); spC=intern(+0x3C8);
//   166BCC(node,sp10,node28); 166BCC(node,node28,spC);
//   166B24(node,node28). If mode==2: slot58(node28);
//   10598(&sp8,*4604); res=slot2A4(slot8C(sp8)) (second call's r3
//   is slot8C's return); release sp8; if (u8)res: slot5C(node28);
//   601C(self,0). Release strings spC, sp10 (fn_8006BD54(block,
//   header) from the p-8 header).
// fn_1_1C6608(self): if !*(self+8) return. obj28=*(self+0x28);
//   release *(obj28+0xC), store 0. node=*(*(*4604+8));
//   spC=intern(26348 "scene"); sp8=intern(26350 "overlays1");
//   166B74(node,obj28); 166BF0(node,spC,obj28);
//   166BF0(node,obj28,sp8); release strings sp8, spC.
// fn_1_1C67C4(self,name,flag,a3,a4): if *(self+0x24)>=0 and
//   strcmp(name, entry[cur].name)==0: if (u8)flag:
//   48E8(*(self+0xC), *(*(self+0xC)+0x68), a3,a3,0,0,a4) (r6 is
//   the a3 pass-through, never read by 48E8); return. Else loop
//   entries: on strcmp match 48E8(*(self+0xC), *(entry+0x68),
//   a3,a3,0,0,a4); *(self+0x24)=i; return.
// fn_1_1C68CC(self,arg1): if *(self+0x2C)==arg1 return. If current
//   entry name != "cam_crashtocortex" (2635C): other=*4F1B0; if
//   other cur>=0 and its name matches, skip to store; else loop
//   other entries for the name: 48E8(*(other+0xC),*(entry+0x68),
//   arg1==1,0,0,0,0x402); *(other+0x24)=i; break. Else (self
//   branch): objC=*(self+0xC); obj=*(objC+0x68);
//   c=slot5C(*80233CF8,objC); b=slotF8(obj); a=slotF0(obj);
//   diff=(s64)c-(s64)a-(s64)b; time = diff>=0 ? 0 : (u64)diff
//   (the neg. test at 6A64); 48E8(objC,obj,arg1==1,0,hi(time),
//   lo(time),0x403). *(self+0x2C)=arg1.
// fn_1_1C6AB0(self,arg1): obj=*(*(self+0xC)+0x68); if !obj return
//   0. a=slotF0(obj); b=slotF8(obj); c=slot5C(*80233CF8,arg1)
//   (arg1 pass-through). Return (s64)a<=(s64)c && (s64)c<
//   (s64)(a+b) ? 1 : 0 (the two sign-flipped compares at 6B78).
// fn_1_1C6B94(self): 3 entries: *(u8*)(entry+0x5B)=0; h=
//   *(self+0x4C+i*4); if h: f0=(s8)*(h+0x1E)==0 && *(u8*)(h+0x1C);
//   f1=(s8)*(h+0x1E)==1 && *(u8*)(h+0x1C); if f0||f1: sub=*730+0x98
//   (embedded), v = slot28(sub,&ro17168,&ro17138,*730,ro17138,
//   ro17168) (r4/r5/r6/f1/f2 as set at 6C30); if v<ro1717C && !f1:
//   *(u8*)(entry+0x58)=1, +0x5B=1, 6C160(h,1,1); else +0x58=0,
//   +0x5B=1, 6C160(h,0,1). 6C0D8(h).
// fn_1_1C6CD8(self): if *(self+0x2C)!=0: 2x3: 6C0D8(*(entry+0x34));
//   flags&=~8 stored back; if flags&8: 106270(masked==1?
//   *(entry+0x60):*(entry+0x78),0,&ro17138,0,ro17138) (r5 is the
//   address of ro17138, f1 its value). Then 106270(*(entry+0x60),
//   sel(masked==1), &ro17138,0,ro17138) and 106270(*(entry+0x78),
//   sel(masked==2), ...) where sel also requires mode-1==row and
//   *(s8*)(handle+0x1E)!=2. Else 2x3: both 106270(...,0,...).
// fn_1_1C6EBC(self,arg1): *(self+0)=arg1; f8/fC/f10/f14=0 (each
//   with the retail addref-after-store check, a no-op on null);
//   80007024(self+0x18,&fn_1_1C7124,&fn_1_19BE98,4,2) (r4 ctor,
//   r5 dtor in that order); f20=0 (+addref check); f24=-1;
//   f28=0 (+check); f2C=0; (u8)f30=0. 2x3: *(self+0x34+...)=0;
//   r=slot1C(arg1,0x24); if r: r=fn_1_1061B0(r,*(26120+...),
//   ro17168,ro17168,ro17180); *(self+0x60+...)=r; r2=slot1C(
//   arg1,0x24); if r2: r2=1061B0(r2,*(261CC+...),...);
//   *(self+0x78+...)=r2. 3x: *(u32*)(self+0x4C+i*4)=0,
//   *(u8*)(self+0x58+i)=0, *(u8*)(self+0x5B+i)=0. Return self.
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/offsets/stores
// as retail; the igRef add/release pairs are explicit helpers, so
// scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef unsigned long long u64;
typedef long long s64;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Self {
    void* f0;       // 0x00
    f32 f4;         // 0x04
    RefObj* f8;     // 0x08
    RefObj* fC;     // 0x0C
    RefObj* f10;    // 0x10
    RefObj* f14;    // 0x14
    char pad18[8];  // 0x18 container
    void* f20;      // 0x20 list object
    s32 f24;        // 0x24
    void* f28;      // 0x28
    s32 f2C;        // 0x2C
    u8 f30;         // 0x30
    char pad31[3];
};

struct ListObj {
    char pad0[8];
    s32 count8;    // 0x08
    char padC[4];
    void** items10;  // 0x10
};

struct ListEntry {
    char pad0[8];
    char* name8;      // 0x08
    char pad10[0x58];
    void* obj68;      // 0x68
};

struct Vec3 {
    f32 x, y, z;
};

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_802336C4;
extern void* lbl_802413B0;
extern void* lbl_802422C8;
extern void* lbl_80242298;
extern void* lbl_80240A60;
extern void* lbl_80233CF8;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_4F1B0;
extern u32 lbl_802333A8;
extern u8 lbl_1_bss_4D0F1;
extern s32 lbl_1_bss_D274;
extern char lbl_1_data_25F88[];
extern char lbl_1_data_261E4[];
extern char lbl_1_data_26330[];
extern char lbl_1_data_26074[];
extern char lbl_1_data_26120[];
extern char lbl_1_data_261CC[];
extern char lbl_1_data_26348[];
extern char lbl_1_data_26350[];
extern char lbl_1_data_2635C[];
extern char lbl_1_data_5180[];
extern f32 lbl_1_rodata_17130;
extern f32 lbl_1_rodata_17134;
extern f32 lbl_1_rodata_17138;
extern f32 lbl_1_rodata_1713C;
extern f32 lbl_1_rodata_17140;
extern f32 lbl_1_rodata_17144;
extern f32 lbl_1_rodata_17148;
extern f32 lbl_1_rodata_1714C;
extern f32 lbl_1_rodata_17150;
extern f32 lbl_1_rodata_17154;
extern f32 lbl_1_rodata_17158;
extern f32 lbl_1_rodata_1715C;
extern f32 lbl_1_rodata_17160;
extern f32 lbl_1_rodata_17164;
extern f32 lbl_1_rodata_17168;
extern f32 lbl_1_rodata_1716C;
extern f32 lbl_1_rodata_17170;
extern f32 lbl_1_rodata_17174;
extern f32 lbl_1_rodata_17178;
extern f32 lbl_1_rodata_1717C;
extern f32 lbl_1_rodata_17180;
extern f32 lbl_1_rodata_460C;
extern f32 lbl_1_bss_460C;

void* fn_1_6EE4(void* a, void* b);
void* fn_8005BF04(void* self, void* field, char* name);
u8 fn_8005A5AC(void* a, void* b);
void fn_800590E4(void* p);
s32 fn_8011273C(void* a);
void* fn_80112640(void* a);
void* fn_801126F4(void* a);
void fn_800A66FC(void* a);
void fn_800A82D4(void* a, void* b, void* c);
void fn_8005B9F8(void* owner, void* obj);
void* fn_8013531C(void* a);
void* fn_801134F8(void* a);
void* fn_80130168(void* a);
void* fn_1_19FB98(void* a);
void* fn_800F5AD0(void* a);
void* fn_80134B3C(void* a);
void fn_80112E94(void* a, void* b);
void fn_8011318C(void* a, void* b);
void* fn_1_136A10(void* a, s32 b);
void fn_1_6DD8(void* g, void* name, void* alloc, void* a, void* b, s32 c,
               s32 d, s32 e, s32 f);
void* fn_1_68E30(void* pool, void* name, s32 flag);
void fn_1_6C160(void* obj, s32 val, s32 arg);
void fn_1_6C0D8(void* obj);
void fn_1_13A2DC(void* buf, s32 size, void* fmt, ...);
void fn_1_1031B8(void* ctx, void* name, s32 a, s32 b, s32 c, f32 x, f32 y);
void* fn_1_198C6C(void* a);
void fn_1_10598(void** out, void* boot);
u32 fn_80046988(s32 a);
u32 fn_8004679C(void);
void* fn_800468DC(void* table, char* text);
void fn_8006BD54(void* block, void* header);
void fn_80166BCC(void* a, void* b, void* c);
void fn_80166B24(void* a, void* b);
void fn_80166B74(void* a, void* b);
void fn_80166BF0(void* a, void* b, void* c);
void fn_800A7A00(void* out, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_800A6E3C(void* dst, void* src);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
void fn_800A6FB8(void* m, void* v);
void fn_80007024(void* dst, void* ctor, void* dtor, s32 a, s32 b);
void fn_1_106270(void* p, s32 flag, void* vec, s32 c, f32 f);
void* fn_1_1061B0(void* a, void* b, f32 c, f32 d, f32 e);
void fn_1_1C48E8(void* self, void* obj, u8 flag, s32 unused, u32 timeHi,
                 u32 timeLo, s32 mode);
void fn_1_1C7124(void);
void fn_1_19BE98(void);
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

static inline void releaseString(void* p) {
    if (p != 0) {
        char* hdr = (char*)p - 8;
        s32 cnt = *(s32*)(hdr + 4) - 1;

        *(s32*)(hdr + 4) = cnt;
        if (cnt == 0) {
            fn_8006BD54(*(void**)hdr, hdr);
        }
    }
}

static inline void* internStr(char* s) {
    void* result = 0;

    if (s != 0) {
        u32 t;

        if (lbl_802333A8 == 0) {
            t = fn_80046988(0x10);
            if (t != 0) {
                t = fn_8004679C();
            }
            lbl_802333A8 = t;
        }
        result = fn_800468DC((void*)lbl_802333A8, s);
    }
    return result;
}

static inline u64 callSlotU64(void* obj, u32 slot, void* arg2) {
    void** vt = *(void***)obj;

    return ((u64 (*)(void*, void*))vt[slot / 4])(obj, arg2);
}

extern "C" s32 fn_1_1C5340(Self* self, char* name);
extern "C" void fn_1_1C5C80(void** out, void* selfIgnored, char* name);
extern "C" void fn_1_1C5E34(Self* self, char* name, s32 index);
extern "C" void fn_1_1C601C(Self* self, s32 val);
extern "C" void fn_1_1C67C4(Self* self, char* name, u8 flag, s32 a3, s32 a4);

extern "C" s32 fn_1_1C5340(Self* self, char* name) {
    RefObj* holder = (RefObj*)fn_1_6EE4(lbl_1_bss_E78, name);
    void* var;
    RefObj* spC;
    s32 i;
    s32 byteoff;
    ListObj* list;
    s32 count;

    if (holder == 0) {
        return 0;
    }
    var = fn_8005BF04(holder, lbl_802336C4, lbl_1_data_261E4);
    if (var == 0 || fn_8005A5AC(var, lbl_802413B0) == 0) {
        var = 0;
    }
    spC = (RefObj*)var;
    refAdd(var);
    if (spC == 0) {
        return 0;
    }
    refRelease(holder);
    list = *(ListObj**)((char*)spC + 0x1C);
    count = list->count8;
    for (i = 0, byteoff = 0; i < count; i++, byteoff += 4) {
        void* item = *(void**)((char*)list->items10 + byteoff);

        if (fn_8011273C(item) >= 2) {
            void* res;
            void* kept;
            void* obj2;
            s32 cnt2;
            s32 j;
            char sp10[0x10];
            char sp8[0x10];

            for (;;) {
                res = fn_80112640(item);
                if (res == 0) {
                    break;
                }
                if (fn_8005A5AC(res, lbl_802422C8) != 0) {
                    break;
                }
            }
            if (res == 0) {
                res = fn_801126F4(item);
            }
            if (res != 0 && fn_8005A5AC(res, lbl_802422C8) != 0) {
                kept = res;
            } else {
                kept = 0;
            }
            obj2 = *(void**)((char*)kept + 0x68);
            if (obj2 != 0 && fn_8005A5AC(obj2, lbl_80242298) != 0) {
                // keep obj2
            } else {
                obj2 = 0;
            }
            {
                void** vt = *(void***)obj2;
                cnt2 = ((s32 (*)(void*))vt[0x90 / 4])(obj2);
            }
            for (j = 0; j < cnt2; j++) {
                void** vt;

                fn_800A66FC(sp10);
                vt = *(void***)obj2;
                ((void (*)(void*, s32, void*))vt[0x80 / 4])(obj2, j, sp10);
                fn_800A82D4(sp8, sp10, sp10);
                vt = *(void***)obj2;
                ((void (*)(void*, s32, void*))vt[0x7C / 4])(obj2, j, sp10);
            }
            fn_8005B9F8(self->f20, kept);
        }
    }
    refRelease(spC);
    return 1;
}

extern "C" void fn_1_1C55D0(Self* self) {
    void* pool58;
    void* pool28;
    char* base = lbl_1_data_25F88;
    char* name;
    RefObj* sp14;
    RefObj* sp1C;
    RefObj* sp18;

    if (self->f8 != 0) {
        return;
    }
    pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);
    pool28 = pool58;
    if (*(s32*)((char*)lbl_1_bss_28B0 + 0x60) == 0xD) {
        self->f4 = lbl_1_rodata_17130;
        name = base + 0x268;
    } else {
        self->f4 = lbl_1_rodata_17134;
        name = base + 0x284;
    }
    refRelease(self->f20);
    self->f20 = fn_8013531C(pool58);
    sp14 = 0;
    fn_1_1C5C80((void**)&sp14, self, name);
    refAdd(sp14);
    refRelease(self->f8);
    self->f8 = sp14;
    refRelease(sp14);
    sp1C = (RefObj*)fn_1_19FB98(pool58);
    fn_800A66FC((char*)sp1C + 0x20);
    fn_80112E94(sp1C, self->f8);
    refAdd(sp1C);
    refRelease(self->fC);
    self->fC = sp1C;
    refAdd(sp1C);
    refRelease(self->f8);
    self->f8 = sp1C;
    sp18 = (RefObj*)fn_800F5AD0(pool58);
    fn_80112E94(sp18, self->f8);
    refAdd(sp18);
    refRelease(self->f8);
    self->f8 = sp18;
    if (*(s32*)((char*)lbl_1_bss_28B0 + 0x60) == 0xD) {
        RefObj* sp10;
        s32 i;
        s32 off;

        fn_1_1C5340(self, base + 0x29C);
        refRelease(self->f10);
        self->f10 = (RefObj*)fn_801134F8(pool58);
        sp10 = 0;
        fn_1_1C5C80((void**)&sp10, self, base + 0x2B0);
        fn_80112E94(self->f10, sp10);
        refRelease(sp10);
        for (i = 0, off = 0; i < 3 && i < lbl_1_bss_D274; i++, off += 0x40) {
            fn_1_1C5E34(self, (char*)lbl_1_data_5180 + off, i + 1);
        }
    } else {
        RefObj* spC;
        RefObj* sp8;
        s32 row;
        s32 rowoff;

        fn_1_1C5340(self, base + 0x2C4);
        refRelease(self->f14);
        self->f14 = (RefObj*)fn_801134F8(pool58);
        spC = 0;
        fn_1_1C5C80((void**)&spC, self, base + 0x2D8);
        fn_80112E94(self->f14, spC);
        refRelease(spC);
        sp8 = 0;
        fn_1_1C5C80((void**)&sp8, self, base + 0x2F0);
        fn_80112E94(self->f14, sp8);
        refRelease(sp8);
        fn_1_1C5340(self, base + 0x308);
        fn_1_1C5340(self, base + 0x320);
        fn_1_1C5340(self, base + 0x338);
        for (row = 0, rowoff = 0; row < 2; row++, rowoff += 0xC) {
            s32 col;
            s32 coloff;

            refRelease(*(RefObj**)((char*)self + 0x18 + row * 4));
            *(void**)((char*)self + 0x18 + row * 4) = fn_80130168(pool28);
            for (col = 0, coloff = 0; col < 3; col++, coloff += 4) {
                char sp20[0x20];
                void* handle;

                fn_1_13A2DC(sp20, 0x20, base + 0x358,
                            *(void**)(base + 0xEC + rowoff + coloff));
                handle = fn_1_68E30(lbl_1_bss_16CB0, sp20, 1);
                *(void**)((char*)self + rowoff + coloff + 0x34) = handle;
                *(u8*)((char*)*(void**)handle + 0x108) = 1;
                fn_80112E94(*(void**)((char*)self + 0x18 + row * 4),
                            *(void**)handle);
            }
        }
    }
    refRelease(sp18);
    refRelease(sp1C);
}

extern "C" void fn_1_1C5B1C(void) {
    char* base = lbl_1_data_25F88;
    void* alloc = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    void* pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);

    fn_1_6DD8(lbl_1_bss_E78, base + 0x2D8, alloc, pool58, pool58, 0, 0, 0, 0);
    fn_1_6DD8(lbl_1_bss_E78, base + 0x2F0, alloc, pool58, pool58, 0, 0, 0, 0);
    fn_1_6DD8(lbl_1_bss_E78, base + 0x308, alloc, pool58, pool58, 0, 0, 0, 0);
    fn_1_6DD8(lbl_1_bss_E78, base + 0x320, alloc, pool58, pool58, 0, 0, 0, 0);
    fn_1_6DD8(lbl_1_bss_E78, base + 0x338, alloc, pool58, pool58, 0, 0, 0, 0);
}

extern "C" void fn_1_1C5C80(void** out, void* selfIgnored, char* name) {
    RefObj* holder;
    RefObj* sp8;
    void* var2;

    (void)selfIgnored;
    holder = (RefObj*)fn_1_6EE4(lbl_1_bss_E78, name);
    if (holder == 0) {
        *out = 0;
        refAdd(*out);
        return;
    }
    sp8 = (RefObj*)fn_8005BF04(holder, lbl_802336C4, lbl_1_data_261E4);
    if (sp8 != 0 && fn_8005A5AC(sp8, lbl_802413B0) == 0) {
        sp8 = 0;
    }
    refAdd(sp8);
    if (sp8 == 0) {
        *out = 0;
        refAdd(*out);
        refRelease(sp8);
        return;
    }
    refRelease(holder);
    var2 = *(void**)((char*)sp8 + 0x14);
    if (var2 != 0 && fn_8005A5AC(var2, lbl_80240A60) != 0) {
        // keep var2
    } else {
        var2 = 0;
    }
    *out = var2;
    refAdd(*out);
    refRelease(sp8);
}

extern "C" void fn_1_1C5E34(Self* self, char* name, s32 index) {
    char* baseInSelf = (char*)self + index * 4;
    RefObj* obj;
    Vec3 vec;

    *(void**)(baseInSelf + 0x48) = fn_1_68E30(lbl_1_bss_16CB0, name, 1);
    {
        void* h = *(void**)(baseInSelf + 0x48);
        *(u8*)((char*)*(void**)h + 0x108) = 1;
        fn_1_6C160(h, 0, 0);
    }
    obj = (RefObj*)fn_80134B3C(*(void**)((char*)lbl_1_bss_730 + 0x58));
    switch (index) {
    case 1:
        fn_800A7450((char*)obj + 0x20, lbl_1_rodata_17138,
                    lbl_1_rodata_17138, lbl_1_rodata_1713C);
        vec.x = lbl_1_rodata_17140;
        vec.y = lbl_1_rodata_17144;
        vec.z = lbl_1_rodata_17148;
        fn_800A6FB8((char*)obj + 0x20, &vec);
        break;
    case 2:
        fn_800A7450((char*)obj + 0x20, lbl_1_rodata_17138,
                    lbl_1_rodata_17138, lbl_1_rodata_1713C);
        vec.x = lbl_1_rodata_1714C;
        vec.y = lbl_1_rodata_17150;
        vec.z = lbl_1_rodata_17154;
        fn_800A6FB8((char*)obj + 0x20, &vec);
        break;
    case 3:
        fn_800A7450((char*)obj + 0x20, lbl_1_rodata_17138,
                    lbl_1_rodata_17138, lbl_1_rodata_17158);
        vec.x = lbl_1_rodata_1715C;
        vec.y = lbl_1_rodata_17160;
        vec.z = lbl_1_rodata_17164;
        fn_800A6FB8((char*)obj + 0x20, &vec);
        break;
    default:
        break;
    }
    fn_80112E94(self->f10, obj);
    fn_80112E94(obj, *(void**)(baseInSelf + 0x48));
    refRelease(obj);
}

extern "C" void fn_1_1C601C(Self* self, s32 val) {
    char* base = lbl_1_data_25F88;

    if (val > 0) {
        s32 row;
        s32 rowoff;

        if (*(s32*)((char*)self + 0x2C) == 0) {
            s32 i;

            fn_80112E94(self->fC, self->f14);
            for (i = 0; i < 2; i++) {
                fn_80112E94(self->fC, *(void**)((char*)self + 0x18 + i * 4));
            }
        }
        for (row = 0, rowoff = 0; row < 2; row++, rowoff += 0xC) {
            s32 col;
            s32 coloff;

            for (col = 0, coloff = 0; col < 3; col++, coloff += 4) {
                fn_1_6C160(*(void**)((char*)self + rowoff + coloff + 0x34), 0, 1);
            }
        }
        fn_1_1C67C4(self, val == 1 ? base + 0x38C : base + 0x398, 1, 0, 0x401);
    } else {
        s32 i;

        for (i = 1; i >= 0; i--) {
            fn_8011318C(self->fC, *(void**)((char*)self + 0x18 + i * 4));
        }
        fn_8011318C(self->fC, self->f14);
        fn_1_1C67C4(self, base + 0x378, 0, 0, 0x401);
    }
    self->f2C = val;
    self->f30 = 0;
}

extern "C" void fn_1_1C6160(Self* self) {
    s32 i;
    s32 off;

    for (i = 0, off = 0; i < 3; i++, off += 4) {
        char sp8[0x20];
        s32 mode = self->f2C;

        fn_1_6C160(*(void**)((char*)self + mode * 0xC + off + 0x28), 2, 0);
        fn_1_13A2DC(sp8, 0x20, lbl_1_data_26330,
                    *(void**)((char*)lbl_1_data_26074 + mode * 0xC + off - 0xC));
        fn_1_1031B8(lbl_1_bss_43CDC, sp8, 0, 0, 0, lbl_1_rodata_17138,
                    lbl_1_rodata_17168);
    }
    self->f30 = 1;
}

extern "C" void fn_1_1C6240(Self* self) {
    char* base = lbl_1_data_25F88;
    s32 mode;
    void* node;
    void* sp10;
    void* spC;
    char sp14[0x40];

    if (self->f8 == 0) {
        return;
    }
    mode = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
    if (mode == 0xD) {
        fn_80112E94(self->fC, self->f10);
        fn_1_1C67C4(self, base + 0x36C, 0, 0, 0x401);
    } else {
        fn_1_1C601C(self, 1);
    }
    if (self->f28 == 0) {
        void* pool58 = *(void**)((char*)lbl_1_bss_730 + 0x58);
        void* inner;

        lbl_1_bss_4D0F1 = 1;
        refRelease(self->f28);
        self->f28 = fn_1_198C6C(pool58);
        inner = *(void**)((char*)self->f28 + 0x14);
        inner = *(void**)((char*)inner + 0x44);
        *(u32*)((char*)inner + 0xC) = *(u32*)((char*)inner + 0xC) | 4;
        lbl_1_bss_4D0F1 = 0;
    }
    fn_800A66FC(sp14);
    fn_800A7A00(sp14, lbl_1_rodata_1716C * self->f4, lbl_1_rodata_17170,
                lbl_1_rodata_17174 * lbl_1_bss_460C, lbl_1_rodata_17168,
                lbl_1_rodata_17178);
    fn_800A6E3C((char*)self->f28 + 0x1C, sp14);
    fn_800A66FC(sp14);
    fn_800A6E3C((char*)self->f28 + 0x5C, sp14);
    {
        RefObj* r30 = self->f8;
        void* r27 = self->f28;

        refAdd(r30);
        refRelease(*(RefObj**)((char*)r27 + 0xC));
        *(void**)((char*)r27 + 0xC) = r30;
    }
    node = *(void**)(*(void**)((char*)lbl_1_bss_4604 + 8));
    sp10 = internStr(base + 0x3C0);
    spC = internStr(base + 0x3C8);
    fn_80166BCC(node, sp10, self->f28);
    fn_80166BCC(node, self->f28, spC);
    fn_80166B24(node, self->f28);
    if (mode == 2) {
        void* sp8 = 0;
        void* resObj;
        s32 res;

        {
            void** vt = *(void***)self->f28;
            ((void (*)(void*))vt[0x58 / 4])(self->f28);
        }
        fn_1_10598(&sp8, lbl_1_bss_4604);
        {
            void** vt = *(void***)sp8;
            resObj = ((void* (*)(void*))vt[0x8C / 4])(sp8);
        }
        {
            void** vt = *(void***)resObj;
            res = ((s32 (*)(void*))vt[0x2A4 / 4])(resObj);
        }
        refRelease(sp8);
        if ((u8)res != 0) {
            void** vt = *(void***)self->f28;
            ((void (*)(void*))vt[0x5C / 4])(self->f28);
        }
        fn_1_1C601C(self, 0);
    }
    releaseString(spC);
    releaseString(sp10);
}

extern "C" void fn_1_1C6608(Self* self) {
    void* obj28;
    void* node;
    void* spC;
    void* sp8;

    if (self->f8 == 0) {
        return;
    }
    obj28 = self->f28;
    refRelease(*(RefObj**)((char*)obj28 + 0xC));
    *(void**)((char*)obj28 + 0xC) = 0;
    node = *(void**)(*(void**)((char*)lbl_1_bss_4604 + 8));
    spC = internStr(lbl_1_data_26348);
    sp8 = internStr(lbl_1_data_26350);
    fn_80166B74(node, obj28);
    fn_80166BF0(node, spC, obj28);
    fn_80166BF0(node, obj28, sp8);
    releaseString(sp8);
    releaseString(spC);
}

extern "C" void fn_1_1C67C4(Self* self, char* name, u8 flag, s32 a3, s32 a4) {
    ListObj* list = (ListObj*)self->f20;
    s32 cur = self->f24;

    if (cur >= 0) {
        ListEntry* entry = (ListEntry*)list->items10[cur];

        if (strcmp(name, entry->name8) == 0) {
            if ((u8)flag != 0) {
                fn_1_1C48E8(self->fC, *(void**)((char*)self->fC + 0x68), (u8)a3,
                            a3, 0, 0, a4);
            }
            return;
        }
    }
    {
        s32 i;

        for (i = 0; i < list->count8; i++) {
            ListEntry* entry = (ListEntry*)list->items10[i];

            if (strcmp(name, entry->name8) == 0) {
                fn_1_1C48E8(self->fC, entry->obj68, (u8)a3, a3, 0, 0, a4);
                self->f24 = i;
                return;
            }
        }
    }
}

extern "C" void fn_1_1C68CC(Self* self, s32 arg1) {
    char* target = lbl_1_data_2635C;
    ListObj* list;
    s32 cur;
    ListEntry* entry;

    if (self->f2C == arg1) {
        return;
    }
    list = (ListObj*)self->f20;
    cur = self->f24;
    entry = (ListEntry*)list->items10[cur];
    if (strcmp(target, entry->name8) != 0) {
        Self* other = (Self*)lbl_1_bss_4F1B0;
        s32 otherCur;

        if (other != 0) {
            otherCur = other->f24;
            if (otherCur >= 0) {
                ListObj* olist = (ListObj*)other->f20;
                ListEntry* oentry = (ListEntry*)olist->items10[otherCur];

                if (strcmp(target, oentry->name8) == 0) {
                    self->f2C = arg1;
                    return;
                }
            }
            {
                ListObj* olist = (ListObj*)other->f20;
                s32 i;

                for (i = 0; i < olist->count8; i++) {
                    ListEntry* e = (ListEntry*)olist->items10[i];

                    if (strcmp(target, e->name8) == 0) {
                        fn_1_1C48E8(other->fC, e->obj68, (u8)(arg1 == 1), 0, 0, 0,
                                   0x402);
                        other->f24 = i;
                        break;
                    }
                }
            }
        }
    } else {
        void* objC = self->fC;
        void* obj = *(void**)((char*)objC + 0x68);
        u64 c = callSlotU64(lbl_80233CF8, 0x5C, objC);
        u64 b = callSlotU64(obj, 0xF8, 0);
        u64 a = callSlotU64(obj, 0xF0, 0);
        s64 diff = (s64)c - (s64)a - (s64)b;
        u64 time = (diff >= 0) ? 0 : (u64)diff;

        fn_1_1C48E8(objC, obj, (u8)(arg1 == 1), 0, (u32)(time >> 32),
                    (u32)time, 0x403);
    }
    self->f2C = arg1;
}

extern "C" s32 fn_1_1C6AB0(Self* self, void* arg1) {
    void* obj = *(void**)((char*)self->fC + 0x68);
    u64 a;
    u64 b;
    u64 c;

    if (obj == 0) {
        return 0;
    }
    a = callSlotU64(obj, 0xF0, 0);
    b = callSlotU64(obj, 0xF8, 0);
    c = callSlotU64(lbl_80233CF8, 0x5C, arg1);
    if ((s64)a <= (s64)c && (s64)c < (s64)(a + b)) {
        return 1;
    }
    return 0;
}

extern "C" void fn_1_1C6B94(Self* self) {
    s32 i;
    s32 off;

    for (i = 0, off = 0; i < 3; i++, off += 4) {
        char* entry = (char*)self + off;
        void* h;

        *(u8*)(entry + 0x5B) = 0;
        h = *(void**)((char*)self + off + 0x4C);
        if (h != 0) {
            s32 f0 = 0;
            s32 f1 = 0;
            s8 b1E = *(s8*)((char*)h + 0x1E);
            u8 b1C = *(u8*)((char*)h + 0x1C);

            if (b1E == 0 && b1C != 0) {
                f0 = 1;
            }
            if (b1E == 1 && b1C != 0) {
                f1 = 1;
            }
            if (f0 != 0 || f1 != 0) {
                char* sub = (char*)lbl_1_bss_730 + 0x98;
                void** vt = *(void***)sub;
                f32 v = ((f32 (*)(void*, char*, char*, void*, f32, f32))vt[0x28 / 4])(
                    sub, (char*)&lbl_1_rodata_17168,
                    (char*)&lbl_1_rodata_17138, lbl_1_bss_730,
                    lbl_1_rodata_17138, lbl_1_rodata_17168);

                if (v < lbl_1_rodata_1717C && f1 == 0) {
                    *(u8*)(entry + 0x58) = 1;
                    *(u8*)(entry + 0x5B) = 1;
                    fn_1_6C160(h, 1, 1);
                } else {
                    *(u8*)(entry + 0x58) = 0;
                    *(u8*)(entry + 0x5B) = 1;
                    fn_1_6C160(h, 0, 1);
                }
            }
            fn_1_6C0D8(h);
        }
    }
}

extern "C" void fn_1_1C6CD8(Self* self) {
    if (self->f2C != 0) {
        s32 row;
        s32 rowoff;

        for (row = 0, rowoff = 0; row < 2; row++, rowoff += 0xC) {
            s32 col;
            s32 coloff;

            for (col = 0, coloff = 0; col < 3; col++, coloff += 4) {
                char* entry = (char*)self + rowoff + coloff;
                void* h = *(void**)(entry + 0x34);
                u32 flags;
                u32 masked;
                s32 v;

                fn_1_6C0D8(h);
                flags = *(u32*)((char*)h + 0x18);
                masked = flags & ~8u;
                *(u32*)((char*)h + 0x18) = masked;
                if ((flags & 8) != 0) {
                    if (masked == 1) {
                        fn_1_106270(*(void**)(entry + 0x60), 0,
                                    &lbl_1_rodata_17138, 0, lbl_1_rodata_17138);
                    } else {
                        fn_1_106270(*(void**)(entry + 0x78), 0,
                                    &lbl_1_rodata_17138, 0, lbl_1_rodata_17138);
                    }
                }
                v = 0;
                if ((self->f2C - 1) == row && masked == 1 &&
                    *(s8*)((char*)h + 0x1E) != 2) {
                    v = 1;
                }
                fn_1_106270(*(void**)(entry + 0x60), v, &lbl_1_rodata_17138, 0,
                            lbl_1_rodata_17138);
                v = 0;
                if ((self->f2C - 1) == row && masked == 2 &&
                    *(s8*)((char*)h + 0x1E) != 2) {
                    v = 1;
                }
                fn_1_106270(*(void**)(entry + 0x78), v, &lbl_1_rodata_17138, 0,
                            lbl_1_rodata_17138);
            }
        }
        return;
    }
    {
        s32 row;
        s32 rowoff;

        for (row = 0, rowoff = 0; row < 2; row++, rowoff += 0xC) {
            s32 col;
            s32 coloff;

            for (col = 0, coloff = 0; col < 3; col++, coloff += 4) {
                char* entry = (char*)self + rowoff + coloff;

                fn_1_106270(*(void**)(entry + 0x60), 0, &lbl_1_rodata_17138, 0,
                            lbl_1_rodata_17138);
                fn_1_106270(*(void**)(entry + 0x78), 0, &lbl_1_rodata_17138, 0,
                            lbl_1_rodata_17138);
            }
        }
    }
}

extern "C" void* fn_1_1C6EBC(Self* self, void* arg1) {
    s32 row;
    s32 rowoff;
    s32 i;

    self->f0 = arg1;
    self->f8 = 0;
    refAdd(self->f8);
    self->fC = 0;
    refAdd(self->fC);
    self->f10 = 0;
    refAdd(self->f10);
    self->f14 = 0;
    refAdd(self->f14);
    fn_80007024((char*)self + 0x18, (void*)&fn_1_1C7124, (void*)&fn_1_19BE98,
                4, 2);
    self->f20 = 0;
    refAdd(self->f20);
    self->f24 = -1;
    self->f28 = 0;
    refAdd(self->f28);
    self->f2C = 0;
    self->f30 = 0;
    for (row = 0, rowoff = 0; row < 2; row++, rowoff += 0xC) {
        s32 col;
        s32 coloff;

        for (col = 0, coloff = 0; col < 3; col++, coloff += 4) {
            void* r;
            void* r2;

            *(void**)((char*)self + rowoff + coloff + 0x34) = 0;
            {
                void** vt = *(void***)arg1;
                r = ((void* (*)(void*, s32))vt[0x1C / 4])(arg1, 0x24);
            }
            if (r != 0) {
                r = fn_1_1061B0(r, *(void**)(lbl_1_data_26120 + rowoff + coloff),
                                lbl_1_rodata_17168, lbl_1_rodata_17168,
                                lbl_1_rodata_17180);
            }
            *(void**)((char*)self + rowoff + coloff + 0x60) = r;
            {
                void** vt = *(void***)arg1;
                r2 = ((void* (*)(void*, s32))vt[0x1C / 4])(arg1, 0x24);
            }
            if (r2 != 0) {
                r2 = fn_1_1061B0(r2, *(void**)(lbl_1_data_261CC + rowoff + coloff),
                                 lbl_1_rodata_17168, lbl_1_rodata_17168,
                                 lbl_1_rodata_17180);
            }
            *(void**)((char*)self + rowoff + coloff + 0x78) = r2;
        }
    }
    for (i = 0; i < 3; i++) {
        *(u32*)((char*)self + i * 4 + 0x4C) = 0;
        *(u8*)((char*)self + i + 0x58) = 0;
        *(u8*)((char*)self + i + 0x5B) = 0;
    }
    return self;
}
