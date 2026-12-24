// Engine unit .text 0x8014A2CC..0x8014A7E4: flag latch, table loader, transform setters, event handler and list push.
#include "ig/ig_twins.h"

extern "C" igU8 lbl_80242760;
extern "C" igU8 lbl_80242761;
extern "C" void* lbl_80242768;
extern "C" void* lbl_80242770;
extern "C" char lbl_802200D8[];
extern "C" igF32 lbl_801E7FC8;
extern "C" igF32 lbl_801E7FCC;
extern "C" igU32 lbl_80242788;
extern "C" igU32 lbl_8024277C;
extern "C" igU32 lbl_80242780;
extern "C" igU32 lbl_80242784;
extern "C" igU32 lbl_8024278C;
extern "C" igU32 lbl_802427A0;
extern "C" igF32 lbl_801E7FD0;
extern "C" igF32 lbl_801E7FD4;

extern "C" void fn_80058A54(void* self);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_8011442C(void* a);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_800282F4(void* self, igS32 a, igS32 size);
extern "C" igU32 fn_80054328(void* a, void* b, void* c, igS32 n);
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A6EE0(void* m, const igF32* t);
extern "C" void fn_800A786C(void* out, igF32 a, igF32 b, igF32 c, igF32 d, igF32 e, igF32 f);
extern "C" void fn_800A82D4(void* out, void* a, void* b);
extern "C" void fn_800AD8E4(igF32* dst, const igF32* a, const igF32* m);
extern "C" void fn_8014A7E4(void* a, void* b);
extern "C" void fn_8014A8BC(void* self, void* obj);
extern "C" void fn_8014B1AC(void* self, const igF32* v);
extern "C" void fn_8014B264(void* self, void* value);
extern "C" void fn_8014F1B4(void* self, void* arg);

struct EventMsg {
    igS32 kind;
    igS32 zero;
    igU32 payload;
};

/* Event as passed by the callers: kind at +0, id at +8. */
struct EventIn {
    igS32 kind;
    igU8 _04[4];
    igU32 id;
};

static void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

extern "C" void fn_8014A2CC() {
    if (lbl_80242761 == 0) {
        lbl_80242761 = 1;
        lbl_80242760 = 0;
    }
    if (lbl_80242760 != 0)
        return;
    lbl_80242760 = 1;
}

extern "C" void* fn_8014A310() {
    igU8* tbl = (igU8*)lbl_802200D8;
    if (lbl_80242768 == 0)
        lbl_80242768 = (void*)fn_80054328(tbl + 0xa4, tbl + 0x74, tbl + 0x8c, 6);
    return lbl_80242768;
}

extern "C" igS32 fn_8014A36C(void* unusedA, void* unusedB, void* arg) {
    if (lbl_80242770 != 0)
        fn_8014A7E4(lbl_80242770, arg);
    return 0;
}

extern "C" void fn_8014A3A8(void* self, igU32 flag) {
    igU8* s = (igU8*)self;
    fn_80058A54(self);
    if ((igU8)flag != 0) {
        fn_800A66FC(s + 0x20);
        igF32 v[3] = {lbl_801E7FC8, lbl_801E7FC8, lbl_801E7FCC};
        fn_800A6EE0(s + 0x20, v);
        EventMsg msg = {2, 0, lbl_80242788};
        fn_8014F1B4(self, &msg);
    }
}

extern "C" void fn_8014A444(void* self, const EventIn* ev) {
    igU8* s = (igU8*)self;
    if (ev->id == lbl_8024277C || ev->kind == 0) {
        igU8* m = *(igU8**)(s + 0x8);
        fn_800A786C(m + 0x60, lbl_801E7FD0, *(igF32*)(m + 0x0c), *(igF32*)(m + 0x10),
                    lbl_801E7FD0, lbl_801E7FD0, lbl_801E7FD4);
        EventMsg msg = {2, (igS32)self, lbl_8024278C};
        fn_8014F1B4(m, &msg);
    }
}

extern "C" void fn_8014A4EC(void* self) {
    igU8* s = (igU8*)self;
    fn_80058A54(self);
    igU8* ret = (igU8*)fn_8011442C(fn_8005A8B4(self));
    fn_8005B9F8(*(void**)(ret + 0x0c), *(void**)(s + 0x14));
    igU8* list = *(igU8**)(ret + 0x10);
    igS32 count = *(igS32*)(list + 0x8);
    if (count >= *(igS32*)(list + 0xc))
        fn_800282F4(list, count + 1, 4);
    else
        *(igS32*)(list + 0x8) = count + 1;
    igU32* data = *(igU32**)(list + 0x10);
    data[count] = 2;
    if (ret)
        ((igObject*)ret)->addRef();
    igU8* comp = *(igU8**)(s + 0x10);
    releaseRef(*(void**)(comp + 0x28));
    *(void**)(comp + 0x28) = ret;
    *(igU32*)(comp + 0x2c) = 0;
    *(igU32*)(comp + 0x2c) |= 4;
    *(void**)(comp + 0x30) = (void*)fn_8014A36C;
    releaseRef(ret);
}

extern "C" void fn_8014A61C(void* self, const EventIn* ev) {
    igU8* s = (igU8*)self;
    igU8* m = *(igU8**)(s + 0x8);
    if (ev->id == lbl_80242780) {
        igF32 v[3] = {*(igF32*)(m + 0x14), *(igF32*)(m + 0x18), lbl_801E7FD0};
        fn_800AD8E4(v, v, (igF32*)(s + 0x24));
        fn_8014B1AC(*(void**)(s + 0x0c), v);
        fn_8014A8BC(self, m);
        return;
    }
    if (ev->id == lbl_8024278C) {
        igU32 tmp[4];
        fn_800A82D4(tmp, s + 0x24, m + 0x60);
    } else if (ev->id == lbl_80242784) {
        void* nv = *(void**)(m + 0xac);
        if (*(void**)(m + 0xa8) != nv)
            fn_8014B264(m, nv);
        if (m[0x1c]) {
            if (nv)
                ((igObject*)nv)->addRef();
            releaseRef(*(void**)(m + 0xb0));
            *(void**)(m + 0xb0) = nv;
        } else {
            releaseRef(*(void**)(m + 0xb0));
            *(void**)(m + 0xb0) = 0;
        }
        EventMsg msg = {2, 0, lbl_802427A0};
        fn_8014F1B4(m, &msg);
    } else if (ev->kind == 0) {
        igU32 tmp[4];
        fn_800A82D4(tmp, s + 0x24, m + 0x60);
    }
}
