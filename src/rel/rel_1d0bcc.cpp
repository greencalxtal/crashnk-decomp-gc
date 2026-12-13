// REL unit .text 0x1D0BCC..0x1D257C (from tu_1d0bcc).
//
// Embedded state: lbl_1_bss_517B4 (csv floats/counts for D0BCC),
// lbl_1_bss_511B8 (screen objects: +0x678 main, +0x680/+0x6C0/
// +0x700/+0x74C/+0x798 arrays, +0x7E4, +0x7E8 slot objs, +0x828
// byte, +0x82C alloc), lbl_1_data_271A8 (config/strings/widgets),
// lbl_1_bss_519E4 (char* buffer pointer global), lbl_1_data_2726C
// (s32 high-water at +0 in D0BCC).
//
// fn_1_1D0BCC(void): holder=fn_1_6EE4(*E78,&27360) (2-arg; r5 is
//   the &E78 address load). f31=ro17210 (480). *(517B4+0)=
//   1798B0(holder,1,0) (r3 is holder pass-through); *(+4)=
//   179780(holder,1,1); if *(s32*)2726C < *(517B4+4): store it.
//   +8..+0x1C (cols 2..7), +0x20 = ro17210 - 1798B0(...,8),
//   +0x24 (col 9). cntA=179780(...,10) -> +0x48; loop cntA with
//   cols 11.. pairs at +0x28/+0x2C stride 8. cntB =
//   179780(...,nextCol) -> +0x6C; loop pairs at +0x4C/+0x50.
//   179630(holder,-1); slot2C(*holder,holder).
// fn_1_1D0E24(void): fn_1_42308() (0-arg int). 271A8 fields:
//   +0xBC/+0xC0/+0x1A0/+0x1A4/+0x1A8/+0x1B0=-1, +0x1AC=ro17214,
//   +0x1B4=ro17218, 511B8+0x67C=0, byte +0x828=0. *(511B8+0x82C)=
//   fn_1_1B8D58(0x120) (1-arg; r5=-1/floats are store leftovers).
//   *(u8*)4D0F1=1; pool58=*(*730+0x58); release+assign +0x678 =
//   800F5AD0(pool58). sp34=80093924(pool58), sp30=80094BD8(pool58)
//   (1-arg each; draft's &730 second arg is the address load).
//   A786C(mat, ro1721C, ro17220, ro1721C, ro17210, ro17224,
//   ro17228) (f1..f6); slot74(sp30,&mat). sp2C=8008C8E0(pool58)
//   slot74(1); sp28=8009ACD8(pool58) slot74(1), slot58(sp28,0);
//   sp24=80089F80(pool58) slot74(1). B9F8(*(678+0x20), sp34/sp30/
//   sp2C/sp28/sp24). sp20=8012DE5C(pool58); 12E94(*(511B8+0x678),
//   sp20) (r4 is the DE5C return). Flag word sp1C built by
//   ori/rlwinm/oris chain = 0x10005 (kept as a constant).
//   Vec40 = {ro17224 x3} at sp40 (4th float also stored).
//   Loop i<*(271A8+0xC4): obj18=80134B3C(pool58 reload);
//   *(511B8+0x680+i*4)=obj18+0x20; 8012DD04(sp20,obj18);
//   8012DC28(sp20,i); sp14=800F5AD0(pool58); 12E94(obj18,sp14);
//   *(+0x700+i*4)=0; *(+0x6C0+i*4)=sp14; sp10=80111DA8(pool58,
//   sp14); 12E94(sp14,sp10); spC=8009001C(pool58);
//   *(+0x7E8+i*4)=spC; B9F8(*(sp10+0x20),spC) (2-arg; draft had a
//   bogus third); 10598(&sp8,*4604); slot74(spC,&sp1C,4,0,
//   slot8C(sp8)) (r7 is slot8C's return, computed first in
//   retail); release sp8; slot90(spC,4,1,0); slot94(spC,0,4);
//   r21=*(spC+0xC): corners (BC(obj,0,idx,&vec38), 68(obj,idx,
//   &vec50), 9C(obj,idx,&vec40)) for idx 0,1,3,2 with vec38/vec50
//   component stores (ro1721C/ro17224/ro1722C/ro17230/ro17218 in
//   the order at D11xx-D13xx); release spC,sp10,sp14,obj18.
//   +0x67C = 271A8+0x130, count +0x1A0=13: 13x build string
//   (strlen 1D4 + strlen(*(*67C+i*4)) + strlen(1CC) + 1 alloc,
//   13A2DC(buf,sz,fmt1DC,*(*67C+i*4)), obj=8009768C(
//   *(1B18D4(buf)+0xC),0), addref, release+store +0x74C+i*4,
//   1B8EB8(buf)). Same 5x with +0x67C=271A8+0x18C, dest +0x798,
//   count 5. *(271A8+0x1A0)=-1; *(511B8+0x67C)=0; release+assign
//   +0x7E4=800CC6E4(pool58); *(u8*)4D0F1=0; release sp20,sp24,
//   sp28,sp2C,sp30,sp34.
// fn_1_1D1818(void): release+clear +0x678; 1B8E20(*(511B8+0x82C))
//   (r3 loaded before the +0x678 clear store); *(+0x82C)=0;
//   16x release+clear +0x74C+i*4; 16x +0x798; release+clear +0x7E4.
// fn_1_1D1950(idx,arg1,off,farg0): delta=(f32)(idx -
//   *(s32*)(arg1+4)/2) (srawi+addze for the division); angle =
//   farg0 + ro17234 + *(f32*)(arg1+8)*delta; wrapped -=
//   ro17238*(s32)(angle/ro17238) (fctiwz trunc). 13A57C(&sin,&cos,
//   wrapped) (3-arg; other regs are address loads). base=
//   *(f32*)(arg1+0); t=base*(ro17224-sin); vec20={t*arg1_C +
//   arg1_1C, base*cos + arg1_20, -t - ro1723C}; A6EE0(
//   *(511B8+0x680+idx*4),&vec20) (2-arg). scale =
//   ro17224/(t*arg1_10 + ro17224); vec14={arg1_14*scale,
//   arg1_18*scale, ro17224}; A70D8(same mat,&vec14).
//   fade=abs(wrapped-ro17234) (<ro1721C negates). Key search 1
//   (keys stride 8 at +0x28, count +0x48): cror eq,lt,eq makes
//   the test fade<=key.x (not ==): key0 -> *(arg1+0x2C); else
//   first key_i.x >= fade interpolates (prev at +0x20+i*8);
//   else last key y at +0x24+count*8. Key search 2 same at
//   +0x4C/+0x6C (prev at +0x44+i*8, first y +0x50, last y at
//   +0x48+count*8). Pack: c1=(s32)(ro17240*r2), c0=(s32)(ro17240*
//   r1); word=(c0<<24)|(c1<<16)|(c1<<8)|c1 byteswapped via the
//   rlwinm/rlwimi rotates (= [c1,c1,c1,c0]); 4x slot98(
//   *(*(511B8+0x7E8+idx*4)+0xC), i, word). Tail: n =
//   idx+off wrapped into [0, *(271A8+0x1A0)) by the add/divw
//   sequence (C % after the negative fix-up loop); build string
//   as D0E24 (strlen 1D4 + strlen(*(*67C+n*4)) + strlen(1CC)+1);
//   if *(511B8+0x700+idx*4)!=0: 8005BC74(&res, *( *(511B8+0x6C0 +
//   idx*4)+0x20), old700, 0) (igResult hidden ptr in r3, r5 is
//   the old +0x700 value); *(+0x700+idx*4)=1B18D4(buf);
//   B9F8(*( *(511B8+0x6C0+idx*4)+0x20), new700); 1B8EB8(buf).
// fn_1_1D1D5C(arg0): 12 chain tests: 8003D81C(arg0,
//   9F9C(base+0x1E8, base+0x1F4+i*0x10))==0 -> return i+2
//   (i=0..12 for +0x1F4..+0x2B4); last +0x2B4 ==0 -> 0x14 else 2.
// fn_1_1D1F9C(u32): switch 0..15 -> base+0x2C0/2C8/2D4/2DC/2E4/
//   2F0/2F8/300/308/314/31C/324/32C/334/338/33C; default +0x2C0
//   (cmplwi >15 unsigned).
// fn_1_1D204C(void): g=*1ED2C; r=4B4AC(base+0x4B8,0) (2-arg);
//   sel=1D1D5C(r) (r3 is 4B4AC's return - draft dropped it);
//   flag = 8003D81C(base+0x4C4, 4B4AC(base+0x4D0,0))!=0 (subfe
//   bool). rec=80004(g,2,(void*)sel,0); buf=*519E4 (char*
//   global value); 13A2DC(buf,0x10,fmt4D8, t/60000, (t/1000)%60,
//   (t/10)%100, 60, t/1000) (r6..r10 divwu chain, 60000 =
//   0x10000-0x15A0); 4B730(*(base+0x390),buf); 13A2DC(buf+0x10,
//   0x10, rec+4) (rec+4 is the fmt string); 4B730(*(base+0x3A0),
//   buf+0x10); 13A2DC(buf+0x20,0x10, 1F9C(*(u32*)rec)); 4B730(
//   *(base+0x3B0),buf+0x20). 5x: rec=80004(g,flag,(void*)sel,i);
//   bufoff starts 0x30, +=0x10 per field: time at bufoff,
//   4B730(*(base+0x3DC+i*4), buf+bufoff); name fmt rec+4 ->
//   4B730(*(base+0x440+i*4),...); 1F9C(*(u32*)rec) ->
//   4B730(*(base+0x4A4+i*4),...). Return 1.
// fn_1_1D23F8(void): 42308(); *(271A8+0x1B0)=-1; byte
//   *(511B8+0x828)=1; mode=4B37C(base+0x568,0); *(+0xC0)=mode.
//   Switch (cmpwi chain): 1: BC=0, 67C=base+0x130, count =
//   (u8)4B5BC(base+0x578,0)==0 ? 13 : 12 (subfic/subfe bool);
//   2: same; 3: BC=0, 67C=base+0x18C, count = (u8)4B5BC(base+
//   0x588,0)==0 ? 6 : 5, 4BE4C(base+0x598,base+0x5A8,count);
//   else: nothing. items = 511B8+0x5FC + *(271A8+0xBC)*0x70;
//   for i<*(items+4): 1D1950(i,items,0,ro1721C) (f1 from *1721C).
//   *(271A8+0x1A4)=0; *(f32*)(+0x1AC)=ro1721C; return 0.
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/offsets/stores;
// conversions are C casts (retail 0x4330 trick); searches are
// loops with the cror <= test written explicitly.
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
    u32 refs;  // 0x04
};

struct IgResult {
    u32 value;
    IgResult() {}
    IgResult(const IgResult& other) : value(other.value) {}
};

struct Vec3 {
    f32 x, y, z;
};

struct ArgEntry {
    s32 id0;
    void* ptr4;
    u8 byte8;
    char pad9[3];
};

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_1ED2C;
extern u8 lbl_1_bss_4D0F1;
extern char* lbl_1_bss_519E4;
extern s32 lbl_1_data_2726C;
extern char lbl_1_bss_517B4[];
extern char lbl_1_bss_511B8[];
extern char lbl_1_data_271A8[];
extern char lbl_1_data_27360[];
extern f32 lbl_1_rodata_17210;
extern f32 lbl_1_rodata_17214;
extern f32 lbl_1_rodata_17218;
extern f32 lbl_1_rodata_1721C;
extern f32 lbl_1_rodata_17220;
extern f32 lbl_1_rodata_17224;
extern f32 lbl_1_rodata_17228;
extern f32 lbl_1_rodata_1722C;
extern f32 lbl_1_rodata_17230;
extern f32 lbl_1_rodata_17234;
extern f32 lbl_1_rodata_17238;
extern f32 lbl_1_rodata_1723C;
extern f32 lbl_1_rodata_17240;

void* fn_1_6EE4(void* a, void* b);
f32 fn_1_1798B0(void* a, s32 b, s32 c);
s32 fn_1_179780(void* a, s32 b, s32 c);
void fn_1_179630(void* a, s32 b);
s32 fn_1_42308(void);
void* fn_1_1B8D58(s32 size);
void* fn_800F5AD0(void* a);
void* fn_80093924(void* a);
void* fn_80094BD8(void* a);
void* fn_8008C8E0(void* a);
void* fn_8009ACD8(void* a);
void* fn_80089F80(void* a);
void* fn_8012DE5C(void* a);
void* fn_80112E94(void* a, void* b);
void fn_8005B9F8(void* owner, void* obj);
void fn_800590E4(void* p);
void fn_800A786C(void* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
void* fn_80134B3C(void* a);
void* fn_80111DA8(void* a, void* b);
void* fn_8009001C(void* a);
void fn_8012DD04(void* a, void* b);
void fn_8012DC28(void* a, s32 b);
void fn_1_10598(void** out, void* boot);
void fn_800A70D8(void* m, void* s);
void fn_800A6EE0(void* m, void* v);
void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);
void fn_1_1B8E20(void* p);
void* fn_1_1B18D4(char* a);
void* fn_8009768C(void* a, s32 b);
u8* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* p);
void fn_1_13A2DC(char* dst, s32 size, char* fmt, ...);
IgResult fn_8005BC74(void* list, void* value, s32 start);
void* fn_800CC6E4(void* a);
void* fn_1_80004(void* a, s32 b, void* c, u32 d);
void* fn_1_4B4AC(void* a, s32 b);
s32 fn_1_4B37C(void* a, s32 b);
u8 fn_1_4B5BC(void* a, s32 b);
void fn_1_4BE4C(void* a, void* b, s32 c);
void fn_1_4B730(void* a, void* b);
s32 fn_1_1BB3CC(void* a, char* b);
s32 fn_8003D81C(void* a, void* b);
void* fn_1_9F9C(void* a, void* b);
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

static inline void* pool58(void) {
    return *(void**)((char*)lbl_1_bss_730 + 0x58);
}

extern "C" s32 fn_1_1D1D5C(void* arg0);
extern "C" char* fn_1_1D1F9C(u32 arg0);
extern "C" void fn_1_1D1950(s32 idx, void* arg1, s32 off, f32 farg0);

extern "C" void fn_1_1D0BCC(void) {
    char* base = lbl_1_bss_517B4;
    void* holder = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_27360);
    f32 f480 = lbl_1_rodata_17210;
    s32 cnt;
    s32 i;
    s32 col;

    *(f32*)(base + 0) = fn_1_1798B0(holder, 1, 0);
    *(s32*)(base + 4) = fn_1_179780(holder, 1, 1);
    if (lbl_1_data_2726C < *(s32*)(base + 4)) {
        lbl_1_data_2726C = *(s32*)(base + 4);
    }
    *(f32*)(base + 8) = fn_1_1798B0(holder, 1, 2);
    *(f32*)(base + 0xC) = fn_1_1798B0(holder, 1, 3);
    *(f32*)(base + 0x10) = fn_1_1798B0(holder, 1, 4);
    *(f32*)(base + 0x14) = fn_1_1798B0(holder, 1, 5);
    *(f32*)(base + 0x18) = fn_1_1798B0(holder, 1, 6);
    *(f32*)(base + 0x1C) = fn_1_1798B0(holder, 1, 7);
    *(f32*)(base + 0x20) = f480 - fn_1_1798B0(holder, 1, 8);
    *(f32*)(base + 0x24) = fn_1_1798B0(holder, 1, 9);
    cnt = fn_1_179780(holder, 1, 10);
    *(s32*)(base + 0x48) = cnt;
    for (i = 0, col = 11; i < cnt; i++, col += 2) {
        char* e = base + i * 8;

        *(f32*)(e + 0x28) = fn_1_1798B0(holder, 1, col);
        *(f32*)(e + 0x2C) = fn_1_1798B0(holder, 1, col + 1);
    }
    cnt = fn_1_179780(holder, 1, col);
    *(s32*)(base + 0x6C) = cnt;
    col++;
    for (i = 0; i < cnt; i++, col += 2) {
        char* e = base + i * 8;

        *(f32*)(e + 0x4C) = fn_1_1798B0(holder, 1, col);
        *(f32*)(e + 0x50) = fn_1_1798B0(holder, 1, col + 1);
    }
    fn_1_179630(holder, -1);
    {
        void* realObj = *(void**)holder;
        void** vt = *(void***)realObj;

        ((void (*)(void*, void*))vt[0x2C / 4])(realObj, holder);
    }
}

extern "C" void fn_1_1D0E24(void) {
    char* base511 = lbl_1_bss_511B8;
    char* data = lbl_1_data_271A8;
    char mat[0x40];
    void* sp34;
    void* sp30;
    void* sp2C;
    void* sp28;
    void* sp24;
    void* sp20;
    s32 flagWord = 0x10005;
    Vec3 vec40;
    s32 i;
    s32 off;

    fn_1_42308();
    *(s32*)(data + 0xBC) = -1;
    *(s32*)(data + 0xC0) = -1;
    *(s32*)(data + 0x1A0) = -1;
    *(void**)(base511 + 0x67C) = 0;
    *(s32*)(data + 0x1A4) = -1;
    *(s32*)(data + 0x1A8) = -1;
    *(f32*)(data + 0x1AC) = lbl_1_rodata_17214;
    *(u8*)(base511 + 0x828) = 0;
    *(s32*)(data + 0x1B0) = -1;
    *(f32*)(data + 0x1B4) = lbl_1_rodata_17218;
    *(void**)(base511 + 0x82C) = fn_1_1B8D58(0x120);
    lbl_1_bss_4D0F1 = 1;
    refRelease(*(void**)(base511 + 0x678));
    *(void**)(base511 + 0x678) = fn_800F5AD0(pool58());
    sp34 = fn_80093924(pool58());
    sp30 = fn_80094BD8(pool58());
    fn_800A786C(mat, lbl_1_rodata_1721C, lbl_1_rodata_17220,
                lbl_1_rodata_1721C, lbl_1_rodata_17210,
                lbl_1_rodata_17224, lbl_1_rodata_17228);
    {
        void** vt = *(void***)sp30;

        ((void (*)(void*, void*))vt[0x74 / 4])(sp30, mat);
    }
    sp2C = fn_8008C8E0(pool58());
    {
        void** vt = *(void***)sp2C;

        ((void (*)(void*, void*))vt[0x74 / 4])(sp2C, (void*)1);
    }
    sp28 = fn_8009ACD8(pool58());
    {
        void** vt = *(void***)sp28;

        ((void (*)(void*, void*))vt[0x74 / 4])(sp28, (void*)1);
    }
    {
        void** vt = *(void***)sp28;

        ((void (*)(void*, s32))vt[0x58 / 4])(sp28, 0);
    }
    sp24 = fn_80089F80(pool58());
    {
        void** vt = *(void***)sp24;

        ((void (*)(void*, void*))vt[0x74 / 4])(sp24, (void*)1);
    }
    fn_8005B9F8(*(void**)((char*)*(void**)(base511 + 0x678) + 0x20), sp34);
    fn_8005B9F8(*(void**)((char*)*(void**)(base511 + 0x678) + 0x20), sp30);
    fn_8005B9F8(*(void**)((char*)*(void**)(base511 + 0x678) + 0x20), sp2C);
    fn_8005B9F8(*(void**)((char*)*(void**)(base511 + 0x678) + 0x20), sp28);
    fn_8005B9F8(*(void**)((char*)*(void**)(base511 + 0x678) + 0x20), sp24);
    sp20 = fn_8012DE5C(pool58());
    fn_80112E94(*(void**)(base511 + 0x678), sp20);
    vec40.x = lbl_1_rodata_17224;
    vec40.y = lbl_1_rodata_17224;
    vec40.z = lbl_1_rodata_17224;
    {
        Vec3 vec38;
        Vec3 vec50;
        s32 count = *(s32*)(data + 0xC4);

        vec38.x = lbl_1_rodata_1721C;
        vec38.y = lbl_1_rodata_1721C;
        vec38.z = lbl_1_rodata_17224;
        vec50.x = lbl_1_rodata_1722C;
        vec50.y = lbl_1_rodata_1722C;
        vec50.z = lbl_1_rodata_17218;
        for (i = 0, off = 0; i < count; i++, off += 4) {
            void* obj18 = fn_80134B3C(pool58());
            void* sp14;
            void* sp10;
            void* spC;
            void* r21;
            void* sp8 = 0;
            void* resObj;
            void** vt;

            *(void**)(base511 + 0x680 + off) = (char*)obj18 + 0x20;
            fn_8012DD04(sp20, obj18);
            fn_8012DC28(sp20, i);
            sp14 = fn_800F5AD0(pool58());
            fn_80112E94(obj18, sp14);
            *(void**)(base511 + 0x700 + off) = 0;
            *(void**)(base511 + 0x6C0 + off) = sp14;
            sp10 = fn_80111DA8(pool58(), sp14);
            fn_80112E94(sp14, sp10);
            spC = fn_8009001C(pool58());
            *(void**)(base511 + 0x7E8 + off) = spC;
            fn_8005B9F8(*(void**)((char*)sp10 + 0x20), spC);
            fn_1_10598(&sp8, lbl_1_bss_4604);
            vt = *(void***)sp8;
            resObj = ((void* (*)(void*))vt[0x8C / 4])(sp8);
            vt = *(void***)spC;
            ((void (*)(void*, void*, s32, s32, void*))vt[0x74 / 4])(
                spC, &flagWord, 4, 0, resObj);
            refRelease(sp8);
            vt = *(void***)spC;
            ((void (*)(void*, s32, s32, s32))vt[0x90 / 4])(spC, 4, 1, 0);
            vt = *(void***)spC;
            ((void (*)(void*, s32, s32))vt[0x94 / 4])(spC, 0, 4);
            r21 = *(void**)((char*)spC + 0xC);
            vt = *(void***)r21;
            ((void (*)(void*, s32, s32, void*))vt[0xBC / 4])(r21, 0, 0, &vec38);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x68 / 4])(r21, 0, &vec50);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x9C / 4])(r21, 0, &vec40);
            vec38.y = lbl_1_rodata_17224;
            vec50.y = lbl_1_rodata_17230;
            vt = *(void***)r21;
            ((void (*)(void*, s32, s32, void*))vt[0xBC / 4])(r21, 0, 1, &vec38);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x68 / 4])(r21, 1, &vec50);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x9C / 4])(r21, 1, &vec40);
            vec38.x = lbl_1_rodata_17224;
            vec50.x = lbl_1_rodata_17230;
            vt = *(void***)r21;
            ((void (*)(void*, s32, s32, void*))vt[0xBC / 4])(r21, 0, 3, &vec38);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x68 / 4])(r21, 3, &vec50);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x9C / 4])(r21, 3, &vec40);
            vec38.y = lbl_1_rodata_1721C;
            vec50.y = lbl_1_rodata_1722C;
            vt = *(void***)r21;
            ((void (*)(void*, s32, s32, void*))vt[0xBC / 4])(r21, 0, 2, &vec38);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x68 / 4])(r21, 2, &vec50);
            vt = *(void***)r21;
            ((void (*)(void*, s32, void*))vt[0x9C / 4])(r21, 2, &vec40);
            refRelease(spC);
            refRelease(sp10);
            refRelease(sp14);
            refRelease(obj18);
        }
    }
    {
        s32 pass;

        for (pass = 0; pass < 2; pass++) {
            s32 cnt = (pass == 0) ? 13 : 5;
            char* srcTable = data + ((pass == 0) ? 0x130 : 0x18C);
            char* destBase = base511 + ((pass == 0) ? 0x74C : 0x798);
            s32 j;
            s32 joff;

            *(void**)(base511 + 0x67C) = srcTable;
            *(s32*)(data + 0x1A0) = cnt;
            for (j = 0, joff = 0; j < cnt; j++, joff += 4) {
                u32 sz = strlen(data + 0x1D4) +
                         strlen(*(char**)(srcTable + joff)) +
                         strlen(data + 0x1CC) + 1;
                char* buf = (char*)fn_1_1B8E40((s32)sz);
                void* obj;

                fn_1_13A2DC(buf, (s32)sz, data + 0x1DC,
                            *(char**)(srcTable + joff));
                obj = fn_8009768C(*(void**)((char*)fn_1_1B18D4(buf) + 0xC), 0);
                refAdd(obj);
                refRelease(*(void**)(destBase + joff));
                *(void**)(destBase + joff) = obj;
                fn_1_1B8EB8(buf);
            }
        }
    }
    *(s32*)(data + 0x1A0) = -1;
    *(void**)(base511 + 0x67C) = 0;
    refRelease(*(void**)(base511 + 0x7E4));
    *(void**)(base511 + 0x7E4) = fn_800CC6E4(pool58());
    lbl_1_bss_4D0F1 = 0;
    refRelease(sp20);
    refRelease(sp24);
    refRelease(sp28);
    refRelease(sp2C);
    refRelease(sp30);
    refRelease(sp34);
}

extern "C" void fn_1_1D1818(void) {
    char* base = lbl_1_bss_511B8;
    void* p82C;
    s32 i;
    s32 off;

    refRelease(*(void**)(base + 0x678));
    *(void**)(base + 0x678) = 0;
    p82C = *(void**)(base + 0x82C);
    fn_1_1B8E20(p82C);
    *(void**)(base + 0x82C) = 0;
    for (i = 0, off = 0; i < 0x10; i++, off += 4) {
        refRelease(*(void**)(base + 0x74C + off));
        *(void**)(base + 0x74C + off) = 0;
    }
    for (i = 0, off = 0; i < 0x10; i++, off += 4) {
        refRelease(*(void**)(base + 0x798 + off));
        *(void**)(base + 0x798 + off) = 0;
    }
    refRelease(*(void**)(base + 0x7E4));
    *(void**)(base + 0x7E4) = 0;
}

static inline f32 keySearch1(char* arg1, f32 fade) {
    s32 count = *(s32*)(arg1 + 0x48);
    s32 i;

    if (fade <= *(f32*)(arg1 + 0x28)) {
        return *(f32*)(arg1 + 0x2C);
    }
    for (i = 1; i < count; i++) {
        char* key = arg1 + i * 8;
        f32 x = *(f32*)(key + 0x28);

        if (fade <= x) {
            f32 x0 = *(f32*)(key + 0x20);
            f32 y0 = *(f32*)(key + 0x24);
            f32 y1 = *(f32*)(key + 0x2C);

            return y0 + ((fade - x0) / (x - x0)) * (y1 - y0);
        }
    }
    return *(f32*)(arg1 + count * 8 + 0x24);
}

static inline f32 keySearch2(char* arg1, f32 fade) {
    s32 count = *(s32*)(arg1 + 0x6C);
    s32 i;

    if (fade <= *(f32*)(arg1 + 0x4C)) {
        return *(f32*)(arg1 + 0x50);
    }
    for (i = 1; i < count; i++) {
        char* key = arg1 + i * 8;
        f32 x = *(f32*)(key + 0x4C);

        if (fade <= x) {
            f32 x0 = *(f32*)(key + 0x44);
            f32 y0 = *(f32*)(key + 0x48);
            f32 y1 = *(f32*)(key + 0x50);

            return y0 + ((fade - x0) / (x - x0)) * (y1 - y0);
        }
    }
    return *(f32*)(arg1 + count * 8 + 0x48);
}

extern "C" void fn_1_1D1950(s32 idx, void* arg1P, s32 arg2, f32 farg0) {
    char* arg1 = (char*)arg1P;
    char* base511 = lbl_1_bss_511B8;
    char* data = lbl_1_data_271A8;
    s32 delta = idx - *(s32*)(arg1 + 4) / 2;
    f32 angle = farg0 + lbl_1_rodata_17234 +
                *(f32*)(arg1 + 8) * (f32)delta;
    f32 wrapped;
    f32 sinv;
    f32 cosv;
    f32 baseVal;
    f32 t;
    Vec3 vec20;
    Vec3 vec14;
    f32 fadeArg;
    f32 fade;
    f32 r1;
    f32 r2;
    s32 c1i;
    s32 c0i;
    u32 word;
    u32 packed;
    s32 k;
    s32 n;
    s32 count1A0;
    u32 sz;
    char* buf;

    angle = angle - lbl_1_rodata_17238 *
                        (f32)((s32)(angle / lbl_1_rodata_17238));
    wrapped = angle;
    fn_1_13A57C(&sinv, &cosv, wrapped);
    baseVal = *(f32*)(arg1 + 0);
    t = baseVal * (lbl_1_rodata_17224 - sinv);
    vec20.x = t * *(f32*)(arg1 + 0xC) + *(f32*)(arg1 + 0x1C);
    vec20.y = baseVal * cosv + *(f32*)(arg1 + 0x20);
    vec20.z = -t - lbl_1_rodata_1723C;
    fn_800A6EE0(*(void**)(base511 + 0x680 + idx * 4), &vec20);
    {
        f32 scale = lbl_1_rodata_17224 /
                    (t * *(f32*)(arg1 + 0x10) + lbl_1_rodata_17224);

        vec14.x = *(f32*)(arg1 + 0x14) * scale;
        vec14.y = *(f32*)(arg1 + 0x18) * scale;
        vec14.z = lbl_1_rodata_17224;
        fn_800A70D8(*(void**)(base511 + 0x680 + idx * 4), &vec14);
    }
    fadeArg = wrapped - lbl_1_rodata_17234;
    fade = fadeArg;
    if (fade < lbl_1_rodata_1721C) {
        fade = -fade;
    }
    r1 = keySearch1(arg1, fade);
    r2 = keySearch2(arg1, fade);
    c1i = (s32)(lbl_1_rodata_17240 * r2);
    c0i = (s32)(lbl_1_rodata_17240 * r1);
    word = ((u32)c0i << 24) | ((u32)c1i << 16) | ((u32)c1i << 8) | (u32)c1i;
    packed = ((word & 0xFF000000u) >> 24) | ((word & 0x00FF0000u) >> 8) |
             ((word & 0x0000FF00u) << 8) | ((word & 0xFFu) << 24);
    for (k = 0; k < 4; k++) {
        void* o = *(void**)(base511 + 0x7E8 + idx * 4);
        void** vt = *(void***)((char*)o + 0xC);

        o = *(void**)((char*)o + 0xC);
        vt = *(void***)o;
        ((void (*)(void*, s32, u32))vt[0x98 / 4])(o, k, packed);
    }
    count1A0 = *(s32*)(data + 0x1A0);
    n = idx + arg2;
    while (n < 0) {
        n += count1A0;
    }
    n = n % count1A0;
    sz = strlen(data + 0x1D4) + strlen(*(char**)(*(char**)(base511 + 0x67C) + n * 4)) +
         strlen(data + 0x1CC) + 1;
    buf = (char*)fn_1_1B8E40((s32)sz);
    fn_1_13A2DC(buf, (s32)sz, data + 0x1DC,
                *(char**)(*(char**)(base511 + 0x67C) + n * 4));
    if (*(u32*)(base511 + 0x700 + idx * 4) != 0) {
        IgResult res = fn_8005BC74(
            *(void**)((char*)*(void**)(base511 + 0x6C0 + idx * 4) + 0x20),
            *(void**)(base511 + 0x700 + idx * 4), 0);
        (void)res;
    }
    *(void**)(base511 + 0x700 + idx * 4) = fn_1_1B18D4(buf);
    fn_8005B9F8(*(void**)((char*)*(void**)(base511 + 0x6C0 + idx * 4) + 0x20),
                *(void**)(base511 + 0x700 + idx * 4));
    fn_1_1B8EB8(buf);
}

extern "C" s32 fn_1_1D1D5C(void* arg0) {
    char* base = lbl_1_data_271A8;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (fn_8003D81C(arg0, fn_1_9F9C(base + 0x1E8, base + 0x1F4 + i * 0x10)) == 0) {
            return i + 2;
        }
    }
    if (fn_8003D81C(arg0, fn_1_9F9C(base + 0x1E8, base + 0x2B4)) == 0) {
        return 0x14;
    }
    return 2;
}

extern "C" char* fn_1_1D1F9C(u32 arg0) {
    char* base = lbl_1_data_271A8;

    switch (arg0) {
    case 0:
        return base + 0x2C0;
    case 1:
        return base + 0x2C8;
    case 2:
        return base + 0x2DC;
    case 3:
        return base + 0x2D4;
    case 4:
        return base + 0x2E4;
    case 5:
        return base + 0x2F0;
    case 6:
        return base + 0x2F8;
    case 7:
        return base + 0x300;
    case 8:
        return base + 0x308;
    case 9:
        return base + 0x314;
    case 10:
        return base + 0x31C;
    case 11:
        return base + 0x324;
    case 12:
        return base + 0x32C;
    case 13:
        return base + 0x334;
    case 14:
        return base + 0x338;
    case 15:
        return base + 0x33C;
    default:
        return base + 0x2C0;
    }
}

static inline void formatTime(char* buf, char* fmt, u32 t) {
    fn_1_13A2DC(buf, 0x10, fmt, t / 60000, (t / 1000) % 60,
                (t / 10) % 100, 60, t / 1000);
}

extern "C" s32 fn_1_1D204C(void) {
    char* base = lbl_1_data_271A8;
    char* bufBase = lbl_1_bss_519E4;
    void* g = lbl_1_bss_1ED2C;
    void* rec;
    s32 sel;
    s32 flag;
    s32 bufoff;
    s32 i;

    sel = fn_1_1D1D5C(fn_1_4B4AC(base + 0x4B8, 0));
    flag = fn_8003D81C(base + 0x4C4, fn_1_4B4AC(base + 0x4D0, 0)) != 0;
    rec = fn_1_80004(g, 2, (void*)(u32)sel, 0);
    formatTime(bufBase, base + 0x4D8, *(u32*)((char*)rec + 0x14));
    fn_1_4B730(*(void**)(base + 0x390), bufBase);
    fn_1_13A2DC(bufBase + 0x10, 0x10, (char*)rec + 4);
    fn_1_4B730(*(void**)(base + 0x3A0), bufBase + 0x10);
    fn_1_13A2DC(bufBase + 0x20, 0x10, fn_1_1D1F9C(*(u32*)rec));
    fn_1_4B730(*(void**)(base + 0x3B0), bufBase + 0x20);
    bufoff = 0x30;
    for (i = 0; i < 5; i++) {
        char* recFmt;
        u32 recKind;

        rec = fn_1_80004(g, flag, (void*)(u32)sel, (u32)i);
        formatTime(bufBase + bufoff, base + 0x4D8,
                   *(u32*)((char*)rec + 0x14));
        fn_1_4B730(*(void**)(base + 0x3DC + i * 4), bufBase + bufoff);
        bufoff += 0x10;
        recFmt = (char*)rec + 4;
        fn_1_13A2DC(bufBase + bufoff, 0x10, recFmt);
        fn_1_4B730(*(void**)(base + 0x440 + i * 4), bufBase + bufoff);
        bufoff += 0x10;
        recKind = *(u32*)rec;
        fn_1_13A2DC(bufBase + bufoff, 0x10, fn_1_1D1F9C(recKind));
        fn_1_4B730(*(void**)(base + 0x4A4 + i * 4), bufBase + bufoff);
        bufoff += 0x10;
    }
    return 1;
}

extern "C" s32 fn_1_1D23F8(void) {
    char* data = lbl_1_data_271A8;
    char* base511 = lbl_1_bss_511B8;
    s32 mode;
    char* items;
    s32 i;

    fn_1_42308();
    *(s32*)(data + 0x1B0) = -1;
    *(u8*)(base511 + 0x828) = 1;
    mode = fn_1_4B37C(data + 0x568, 0);
    *(s32*)(data + 0xC0) = mode;
    switch (mode) {
    case 1:
    case 2:
        *(s32*)(data + 0xBC) = 0;
        *(void**)(base511 + 0x67C) = data + 0x130;
        *(s32*)(data + 0x1A0) =
            ((u8)fn_1_4B5BC(data + 0x578, 0) == 0 ? 13 : 12);
        break;
    case 3: {
        s32 cnt;

        *(s32*)(data + 0xBC) = 0;
        *(void**)(base511 + 0x67C) = data + 0x18C;
        cnt = ((u8)fn_1_4B5BC(data + 0x588, 0) == 0 ? 6 : 5);
        *(s32*)(data + 0x1A0) = cnt;
        fn_1_4BE4C(data + 0x598, data + 0x5A8, cnt);
        break;
    }
    default:
        break;
    }
    items = base511 + 0x5FC + *(s32*)(data + 0xBC) * 0x70;
    for (i = 0; i < *(s32*)(items + 4); i++) {
        fn_1_1D1950(i, items, 0, lbl_1_rodata_1721C);
    }
    *(s32*)(data + 0x1A4) = 0;
    *(f32*)(data + 0x1AC) = lbl_1_rodata_1721C;
    return 0;
}
