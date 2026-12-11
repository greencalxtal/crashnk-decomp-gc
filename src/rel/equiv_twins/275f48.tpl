//@ group: fn_1_275F48
//@ reference: fn_1_275F48
// 216 B, 2 copies. Constructor: install a vtable then a second one over it,
// build the +8, +0x24 and +0x30 subobjects, clear +0x44, store the argument at
// +0x40 and, when it exceeds the +0xC capacity, grow +8 and fill +0x14 up to
// it one index at a time; finally resize +0x24. Returns self.
#include "rel/twins.h"

struct Eq275F48Self {
    void* f0;        // 0x00
    void* f4;        // 0x04
    s32 f8;          // 0x08
    s32 fC;          // 0x0C
    s32 f10;         // 0x10
    s32 f14;         // 0x14
    char pad18[0xC]; // 0x18
    s32 f24;         // 0x24
    char pad28[8];   // 0x28
    s32 f30;         // 0x30
    char pad34[0xC]; // 0x34
    s32 f40;         // 0x40
    s32 f44;         // 0x44
};

extern "C" {
extern char ${s1}[];   // first vtable
extern char ${s2}[];   // second vtable
extern void ${s3}(void* p, int n);
extern void ${s4}(void* p);
extern void ${s5}(void* p, u32* a, u32* b);
extern void ${s6}(void* p, s32 n);
extern void ${s7}(void* p, s32* index);
extern void ${s8}(void* p, s32 n);
}

extern "C" Eq275F48Self* ${name}(Eq275F48Self* self, s32 arg) {
    self->f0 = ${s1};
    self->f0 = ${s2};
    ${s3}(&self->f8, 0x20);
    ${s4}(&self->f24);
    u32 a;
    u32 b;
    ${s5}(&self->f30, &a, &b);
    self->f44 = 0;
    self->f40 = arg;
    s32 cap = self->fC;
    if (arg > cap) {
        ${s6}(&self->f8, arg);
        s32 index = cap;
        while (index < arg) {
            ${s7}(&self->f14, &index);
            index++;
        }
    }
    ${s8}(&self->f24, arg);
    return self;
}
