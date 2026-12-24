// ig unit (fn_8012D58C): compares the names (+8) of two objects of the class lbl_80242090.
#include "global.h"
extern "C" int strcmp(const char* a, const char* b);

extern "C" void* lbl_80242090;
extern "C" u8 fn_8005A5AC(void* obj, void* meta);

struct Named {
    u8 _00[8];
    const char* name;
};

static inline Named* dynamicCast(Named* o) {
    if (o != 0 && fn_8005A5AC(o, lbl_80242090))
        return o;
    return 0;
}

extern "C" int fn_8012D58C(Named* self, Named* other) {
    // Retail reads the name through null when `other` is null or of another class.
    Named* o = dynamicCast(other);
    return strcmp(self->name, o->name);
}
