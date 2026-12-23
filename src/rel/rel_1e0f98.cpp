// REL unit .text 0x1E0F98..0x1E16A4: scene-object attach/detach and list clears
// (fn_1_1E0F98, fn_1_1E10A8, fn_1_1E11D8, fn_1_1E1650).
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define VFN(o, off) (((void**)(*(void**)(o)))[(off) / 4])

extern "C" {
extern const f32 lbl_1_rodata_17340;
extern void* lbl_8023EBE8;
extern void* lbl_80239380;
extern void* lbl_802408D8;
u8 fn_8005A5AC(void* p, void* meta);
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void* fn_800F5AD0(void* pool);
void fn_8005B9F8(void* list, void* value);
void* fn_1_1DFB34(void* p);
void* fn_1_E9438(void);
void* fn_1_182428(void);
void* fn_1_E9364(void);
void* fn_1_E9400(void* p);
u32 fn_1_E9374(void* p);
void* fn_1_E9428(void* a, s32 i);
void* fn_1_E9350(void* a, s32 i);
void* fn_1_E9300(void* obj);
s32 fn_1_E91FC(void* o);
void* fn_1_E92EC(void* o, s32 i);
void* fn_1_E91AC(void* obj);
u32 fn_1_E9190(void* a);
u32 fn_1_E9188(void* a);
void* fn_1_E9180(void* a);
void fn_1_1E172C(void* self, s32 idx);
void* fn_1_1E1724(void* self);
void* fn_1_1E16C4(void* object);
void fn_1_1E16A4(void* list, void* value);
void* fn_1_1E171C(void* o);
void* fn_1_1E1714(void* c);
void fn_1_1E1650(void* c, s32 i, s32 j);
}

static inline void* fieldAt(void* o, s32 off) { return *(void**)((u8*)o + off); }
static inline void** dataOf(void* o) { return *(void***)((u8*)o + 0x10); }
static inline s32 countOf(void* o) { return *(s32*)((u8*)o + 8); }

// refcount at +4; the object is destroyed when its low 23 bits wrap to zero
static inline void igRelease(void* p) {
    if (p) {
        u32* rc = (u32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}
static inline void igAddRef(void* p) {
    if (p) ++*(u32*)((u8*)p + 4);
}
// returns p when p is non-null and an instance of meta, else null
static inline void* keepIf(void* p, void* meta) {
    return (p != 0 && (fn_8005A5AC(p, meta) & 0xFF) != 0) ? p : 0;
}

static void listClear(void* list) {
    s32 n = countOf(list);
    void** d = dataOf(list);
    for (s32 i = 0; i < n; i++) igRelease(d[i]);
    for (s32 i = 0; i < n; i++) d[i] = 0;
    *(s32*)((u8*)list + 8) = 0;
}

// Swap entry j with entry 0 of container c (inline in retail 1E11D8).
static inline void swapWithFirst(void* c, s32 j) {
    s32 cc = countOf(c);
    if (j >= 0 && j < cc && cc > 0) {
        void** d = dataOf(c);
        void* t = d[j];
        d[j] = d[0];
        d[0] = t;
    }
}

extern "C" void fn_1_1E10A8(void* self) {
    listClear(fieldAt(self, 0x2C));
    listClear(fieldAt(self, 0x30));
    *(u8*)((u8*)self + 0x34) = 0;
}

extern "C" void fn_1_1E11D8(void* self, void* x) {
    void* a = keepIf(x, lbl_8023EBE8);
    if (a) {
        s32 flag = 0;
        s32 n = countOf(fieldAt(a, 0x20));
        for (s32 i = 0; i < n; i++) {
            void* it = keepIf(dataOf(fieldAt(a, 0x20))[i], lbl_80239380);
            if (it) {
                fn_8005B9F8(fieldAt(self, 0x2C), a);
                if (i != 0) swapWithFirst(fieldAt(a, 0x20), i);  // move to front
                flag = 1;
            }
        }
        if (flag) ((void (*)(void*, s32, s32))VFN(a, 0x64))(a, 0x40, 1);
    }

    if ((((u32 (*)(void*))VFN(x, 0x58))(x) & 0xFF) == 0) return;

    void* b = keepIf(x, lbl_802408D8);
    void* c2 = fieldAt(b, 0x1C);  // retail reads 0x1C even when b is null
    s32 n2 = c2 ? countOf(c2) : 0;
    for (s32 i = 0; i < n2; i++) {
        void* e = dataOf(fieldAt(b, 0x1C))[i];
        void* r21 = 0;
        if (e && (fn_8005A5AC(e, fn_1_E9438()) & 0xFF) != 0) r21 = e;
        if (r21) {
            u32 n4 = fn_1_E9374(fn_1_E9400((u8*)r21 + 0x20));
            s32 flag2 = 0;
            for (s32 j = 0; j < (s32)n4; j++) {
                void* t = fn_1_E9428(fieldAt(r21, 0x20), j);
                void* r19 = 0;
                if (t && (fn_8005A5AC(t, fn_1_182428()) & 0xFF) != 0) r19 = t;
                if (r19) {
                    fn_8005B9F8(fn_1_1E1724((u8*)self + 0x2C), r21);
                    if (j != 0) {
                        void* c = fn_1_1E171C(r21);
                        s32 cc = countOf(c);
                        if (j < cc && cc > 0) {
                            void** d = (void**)fn_1_1E1714(c);
                            void* tmp = d[j];
                            d[j] = d[0];
                            d[0] = tmp;
                        }
                    }
                    flag2 = 1;
                }
            }
            if (flag2) ((void (*)(void*, s32, s32))VFN(r21, 0x64))(r21, 0x40, 1);
        }

        if ((((u32 (*)(void*))VFN(e, 0x58))(e) & 0xFF) == 0) continue;

        void* r28 = 0;
        if (e && (fn_8005A5AC(e, fn_1_E9364()) & 0xFF) != 0) r28 = e;

        u32 n5 = 0;
        if (fn_1_E9188((u8*)r28 + 0x1C)) n5 = fn_1_E9374(fn_1_E9180((u8*)r28 + 0x1C));

        for (s32 k = 0; k < (s32)n5; k++) {
            void* r19b = fn_1_E9350(r28, k);
            void* r20 = fn_1_E9300(r19b);
            if (r20) {
                s32 flag3 = 0;
                s32 cnt = fn_1_E91FC(r20);
                for (s32 m = 0; m < cnt; m++) {
                    if (fn_1_1E16C4(fn_1_E92EC(r20, m))) {
                        fn_1_1E16A4(fn_1_1E1724((u8*)self + 0x2C), r20);
                        if (m != 0) fn_1_1E1650(fn_1_1E171C(r20), m, 0);
                        flag3 = 1;
                    }
                }
                if (flag3) ((void (*)(void*, s32, s32))VFN(r20, 0x64))(r20, 0x40, 1);
            }
            if ((((u32 (*)(void*))VFN(r19b, 0x58))(r19b) & 0xFF) != 0) {
                void* r22 = fn_1_E91AC(r19b);
                s32 cnt2 = (s32)fn_1_E9190(r22);
                for (s32 p = 0; p < cnt2; p++) fn_1_1E11D8(self, fn_1_E9350(r22, p));
            }
        }
    }
}

extern "C" void fn_1_1E1650(void* c, s32 i, s32 j) {
    s32 n = countOf(c);
    if (n == 0 || i < 0 || i >= n || j < 0 || j >= n) return;
    void** d = dataOf(c);
    void* t = d[i];
    d[i] = d[j];
    d[j] = t;
}

extern "C" void fn_1_1E0F98(void* self) {
    fn_1_1E11D8(self, self);
    void* n = fn_800F5AD0(fn_8005A8B4(self));
    f32 v[4] = {lbl_1_rodata_17340, lbl_1_rodata_17340, lbl_1_rodata_17340, lbl_1_rodata_17340};
    void* a = fieldAt(self, 0x20);
    ((void (*)(void*, f32*))VFN(a, 0x74))(a, v);
    fn_8005B9F8(fieldAt(n, 0x20), a);
    fn_8005B9F8(fieldAt(self, 0x2C), n);
    *(u8*)((u8*)self + 0x34) = 1;
    void* t = fn_1_1DFB34(fn_8005A8B4(self));
    fn_8005B9F8(fieldAt(self, 0x30), t);
    fn_1_1E172C(self, 0);
    igRelease(t);
    igRelease(n);
}
