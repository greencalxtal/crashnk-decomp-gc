// Engine unit .text 0x80050A68..0x80051390: reads the engine settings from
// the configuration source of the global context, stores them into
// igContext, creates the memory pools and releases the string values
// (fn_80050A68).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern char lbl_801F8DB8[];
extern void* lbl_801F4A6C;
extern igResult lbl_802339D8;
extern igResult lbl_802339DC;
}

extern "C" igU32 fn_8004E148(void* ctx);
extern "C" void fn_8001E9D8(igContext*, void* value);
extern "C" void fn_8001EA50(igContext*, void* value);
extern "C" void fn_8001EAC8(igContext*, void* value);
extern "C" void fn_8001EB40(igContext*, void* value);
extern "C" void fn_8001EB9C(igContext*, void* value);
extern "C" void fn_8001EBF8(igContext*, void* value);
extern "C" void* fn_80031400(igU32 id);
extern "C" void* fn_800370A0(igU32 id);
extern "C" void fn_800326D4(void* object, void* value);
extern "C" void* fn_8004B0E8(int value);
extern "C" void fn_8004B2E0(void*);
extern "C" void fn_8004E808(void* value);
extern "C" void fn_800590E4(igObject* object);
extern "C" void fn_80062054(void* config, int mode, const char* name,
                           void* out, void* def, int flags);
extern "C" void fn_800622D8(void* config, int mode, const char* name,
                           void* out, const char* errName, int flags);
extern "C" void fn_800627B4(void* config, int mode, const char* name,
                           igU8* out, igU8 def, int flags);
extern "C" void fn_8006BD54(void* block, void* chunk);
extern "C" void* fn_8006E42C(igU32 id);
extern "C" int sprintf(char* buffer, const char* format, ...);

// The object passed in arg0: a settings holder with flags at +0x13C.
struct AppSettings {
    igU8 _00[0x13C];
    igU32 _13C;
};

// An engine object with a reference count at +4 and a field at +0x24.
struct PoolObject {
    void* vtable;
    igS32 refCount;
    igU8 _08[0x1C];
    igS32 _24;
};

static void releasePoolObject(PoolObject* object) {
    if (--object->refCount == 0 || (object->refCount & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)object);
}

extern "C" void fn_80050A68(AppSettings* settings, void* arg1) {
    igStringRef sp4C;
    igStringRef sp48;
    igStringRef sp44;
    igStringRef sp40;
    igStringRef sp3C;
    igStringRef sp20;
    char sp50[0x40];
    igS32 sp38;
    igS32 sp34;
    igS32 sp30;
    igS32 sp2C;
    igS32 sp28;
    igS32 sp24;
    igS32 sp18;
    igS32 sp14;
    igS32 sp10;
    igU8 spD;
    igU8 spC;
    igU8 spB;
    igU8 spA;
    igU8 sp9;
    igU8 sp8;
    const char* names = lbl_801F8DB8;
    igObject* head = (igObject*)lbl_802329D0->_30;
    igObject* current = (igObject*)lbl_802329D0->_34;
    igU32 id = fn_8004E148(lbl_802329D0);

    spD = (igU8)(settings->_13C & 1);
    spC = (igU8)((settings->_13C >> 1) & 1);
    fn_800627B4(lbl_802329D0->_38, 2, names + 0x318, &spD, spD, 0);
    if (spD != 0)
        ((igObjectVt*)settings)->v0x020((void*)(settings->_13C | 1));
    else
        ((igObjectVt*)settings)->v0x020((void*)(settings->_13C & ~1));
    lbl_802329D0->_70 = spD;

    fn_800627B4(lbl_802329D0->_38, 2, names + 0x330, &spC, spC, 0);
    if (spC != 0)
        ((igObjectVt*)settings)->v0x020((void*)(settings->_13C | 2));
    else
        ((igObjectVt*)settings)->v0x020((void*)(settings->_13C & ~2));

    fn_800627B4(lbl_802329D0->_38, 2, names + 0x34C, &spB, 0, 0);
    lbl_802329D0->_72 = spB;
    fn_800627B4(lbl_802329D0->_38, 2, names + 0x35C, &sp9, 0, 0);
    lbl_802329D0->_73 = sp9;
    fn_800627B4(lbl_802329D0->_38, 2, names + 0x378, &sp8, 0, 0);
    lbl_802329D0->_74 = sp8;

    fn_80062054(lbl_802329D0->_38, 2, names + 0x394, &sp38, (void*)0x80000, 0);
    lbl_802329D0->_78 = (igU32)sp38;
    fn_80062054(lbl_802329D0->_38, 2, names + 0x3B0, &sp30, (void*)-1, 0);
    lbl_802329D0->_7C = (igU32)sp30;
    fn_80062054(lbl_802329D0->_38, 2, names + 0x3CC, &sp2C, (void*)-1, 0);
    lbl_802329D0->_80 = (igU32)sp2C;
    fn_80062054(lbl_802329D0->_38, 2, names + 0x3EC, &lbl_801F4A6C, lbl_801F4A6C, 0);
    fn_80062054(lbl_802329D0->_38, 2, names + 0x40C, &sp28, (void*)-1, 0);
    lbl_802329D0->_84 = (igU32)sp28;
    fn_80062054(lbl_802329D0->_38, 2, names + 0x430, &sp24, (void*)-1, 0);
    lbl_802329D0->_88 = (igU32)sp24;

    fn_800622D8(lbl_802329D0->_38, 2, names + 0x454, &sp4C._p, names + 0x1E4, 0);
    fn_8001E9D8(lbl_802329D0, sp4C._p);
    fn_800622D8(lbl_802329D0->_38, 2, names + 0x468, &sp48._p, names + 0x1E4, 0);
    fn_8001EA50(lbl_802329D0, sp48._p);
    fn_800622D8(lbl_802329D0->_38, 2, names + 0x47C, &sp44._p, names + 0x1E4, 0);
    fn_8001EAC8(lbl_802329D0, sp44._p);

    fn_80062054(lbl_802329D0->_38, 2, names + 0x494, &sp34, (void*)-1, 0);
    fn_8004E808((void*)sp34);
    fn_800627B4(lbl_802329D0->_38, 2, names + 0x4AC, &spA, 0, 0);
    lbl_802329D0->_71 = spA;

    fn_800622D8(lbl_802329D0->_38, 2, names + 0x4C4, &sp40._p, names + 0x1E4, 0);
    fn_8001EB40(lbl_802329D0, sp40._p);
    fn_800622D8(lbl_802329D0->_38, 2, names + 0x4DC, &sp20._p, names + 0x1E4, 0);
    fn_8001EB9C(lbl_802329D0, sp20._p);
    fn_800622D8(lbl_802329D0->_38, 2, names + 0x4FC, &sp3C._p, names + 0x1E4, 0);
    fn_8001EBF8(lbl_802329D0, sp3C._p);

    if (sp3C._p != 0 && sp3C._p[0] != 0) {
        PoolObject* object = (PoolObject*)fn_80031400(id);
        PoolObject* other = (PoolObject*)fn_8006E42C(id);
        ((igObjectVt3*)object)->v0x054(&sp18, object, sp3C._p);
        if (sp18 == (igS32)lbl_802339D8.value) {
            (*(void (**)(void*, void*, void*, igS32))((char*)*(void***)object + 0x64))(
                &sp14, object, other, 1);
            if (sp14 == (igS32)lbl_802339DC.value) {
                releasePoolObject(other);
                other = 0;
            }
            ((igObjectVt2*)object)->v0x058(&sp10, object);
            releasePoolObject(object);
        }
        lbl_802329D0->_50 = other;
    }

    if (spD != 0) {
        PoolObject* object = (PoolObject*)fn_800370A0(id);
        fn_800326D4(object, (void*)sp38);
        ((igObjectVt*)object)->v0x050(object);
        ((igObjectVt2*)head)->v0x138(head, object);
        releasePoolObject(object);
        fn_8004B2E0(fn_8004B0E8(4));
        object->_24++;
        if (sp20._p[0] != 0 && current != head) {
            PoolObject* other = (PoolObject*)fn_800370A0(id);
            fn_800326D4(other, (void*)0x6000);
            ((igObjectVt*)other)->v0x050(other);
            ((igObjectVt2*)current)->v0x138(current, other);
            releasePoolObject(other);
        }
        for (igS32 i = 0; i < 0x27; i++) {
            if (i == 2)
                continue;
            void* entry = ((igObjectVt2*)settings)->v0x008(settings, (void*)i);
            if (entry != 0 && ((igObjectVt0*)entry)->v0x134() == 0) {
                if (spC != 0 && i != 0) {
                    PoolObject* other = (PoolObject*)fn_800370A0(id);
                    igS32 value = sp38;
                    sprintf(sp50, names + 0x50C,
                            ((igObjectVt2*)settings)->v0x014(settings, (void*)i));
                    fn_80062054(lbl_802329D0->_38, 2, sp50, &value, (void*)value, 0);
                    fn_800326D4(other, (void*)value);
                    ((igObjectVt*)other)->v0x050(other);
                    ((igObjectVt2*)entry)->v0x138(entry, other);
                    releasePoolObject(other);
                } else {
                    ((igObjectVt2*)entry)->v0x138(entry, object);
                }
            }
        }
        lbl_802329D0->_54 = object;
        object->_24--;
    }
}
