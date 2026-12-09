// Engine unit .text 0x80062194..0x800622D8: resolves or creates a meta entry
// and swaps it into the caller's reference slot (1 function).
#include "ig/ig_object.h"

extern "C" {
void* fn_800633C4(void* self, igS32 id, const char* name, igU8 create);
void* fn_8005A8B4(void* self);
void* fn_8006AF4C();
void fn_8006A5D0(void* handle, const char* name);
void fn_80062EF4(void* self, igS32 id, const char* name, void* value);
}

struct Handle {
    igU8 _00[0xC];
    igObject* _0C;
};

extern "C" igS32 fn_80062194(void* self, igS32 id, const char* name, igObject** out,
                             const char* srcName, igU8 flag) {
    Handle* h = (Handle*)fn_800633C4(self, id, name, 0);
    if (h) {
        igObject* v = h->_0C;
        if (v)
            v->addRef();
        igObject* old = *out;
        if (old)
            old->release();
        *out = v;
    } else {
        fn_8005A8B4(self);
        igObject* e = (igObject*)fn_8006AF4C();
        fn_8006A5D0(e, srcName);
        if (e)
            e->addRef();
        igObject* old = *out;
        if (old)
            old->release();
        *out = e;
        if (flag)
            fn_80062EF4(self, id, name, (void*)srcName);
        if (e)
            e->release();
    }
    return h != 0;
}
