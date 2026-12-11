// REL unit .text 0x1AF214..0x1AF370 (inside auto/tu_1af214): releases every
// entry of an array of intrusive-pointer handles, then the array itself.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// self->0 is Elem*[]; for i = count-1 .. 0 each Elem releases its +8, +4 and +0
// handles and clears them. A handle with count > 0 just decrements; otherwise
// it calls virtual slot 8(handle, -1) and fn_1_1B8E20(handle). Finally the
// array is released through fn_1_1B8E20 and self->0 cleared.

typedef unsigned int u32;

struct Ref {
    void** vt;  // 0x0
    int count;  // 0x4
};

struct Elem {
    Ref* f0;  // 0x0
    Ref* f4;  // 0x4
    Ref* f8;  // 0x8
};

struct Holder {
    Elem** array;  // 0x0
};

extern "C" void fn_1_1B8E20(void* p);

static void release(Ref* r) {
    if (r->count <= 0) {
        ((void (*)(Ref*, int))r->vt[2])(r, -1);
        fn_1_1B8E20(r);
    } else {
        r->count--;
    }
}

extern "C" void fn_1_1AF214(Holder* self, int count) {
    if (self->array == 0)
        return;
    for (int i = count - 1; i >= 0; i--) {
        Elem* e = self->array[i];
        if (e == 0)
            continue;
        if (e->f8) {
            release(e->f8);
            e->f8 = 0;
        }
        if (e->f4) {
            release(e->f4);
            e->f4 = 0;
        }
        if (e->f0) {
            release(e->f0);
            e->f0 = 0;
        }
    }
    fn_1_1B8E20(self->array);
    self->array = 0;
}
