// REL unit .text 0xACFD4..0xAD170 (game modes and scene dispatch): per-frame
// tick of one scene driver. It marks itself busy (byte +8), publishes a
// 64-bit microsecond stamp and a callback to the shared timer object, ticks
// every node of the scene list through vtable 0x58, then queries the scene
// object at +0x18 (vtable 0x2A4): when the query fails it reports the
// failure string, otherwise it ticks the nodes again through 0x5C, runs the
// scene update fn_1_AD258, calls vtable 0x2A8 and clears the busy byte.
//
// MATCHING. The engine objects are C++ with a shared vtable shape; the calls
// are written as virtual calls because mwcc only emits the retail
// `lwz r12,0(r3); lwz r12,slot(r12); mtctr r12; bctrl` sequence for them (a
// function-pointer expression loads the vtable into a scratch register
// first). `Obj` is a placeholder with one virtual per 4-byte vtable slot,
// named by its offset; only the slots used here are ever called.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

// Placeholder for every engine object this unit calls virtually: one virtual
// per 4-byte vtable slot from 0x08 to 0x2A8, named by slot offset. It is
// never instantiated, so no vtable is emitted.
class Obj {
public:
    virtual void m008();
    virtual void m00C();
    virtual void m010();
    virtual void m014();
    virtual void m018();
    virtual void m01C();
    virtual void m020();
    virtual void m024();
    virtual void m028();
    virtual void m02C();
    virtual void m030();
    virtual void m034();
    virtual void m038();
    virtual void m03C();
    virtual void m040();
    virtual void m044();
    virtual void m048();
    virtual void m04C();
    virtual void m050();
    virtual void m054();
    virtual void m058();
    virtual void m05C();
    virtual void m060();
    virtual void m064();
    virtual void m068();
    virtual void m06C();
    virtual void m070();
    virtual void m074();
    virtual void m078();
    virtual void m07C();
    virtual void m080();
    virtual void m084();
    virtual void m088();
    virtual void m08C();
    virtual void m090();
    virtual void m094();
    virtual void m098();
    virtual void m09C();
    virtual void m0A0();
    virtual void m0A4();
    virtual void m0A8();
    virtual void m0AC();
    virtual void m0B0();
    virtual void m0B4();
    virtual void m0B8();
    virtual void m0BC();
    virtual void m0C0();
    virtual void m0C4();
    virtual void m0C8();
    virtual void m0CC();
    virtual void m0D0();
    virtual void m0D4();
    virtual void m0D8();
    virtual void m0DC();
    virtual void m0E0();
    virtual void m0E4();
    virtual void m0E8();
    virtual void m0EC();
    virtual void m0F0();
    virtual void m0F4();
    virtual void m0F8();
    virtual void m0FC();
    virtual void m100();
    virtual void m104();
    virtual void m108();
    virtual void m10C();
    virtual void m110();
    virtual void m114();
    virtual void m118();
    virtual void m11C();
    virtual void m120();
    virtual void m124();
    virtual void m128();
    virtual void m12C();
    virtual void m130();
    virtual void m134();
    virtual void m138();
    virtual void m13C();
    virtual void m140();
    virtual void m144();
    virtual void m148();
    virtual void m14C();
    virtual void m150();
    virtual void m154();
    virtual void m158();
    virtual void m15C();
    virtual void m160();
    virtual void m164();
    virtual void m168();
    virtual void m16C();
    virtual void m170();
    virtual void m174();
    virtual void m178();
    virtual void m17C();
    virtual void m180();
    virtual void m184();
    virtual void m188();
    virtual void m18C();
    virtual void m190();
    virtual void m194();
    virtual void m198();
    virtual void m19C();
    virtual void m1A0();
    virtual void m1A4();
    virtual void m1A8();
    virtual void m1AC();
    virtual void m1B0();
    virtual void m1B4();
    virtual void m1B8();
    virtual void m1BC();
    virtual void m1C0();
    virtual void m1C4();
    virtual void m1C8();
    virtual void m1CC();
    virtual void m1D0();
    virtual void m1D4();
    virtual void m1D8();
    virtual void m1DC();
    virtual void m1E0();
    virtual void m1E4();
    virtual void m1E8();
    virtual void m1EC();
    virtual void m1F0();
    virtual void m1F4();
    virtual void m1F8();
    virtual void m1FC();
    virtual void m200();
    virtual void m204();
    virtual void m208();
    virtual void m20C();
    virtual void m210();
    virtual void m214();
    virtual void m218();
    virtual void m21C();
    virtual void m220();
    virtual void m224();
    virtual void m228();
    virtual void m22C();
    virtual void m230();
    virtual void m234();
    virtual void m238();
    virtual void m23C();
    virtual void m240();
    virtual void m244();
    virtual void m248();
    virtual void m24C();
    virtual void m250();
    virtual void m254();
    virtual void m258();
    virtual void m25C();
    virtual void m260();
    virtual void m264();
    virtual void m268();
    virtual void m26C();
    virtual void m270();
    virtual void m274();
    virtual void m278();
    virtual void m27C();
    virtual void m280();
    virtual void m284();
    virtual void m288();
    virtual void m28C();
    virtual void m290();
    virtual void m294();
    virtual void m298();
    virtual void m29C();
    virtual void m2A0();
    virtual u8 m2A4();
    virtual void m2A8();
};

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define S64(p, off) (*(long long*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_58FB8;
extern "C" char lbl_1_data_10A88[];
extern "C" void fn_800795F4(const char* fmt, ...);
extern "C" void fn_1_AC6B0(void* value);
extern "C" void fn_1_AD258(void* self);

extern "C" void fn_1_ACFD4(void* self) {
    u8* p = (u8*)self;
    p[8] = 1;
    s32 ticks;
    if (lbl_1_bss_84C0 != 0)
        ticks = S32(PTR(lbl_1_bss_84C0, 4), 0xC);
    else
        ticks = 0;
    if (lbl_1_bss_58FB8 != 0) {
        S64(lbl_1_bss_58FB8, 0x258) = (unsigned long long)ticks * 1000000;
        PTR(lbl_1_bss_58FB8, 0x260) = (void*)fn_1_AC6B0;
    }
    s32 i;
    s32 count = S32(PTR(PTR(PTR(p, 0), 0x1C), 8), 8);
    for (i = 0; i < count; i++) {
        Obj* obj = (Obj*)((void**)PTR(PTR(PTR(PTR(p, 0), 0x1C), 8), 0x10))[i];
        obj->m058();
    }
    Obj* scene = (Obj*)PTR(PTR(p, 0), 0x18);
    if (scene->m2A4() == 0) {
        fn_800795F4(lbl_1_data_10A88);
    } else {
        for (i = 0; i < count; i++) {
            Obj* obj = (Obj*)((void**)PTR(PTR(PTR(PTR(p, 0), 0x1C), 8), 0x10))[i];
            obj->m05C();
        }
        fn_1_AD258(self);
        ((Obj*)PTR(PTR(p, 0), 0x18))->m2A8();
        p[8] = 0;
    }
}
