// ig unit .text 0x8012C48C..0x8012CA68: probe of one 0x84-byte igObject (fn_8012C48C) and its destructor (fn_8012C560).
// Equivalent: the 25 child release sites of the destructor share igObject::release() through dropSlot; same order.

#include "ig/ig_meta_class.h"

extern "C" char lbl_8021BE54[];
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

// The child slot at byte `off` holds one reference: the address test is the retail addic. check, then release().
static inline void dropAt(igObject* self, igU32 off) {
    if ((igU32)self + off != 0) {
        igObject* c = *(igObject**)((char*)self + off);
        if (c)
            c->release();
    }
}

// Destroys the object: vtable reset, every child slot released, then deleted when flags > 0 (halfword compare).
extern "C" igObject* fn_8012C560(igObject* self, igS32 flags) {
    if (self) {
        void** s = (void**)self;
        s[0] = (void*)lbl_8021BE54;
        dropAt(self, 0x74);
        dropAt(self, 0x6C);
        dropAt(self, 0x68);
        dropAt(self, 0x64);
        dropAt(self, 0x60);
        dropAt(self, 0x5C);
        dropAt(self, 0x58);
        dropAt(self, 0x54);
        dropAt(self, 0x50);
        dropAt(self, 0x48);
        dropAt(self, 0x44);
        dropAt(self, 0x40);
        dropAt(self, 0x3C);
        dropAt(self, 0x38);
        dropAt(self, 0x34);
        dropAt(self, 0x30);
        dropAt(self, 0x2C);
        dropAt(self, 0x28);
        dropAt(self, 0x24);
        dropAt(self, 0x20);
        dropAt(self, 0x1C);
        dropAt(self, 0x18);
        dropAt(self, 0x14);
        dropAt(self, 0x10);
        dropAt(self, 0x08);
        if ((short)flags > 0)
            __dl__8igObjectFPv(self);
    }
    return self;
}

// Builds one object (pool 0), reads the word at the engine's +0x390 offset of it, then destroys it.
// The read is before the destructor call, as in retail; for a null object it reads address `offset`.
extern "C" igU32 fn_8012C48C() {
    igObject* o = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x84, 0);
    if (o) {
        __ct__8igObjectFv(o);
        void** s = (void**)o;
        s[0] = (void*)lbl_8021BE54;
        s[0x08 / 4] = 0;
        s[0x10 / 4] = 0;
        s[0x14 / 4] = 0;
        s[0x18 / 4] = 0;
        s[0x1C / 4] = 0;
        s[0x20 / 4] = 0;
        s[0x24 / 4] = 0;
        s[0x28 / 4] = 0;
        s[0x2C / 4] = 0;
        s[0x30 / 4] = 0;
        s[0x34 / 4] = 0;
        s[0x38 / 4] = 0;
        s[0x3C / 4] = 0;
        s[0x40 / 4] = 0;
        s[0x44 / 4] = 0;
        s[0x48 / 4] = 0;
        s[0x50 / 4] = 0;
        s[0x54 / 4] = 0;
        s[0x58 / 4] = 0;
        s[0x5C / 4] = 0;
        s[0x60 / 4] = 0;
        s[0x64 / 4] = 0;
        s[0x68 / 4] = 0;
        s[0x6C / 4] = 0;
        s[0x74 / 4] = 0;
    }
    igU32 value = *(igU32*)((char*)o + lbl_802329D0->_390);
    fn_8012C560(o, 1);
    return value;
}
