// Engine unit .text 0x8001D258..0x8001D9E0: root string setup and the start-up
// of the object that owns the engine services (2 functions). Retail names
// unknown; they keep their fn_ symbols. Flags: cflags_engine in configure.py,
// lowered to optimization level 1 by the pragmas below.
//
// EQUIVALENT. This translation unit reloads fields it has just stored and
// materialises string headers, which GC/2.7 only does at level 1.

#include "ig/ig_object.h"

#pragma optimization_level 1
#pragma peephole on

extern "C" {
const char* fn_8007EA28(const char* s);
void* fn_80046988(int size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* table, const char* text);
extern void* lbl_802333A8;
extern char lbl_801F0D20[]; /* "IG_ROOT" */
extern char lbl_801F0D28[];
extern char lbl_801F0A78[]; /* base of this unit's strings */
extern const char lbl_801E6674[]; /* "system" */
extern igU8 lbl_801FB6D6;
extern const char* lbl_802329E0;
extern void* lbl_802329D4;
extern void* lbl_802334F8;
extern void* lbl_802335F0;
extern void* lbl_80233CF8;
extern const char* lbl_801FBAF4;
extern char* lbl_801FC674; /* the empty string */

unsigned long strlen(const char* s);
void* memset(void* dst, int value, unsigned long size);

igObject* fn_80063F44(igMemoryPool* pool);
int fn_800617B0();
igObject* fn_8004DC74(igMemoryPool* pool);
void fn_8004D0C0(void* name, const char* text, unsigned long length);
void fn_800617F0(void* self, void* a, void* b);
void* fn_8002F87C(igMemoryPool* pool);
void fn_8002D6AC(void* self, int value);
void fn_8004451C();
void* fn_8005F270(igMemoryPool* pool);
void fn_8005E950(void* self);
void fn_8005E598(void* self, const char* a, const char* b, int c);
void fn_80064748(void* self, void* value);
void* fn_80065E58(igMemoryPool* pool);
void* fn_8002BBB8(igMemoryPool* pool);
void fn_800649A4(void* self, void* value);
void fn_800627B4(void* self, int category, const char* name, void* value, int a, int b);
void fn_80062054(void* self, int category, const char* name, void* value, int a, int b);
void* fn_80067BA4(igMemoryPool* pool);
void* fn_8004B0E8(unsigned long size);
void* fn_8004E148();
void* fn_800370A0(void* arg);
void fn_800326D4(void* self, int size);
void fn_80039574();
void* fn_80070994(void* arg);
void fn_8005E220(const char* format, ...);
void fn_8005E4F8();
int fn_80061E00(void* self, const char* name, int flag);
int fn_80062E38(void* self);
void* fn_8006D214(igMemoryPool* pool);
void fn_8006C978(void* self, int value);
void fn_8006C980(void* self, int value);
void fn_8006C988(void* self);
void* fn_80062E24(void* self, int index);
void fn_8006CC74(void* self, const char* name);
void* fn_8001E860(void* self, const char* name);
igResult fn_80057110(void* object, void* arg);
void fn_8006B5DC(int value);
}

/* String header placed 8 bytes before the characters. */
inline igStringHeader* header(char* p) { return (igStringHeader*)(p - 8); }
inline void releaseString(char* p) {
    if (p) {
        igStringHeader* h = header(p);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

/* The string table singleton is created on first use. */
inline char* intern(const char* s) {
    if (!lbl_802333A8) {
        void* table = fn_80046988(16);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    return fn_800468DC(lbl_802333A8, s);
}

struct String {
    char* _p;
    String() : _p(0) {}
    ~String() { releaseString(_p); }
    void operator=(const char* s) {
        char* v = intern(s);
        releaseString(_p);
        _p = v;
        if (v)
            header(v)->count++;
    }
};

/* Reference that adopts the object it is built from. */
struct Adopted {
    igObject* _p;
    Adopted(void* p) : _p((igObject*)p) {}
    ~Adopted() {
        if (_p)
            _p->release();
    }
};

#define FIELD(p, type, off) (*(type*)((char*)(p) + (off)))

/* Virtual slots reached by this unit, named by vtable offset (slot 0 is at
 * +0x08). The objects come from the game's data, so their vptr is mwcc's
 * (table start, slot n at 8 + 4n): the host Itanium ABI needs the two header
 * dummies first, exactly as IG_MWCC_VT_HEADER() does. */
#define V(n) virtual void v##n();
class Slot030 {
public:
#ifdef PORT
    virtual void _portHeader0();
    virtual void _portHeader1();
#endif
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    virtual void vf_030();
};
class Slot060 {
public:
#ifdef PORT
    virtual void _portHeader0();
    virtual void _portHeader1();
#endif
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13)
    V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
    virtual void vf_060();
};
class Extra : public igObject {
public:
    virtual void vf_050();
};
class Pool : public igObject {
public:
    virtual void vf_050();
    virtual igResult vf_054(void* memory, igU64 size, int flag);
    V(20) V(21) V(22) V(23) V(24)
    virtual void vf_06C();
    V(26) V(27) V(28) V(29)
    virtual igResult vf_080(igU64 size);
    V(31) V(32) V(33) V(34) V(35) V(36)
    virtual igU64 vf_09C();
    V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48) V(49)
    V(50) V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58) V(59) V(60) V(61)
    V(62) V(63) V(64) V(65) V(66) V(67) V(68) V(69) V(70) V(71) V(72) V(73)
    V(74) V(75)
    virtual void vf_138(void* object);
};
#undef V

/* Stores an object into a counted reference slot. */
inline void assign(igObject*& slot, igObject* value) {
    if (value)
        value->addRef();
    if (slot)
        slot->release();
    slot = value;
}

#pragma auto_inline off
extern "C" void fn_8001D258(void* self) {
    String name;
    name = fn_8007EA28(lbl_801F0D20);
    releaseString(FIELD(self, char*, 0x394));
    FIELD(self, char*, 0x394) = name._p;
    char* v = intern(lbl_801F0D28);
    releaseString(FIELD(self, char*, 0x398));
    FIELD(self, char*, 0x398) = v;
}
#pragma auto_inline reset

extern "C" void fn_8001D3FC(void* self) {
    char* base = lbl_801F0A78;

    fn_8001D258(self);
    FIELD(self, igObject*, 0x38) = fn_80063F44(0);
    if (lbl_801FB6D6 && (igU8)fn_800617B0()) {
        if (lbl_802329E0) {
            Adopted text(fn_8004DC74(0));
            fn_8004D0C0(base + 0x2B4, lbl_802329E0, strlen(lbl_802329E0));
            assign(FIELD(FIELD(self, void*, 0x38), igObject*, 0xC), text._p);
        }
        fn_800617F0(FIELD(self, void*, 0x38), base, base);
    }
    FIELD(self, void*, 0x3C) = fn_8002F87C(0);
    fn_8002D6AC(FIELD(self, void*, 0x3C), 0);
    fn_8004451C();
    FIELD(self, void*, 0x4C) = fn_8005F270(0);
    fn_8005E950(FIELD(self, void*, 0x4C));
    fn_8005E598(FIELD(self, void*, 0x4C), base + 0x2C0, base + 0x2C8, 1);

    void* source = FIELD(self, void*, 0x18);
    FIELD(self, igU32, 0xC) = FIELD(source, igU32, 0xC);
    FIELD(self, igU32, 0x10) = FIELD(lbl_802335F0, igU32, 0xC);
    fn_80064748(lbl_802335F0, source);

    FIELD(self, void*, 0x40) = fn_80065E58(0);
    lbl_802329D4 = FIELD(self, void*, 0x40);

    Adopted system(fn_8002BBB8(0));
    {
        void* object = system._p;
        char* v = intern(lbl_801E6674);
        releaseString(FIELD(object, char*, 0x14));
        FIELD(object, char*, 0x14) = v;
    }
    fn_800649A4(FIELD(self, void*, 0x40), system._p);
    FIELD(system._p, igS32, 0x30)++;

    fn_800627B4(FIELD(self, void*, 0x38), 2, base + 0x2D0, (char*)self + 0x75, 1, 0);
    fn_800627B4(FIELD(self, void*, 0x38), 2, base + 0x2EC, (char*)self + 0x76, 1, 0);
    fn_80062054(FIELD(self, void*, 0x38), 2, base + 0x304, (char*)self + 0x48, 0, 0);
    fn_80062054(FIELD(self, void*, 0x38), 2, base + 0x320, (char*)self + 0x64, 0, 0);
    if (lbl_802334F8)
        ((Slot030*)lbl_802334F8)->vf_030();

    if (FIELD(self, igU32, 0x48)) {
        FIELD(self, Pool*, 0x44) = (Pool*)fn_80067BA4(0);
        void* memory = fn_8004B0E8(FIELD(self, igU32, 0x48));
        memset(memory, 0, FIELD(self, igU32, 0x48));
        FIELD(self, Pool*, 0x44)->vf_054(memory, FIELD(self, igU32, 0x48), 1);
        FIELD(self, Pool*, 0x44)->vf_080(FIELD(self, Pool*, 0x44)->vf_09C());
        if (FIELD(self, igU8, 0x70) && FIELD(self, igU8, 0x71)) {
            Extra* extra = (Extra*)fn_800370A0(fn_8004E148());
            fn_800326D4(extra, 0x4000);
            extra->vf_050();
            FIELD(self, Pool*, 0x44)->vf_138(extra);
        }
        FIELD(self, Pool*, 0x44)->vf_06C();
        assign(FIELD(FIELD(self, void*, 0x40), igObject*, 0x34), FIELD(self, igObject*, 0x44));
    }

    fn_80062054(FIELD(self, void*, 0x38), 2, base + 0x338, (char*)self + 0x38C, 0, 0);
    fn_80039574();
    lbl_80233CF8 = fn_80070994(FIELD(self, void*, 0x34));
    ((Slot060*)lbl_80233CF8)->vf_060();
    fn_8005E220(base + 0x354, lbl_801FBAF4);
    fn_8005E4F8();

    if (FIELD(self, igS32, 0x64) != 0) {
        int key = fn_80061E00(FIELD(self, void*, 0x38), base + 0x35C, 1);
        if (key != -1) {
            int count = fn_80062E38(FIELD(self, void*, 0x38));
            FIELD(self, void*, 0x68) = fn_8006D214(0);
            fn_8006C978(FIELD(self, void*, 0x68), 0x200);
            fn_8006C980(FIELD(self, void*, 0x68), 0x10);
            fn_8006C988(FIELD(self, void*, 0x68));
            for (int i = 0; i < count; i++) {
                void* entry = fn_80062E24(FIELD(self, void*, 0x38), i);
                if (entry && FIELD(entry, igS32, 8) == key) {
                    void* flag = FIELD(entry, void*, 0xC);
                    if (flag) {
                        const char* text = FIELD(flag, char*, 8);
                        if ((text ? text : lbl_801FC674) &&
                            *(text ? text : lbl_801FC674) == '0')
                            continue;
                    }
                    const char* name = FIELD(FIELD(entry, void*, 0x10), char*, 8);
                    if (!name)
                        name = lbl_801FC674;
                    fn_8006CC74(FIELD(self, void*, 0x68), name);
                    if (FIELD(self, void*, 0x60)) {
                        void* object = fn_8001E860(self, name);
                        if (object)
                            fn_80057110(object, FIELD(self, void*, 0x60));
                    }
                }
            }
        }
    }
    fn_8006B5DC(1);
}
