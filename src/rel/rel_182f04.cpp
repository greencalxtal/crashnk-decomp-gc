// REL unit .text 0x182F04-0x183568: scene child-slot claim (fn_1_182F04),
// class-gated walk (fn_1_183270), fetch of a child through the class probe
// and vtable slot +0x88 (fn_1_183430).
//
// Refcounts: word +4 of a refcounted object; the object is freed when the low
// 23 bits reach zero after a decrement (fn_800590E4). Lists: +0x8 count, +0x10
// element array. Bit sets: +0x8 word count, +0x10 words, +0x14 bit count.
// Raw field access keeps the retail offsets visible.

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef unsigned long long u64;

template <class T>
static inline T& F(void* p, u32 off) {
    return *(T*)((char*)p + off);
}

extern "C" {
void fn_800FA0E8(void* rec, s32 n);
void fn_8005BAB8(void* list, s32 newCount);
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void* fn_1_17D50C(void* x);
void fn_800A66FC(void* p);
int fn_8005A5AC(void* obj, void* meta);
void* fn_8001E860(void* self, const char* name);
void fn_80055FB0(void** out, void* arg, void* x);
void fn_8012DD04(void* a, void* b);
void fn_80112E94(void* a, void* b);
int fn_8003D81C(const char* a, const char* b);
extern void* lbl_802329D0;
extern void* lbl_80240A60;
extern void* lbl_802420A0;
extern void* lbl_802408D8;
extern char lbl_1_data_1FF9C[];
void fn_1_183430(void** out, void* self);
}

// Object refcount: +4, freed when the low 23 bits reach zero.
static void addref(void* p) {
    if (p) {
        F<u32>(p, 4)++;
    }
}

static void release(void* p) {
    if (p) {
        u32& refs = F<u32>(p, 4);
        refs--;
        if ((refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Vtable call: slot at byte offset `off` (retail 0x88, 0x8C, 0x90).
static void vcall(void* self, u32 off, void* a) {
    void** vt = F<void**>(self, 0);
    ((void (*)(void*, void*))vt[off >> 2])(self, a);
}

static void* item(void* list, s32 k) {
    return F<void**>(list, 0x10)[k];
}

// Replace element i of a list: release the old one, store only inside the
// count (the store is skipped when the list is empty, as in retail).
static void store_slot(void* list, s32 i, void* val) {
    release(item(list, i));
    if (F<s32>(list, 8) != 0 && i >= 0 && i < F<s32>(list, 8)) {
        F<void**>(list, 0x10)[i] = val;
    }
}

static void bit_set(void* v, s32 i) {
    u32 mask = 1u << (i & 31);
    if (F<s32>(v, 8) != 0 && (i >> 5) < F<s32>(v, 8)) {
        F<u32*>(v, 0x10)[i >> 5] |= mask;
    }
}

static void bit_clear(void* v, s32 i) {
    u32 mask = 1u << (i & 31);
    if (F<s32>(v, 8) != 0 && (i >> 5) < F<s32>(v, 8)) {
        F<u32*>(v, 0x10)[i >> 5] &= ~mask;
    }
}

// Scene fields used here: +0x1C list, +0x20 list, +0x24 name, +0x28 slot,
// +0x2C bit set, +0x30 list.
extern "C" s32 fn_1_182F04(void* self) {
    void* a = F<void*>(self, 0x2C);
    s32 i = 0;
    while (i < F<s32>(a, 0x14) && (F<u32*>(a, 0x10)[i >> 5] & (1u << (i & 31))) != 0) {
        i++;
    }

    if (i == F<s32>(a, 0x14)) {
        fn_800FA0E8(a, i + 1);
        fn_8005BAB8(F<void*>(self, 0x20), i + 1);
        fn_8005BAB8(F<void*>(self, 0x30), i + 1);
        void* t1 = 0;
        fn_1_183430(&t1, self);
        void* t2 = t1;
        addref(t2);
        release(t1);
        addref(t2);
        store_slot(F<void*>(self, 0x20), i, t2);

        void* t4 = fn_1_17D50C(fn_8005A8B4(self));
        fn_800A66FC((char*)t4 + 8);
        addref(t4);
        store_slot(F<void*>(self, 0x30), i, t4);
        release(t4);
        release(t2);
    } else {
        void* l30 = F<void*>(self, 0x30);
        if (F<s32>(l30, 8) <= i) {
            fn_8005BAB8(l30, i + 1);
            void* t = fn_1_17D50C(fn_8005A8B4(self));
            fn_800A66FC((char*)t + 8);
            addref(t);
            store_slot(F<void*>(self, 0x30), i, t);
            release(t);
        }
    }

    F<s32>(self, 0x28) = i;
    vcall(self, 0x90, item(F<void*>(self, 0x20), i));
    bit_set(F<void*>(self, 0x2C), i);
    return i;
}

extern "C" void fn_1_183270(void* self, void* arg) {
    void* t = 0;
    if (arg != 0 && (fn_8005A5AC(arg, lbl_802408D8) & 0xFF) != 0) {
        t = arg;
    }
    addref(t);
    if (t != 0) {
        if (fn_8003D81C(F<const char*>(self, 0x24), lbl_1_data_1FF9C) == 0) {
            void* r30 = t;
            if (r30 != 0 && (fn_8005A5AC(r30, lbl_802420A0) & 0xFF) == 0) {
                r30 = 0;
            }
            void* t8 = r30;
            addref(t8);
            s32 k = 0;
            while (k < (F<void*>(self, 0x1C) ? F<s32>(F<void*>(self, 0x1C), 8) : 0)) {
                fn_8012DD04(t8, item(F<void*>(self, 0x1C), k));
                k++;
            }
            release(t8);
        } else {
            s32 k = 0;
            while (k < (F<void*>(self, 0x1C) ? F<s32>(F<void*>(self, 0x1C), 8) : 0)) {
                fn_80112E94(t, item(F<void*>(self, 0x1C), k));
                k++;
            }
        }
    }
    release(t);
}

extern "C" void fn_1_183430(void** out, void* self) {
    void* obj = fn_8001E860(lbl_802329D0, F<const char*>(self, 0x24));
    void* t = 0;
    fn_80055FB0(&t, obj, fn_8005A8B4(self));
    void* r = t;
    if (r != 0 && (fn_8005A5AC(r, lbl_80240A60) & 0xFF) == 0) {
        r = 0;
    }
    addref(r);
    release(t);
    vcall(self, 0x88, r);
    *out = r;
    addref(*out);
    release(r);
}
