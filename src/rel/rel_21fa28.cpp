// REL unit .text 0x21FA28..0x22031C: build nine pooled objects
// (fn_8005A8B4(arg0) result fed to each creator), configure them
// through slots +0x74/+0x78, clear the arg0+0x5C list, wrap each in
// fn_800872DC(&out, ctx, &copy) and append, append arg0+0x58 itself,
// then release all nine in reverse order.

typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_8011D09C(void* arg0);
s32 fn_800877DC(void* arg0);
void* fn_8005A8B4(void* arg0);
void* fn_80089144(void* arg);
void* fn_80089F80(void* arg);
void* fn_800924F0(void* arg);
void* fn_8009ACD8(void* arg);
void* fn_80086BA8(void* arg);
void* fn_80086804(void* arg);
void* fn_8008BA80(void* arg);
void* fn_8008C8E0(void* arg);
void* fn_8008CC54(void* arg);
void fn_800872DC(void** out, s32 ctx, void** holder);
void fn_8005B9F8(void* list, void* item);
void fn_800590E4(void* p);
}

static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refs--;
        if ((o->refs & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void addOne(RefObj* listObj, RefObj* obj, s32 ctx) {
    RefObj* copy = obj;
    if (copy != 0) {
        copy->refs++;
    }
    RefObj* wrapped = 0;
    fn_800872DC((void**)&wrapped, ctx, (void**)&copy);
    fn_8005B9F8(listObj, wrapped);
    releaseRef(wrapped);
    releaseRef(copy);
}

extern "C" void fn_1_21FA28(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_8011D09C(arg0_);
    s32 ctx = fn_800877DC(arg0_);
    RefObj* o0 = (RefObj*)fn_80089144(fn_8005A8B4(arg0_));
    RefObj* o1 = (RefObj*)fn_80089F80(fn_8005A8B4(arg0_));
    RefObj* o2 = (RefObj*)fn_800924F0(fn_8005A8B4(arg0_));
    RefObj* o3 = (RefObj*)fn_8009ACD8(fn_8005A8B4(arg0_));
    RefObj* o4 = (RefObj*)fn_80086BA8(fn_8005A8B4(arg0_));
    RefObj* o5 = (RefObj*)fn_80086804(fn_8005A8B4(arg0_));
    RefObj* o6 = (RefObj*)fn_8008BA80(fn_8005A8B4(arg0_));
    RefObj* o7 = (RefObj*)fn_8008C8E0(fn_8005A8B4(arg0_));
    RefObj* o8 = (RefObj*)fn_8008CC54(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))o0->vt)[0x74 / 4](o0, 1);
    ((void (**)(void*, int))o0->vt)[0x78 / 4](o0, 1);
    ((void (**)(void*, int))o1->vt)[0x74 / 4](o1, 1);
    ((void (**)(void*, int))o2->vt)[0x74 / 4](o2, 0);
    ((void (**)(void*, int))o3->vt)[0x74 / 4](o3, 1);
    ((void (**)(void*, int))o4->vt)[0x74 / 4](o4, 1);
    ((void (**)(void*, int))o5->vt)[0x74 / 4](o5, 4);
    ((void (**)(void*, int))o6->vt)[0x78 / 4](o6, 0);
    ((void (**)(void*, int))o7->vt)[0x74 / 4](o7, 1);
    ((void (**)(void*, int))o8->vt)[0x74 / 4](o8, 0);
    f32 vec[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    void* obj58 = *(void**)(arg0 + 0x58);
    ((void (**)(void*, f32*))*(void**)obj58)[0x74 / 4](obj58, vec);
    char* list = *(char**)(arg0 + 0x5C);
    s32 count = *(s32*)(list + 8);
    void** items = *(void***)(list + 0x10);
    for (s32 i = 0; i < count; i++) {
        releaseRef((RefObj*)items[i]);
    }
    s32 n = *(s32*)(list + 8);
    s32 off = 0;
    s32 ctr = n;
    if (n > 0) {
        do {
            items[off / 4] = 0;
            off += 4;
            ctr--;
        } while (ctr != 0);
    }
    *(s32*)(list + 8) = 0;
    void* listObj = *(void**)(arg0 + 0x5C);
    addOne((RefObj*)listObj, o0, ctx);
    addOne((RefObj*)listObj, o1, ctx);
    addOne((RefObj*)listObj, o2, ctx);
    addOne((RefObj*)listObj, o3, ctx);
    addOne((RefObj*)listObj, o4, ctx);
    addOne((RefObj*)listObj, o5, ctx);
    addOne((RefObj*)listObj, o6, ctx);
    addOne((RefObj*)listObj, o7, ctx);
    addOne((RefObj*)listObj, o8, ctx);
    fn_8005B9F8(listObj, obj58);
    releaseRef(o8);
    releaseRef(o7);
    releaseRef(o6);
    releaseRef(o5);
    releaseRef(o4);
    releaseRef(o3);
    releaseRef(o2);
    releaseRef(o1);
    releaseRef(o0);
}
