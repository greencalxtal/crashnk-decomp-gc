//@ group: fn_1_276108
//@ reference: fn_1_276108
// 176 B, 2 copies. Container constructor: zero the three header words, fill a
// 12-byte temporary through ${s1}(&this->list, &n, &tmp), release tmp.c when it
// is set, ${s3}(this, count), then count times ${s4}(&this->list, &i) with the
// caller's own counter increment after each call.
#include "rel/twins.h"

extern "C" {
void ${s1}(void* list, int* out, void* tmp);
void ${s2}(void* p);
void ${s3}(void* self, int count);
void ${s4}(void* list, int* index);
}

struct Eq276108Tmp {
    void* a;
    void* b;
    void* c;
};

struct Eq276108 {
    void* f0;   // 0x00
    void* f4;   // 0x04
    void* f8;   // 0x08
    void* list; // 0x0C
};

extern "C" Eq276108* ${name}(Eq276108* self, int count) {
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    int i;
    int n;
    Eq276108Tmp tmp;
    tmp.a = 0;
    tmp.b = 0;
    tmp.c = 0;
    ${s1}(&self->list, &n, &tmp);
    if (tmp.c != 0) {
        ${s2}(tmp.c);
    }
    ${s3}(self, count);
    for (i = 0; i < count; i++) {
        ${s4}(&self->list, &i);
    }
    return self;
}
