//@ group: fn_1_193830
//@ reference: fn_1_193830
// 692 B, 2 copies. Three name-registration halves at +0xA8/+0xB0/+0xBC of one
// static block, modes 0/4/0x10, each: fetch a string object, intern the static
// string through the lazy pool, assign it, release the temporary header, set
// the mode word, finalise, register with the owner and drop the refcount.
#include "rel/twins.h"

struct Eq193830Obj {
    u32 f0;
    u32 refs;   // 0x04
    u32 f8;     // 0x08
};

extern "C" {
extern char ${s1};
extern void* ${s2}();
extern void* ${s3}(void*);
extern void* ${s4};
extern void* ${s5}(int size);
extern void* ${s6}(void*);
extern void* ${s7}(void* pool, void* text);
extern void ${s8}(void* obj, void** name);
extern void ${s9}(void* block, void* chunk);
extern void ${s10}(void* obj);
extern void ${s11}(void* owner, void* obj);
extern void ${s12}(void* obj);
extern void* ${s13}(void*);
extern void* ${s14}(void*);
}

static void eq193830_register(void* owner, Eq193830Obj* o, char* name, u32 mode) {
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
    eq193830_register(owner, (Eq193830Obj*)${s3}(${s2}()), &${s1} + 0xA8, 0);
    eq193830_register(owner, (Eq193830Obj*)${s13}(${s2}()), &${s1} + 0xB0, 4);
    eq193830_register(owner, (Eq193830Obj*)${s14}(${s2}()), &${s1} + 0xBC, 0x10);
}
