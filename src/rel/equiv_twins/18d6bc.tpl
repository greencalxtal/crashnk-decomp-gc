//@ group: fn_1_18D6BC
//@ reference: fn_1_18D6BC
// 488 B, 3 copies. Two name-registration halves: fetch a string object, intern
// a static string through the lazy pool (new 0x10 + constructor), assign it,
// release the temporary string header, set the mode word (+8 = 0 then 0xC),
// finalise, register with the owner and drop the object's reference count.
#include "rel/twins.h"

struct Eq18D6BCObj {
    u32 f0;
    u32 refs;   // 0x04
    u32 f8;     // 0x08
};

extern "C" {
extern void* ${s1}();
extern void* ${s2}(void*);
extern char ${s3};
extern void* ${s4};
extern void* ${s5}(int size);
extern void* ${s6}(void*);
extern void* ${s7}(void* pool, void* text);
extern void ${s8}(void* obj, void** name);
extern void ${s9}(void* block, void* chunk);
extern void ${s10}(void* obj);
extern void ${s11}(void* owner, void* obj);
extern void ${s12}(void* obj);
extern char ${s13};
}

static void eq18d6bc_register(void* owner, Eq18D6BCObj* o, char* name, u32 mode) {
    void* tmp;
    if (name != 0) {
        if (!${s4}) {
            void* v = ${s5}(0x10);
            if (v) {
                v = ${s6}(v);
            }
            ${s4} = v;
        }
        tmp = ${s7}(${s4}, name);
        ${s8}(o, &tmp);
        if (tmp) {
            u32* h = (u32*)tmp - 2;
            u32 n = h[1] - 1;
            h[1] = n;
            if (n == 0) {
                ${s9}((void*)h[0], h);
            }
        }
        o->f8 = mode;
        ${s10}(o);
        ${s11}(owner, o);
        u32 n = o->refs - 1;
        o->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            ${s12}(o);
        }
    }
}

extern "C" void ${name}(void* owner) {
    Eq18D6BCObj* o = (Eq18D6BCObj*)${s2}(${s1}());
    eq18d6bc_register(owner, o, &${s3}, 0);
    o = (Eq18D6BCObj*)${s2}(${s1}());
    eq18d6bc_register(owner, o, &${s13}, 0xC);
}
