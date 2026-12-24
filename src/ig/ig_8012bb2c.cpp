// ig unit .text 0x8012BB2C-0x8012BC50 (fn_8012BB2C, 292 bytes)
// Temporary igObject: allocates a 0x20-byte instance, runs the igObject
// constructor, stores the class vtable, then destroys it again and returns the
// word the engine globals point at (+0x390 offset) read from the instance before
// the destruction. The three reference fields (+0x08, +0x10, +0x1C) are zero at
// that point, so their releases never reach fn_800590E4 in practice.
// When the allocation fails, the retail code still reads the word at the offset
// from address 0 (lwzx with a null base) and returns it; the C below keeps that.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_8021BF80[];

struct igTempObject {
    void* vtable;        /* +0x00 */
    igU32 _refCount;     /* +0x04 */
    igObject* _08;       /* +0x08 */
    igU32 _0C;           /* +0x0C */
    igObject* _10;       /* +0x10 */
    igU8 _14[8];         /* +0x14 */
    igObject* _1C;       /* +0x1C */
};

extern "C" void* fn_8012BB2C() {
    igTempObject* obj = (igTempObject*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_8021BF80;
        obj->_08 = 0;
        obj->_10 = 0;
        obj->_1C = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vtable = lbl_8021BF80;
        /* &obj->_1C: mwcc emits the member-address test (addic.) that retail has. */
        if (&obj->_1C && obj->_1C)
            obj->_1C->release();
        if (&obj->_10 && obj->_10)
            obj->_10->release();
        if (&obj->_08 && obj->_08)
            obj->_08->release();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
