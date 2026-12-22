// REL unit .text 0x1D6858..0x1D714C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame scene update. Validates the two objects against their meta objects
// (arg1 against the scene meta, arg0 against the render meta), rebuilds a
// 4x4 matrix from the current node of the object graph, stores it in the
// per-frame ring (10 slots, indexed by a counter that resets when the 64-bit
// stamp returned by vtable +0x5C changes), then walks the arg1 child array:
// it clears +0x50 flags, registers every child array in the global list at
// bss+0x690 (refcounted assignment), emits the retired entries through
// fn_80136080 and finally dispatches the remaining children by meta type.
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed int s32;

extern "C" {
u8 fn_8005A5AC(void* object, void* meta);
void* fn_1_1DA200();
void fn_1_1D9718(void* a);
void fn_800A6E3C(void* dst, void* src);
void fn_800A82D4(void* dst, void* a, void* b);
void fn_800A6EFC(void* a, void* b);
u8 fn_800A69EC(void* a, void* b);
void fn_1_1D8038(int index);
int fn_1_1D73FC(void* a, void* b);
int fn_1_1D75B0(void* a, void* b, int index);
s32 fn_1_1D8044();
void fn_1_1D6508(void* a);
void fn_1_1D714C(void* a, void* b);
void fn_1_1D72A4(void* a, void* b);
void* fn_8005C2D4(void* a);
void fn_800590E4(void* a);
void fn_8005BE88(void* a, void* b);
void fn_80136080(void* a, void* b);
void fn_8005BBB0(void* list, s32 a, s32 b);

extern void* lbl_1_bss_53290;
extern void* lbl_1_bss_53260;
extern void* lbl_1_bss_531D0;
extern void* lbl_1_bss_531CC;
extern void* lbl_80239590;
extern void* lbl_8023F728;
extern void* lbl_80240A60;
extern void* lbl_1_bss_730;
extern char lbl_802399F0;
extern char lbl_1_bss_53298[];
extern u8 lbl_1_data_2808C;
extern s32 lbl_1_data_28090;
}

// A child array holder: count at +8, pointer array at +0x10.
struct Array {
    u8 pad00[8];
    s32 count;    // +0x08
    u8 pad0C[4];
    void** items; // +0x10
};

// The big global scene state at lbl_1_bss_53298 (only the used fields).
struct SceneState {
    u8 pad0000[0x380];
    void* field380;            // +0x380
    s32 count;                 // +0x384
    s32 indices[10];           // +0x388
    u8 matrices[10][0x40];     // +0x3B0
    u8 pad630[4];
    s32 field634;              // +0x634
    u8 pad638[8];
    s32 counter;               // +0x640
    u8 pad644[4];
    u64 stamp;                 // +0x648
    u8 flag650;                // +0x650
    u8 pad651[0x3F];
    void* field690;            // +0x690
    u8 pad694[0xC];
    void* field6A0;            // +0x6A0
    u8 pad6A4[8];
    s32 field6AC;              // +0x6AC
};

struct ObjectVt {
    u8 pad00[0x5C];
    u64 (*stamp)(void* self);  // +0x5C
};

struct Object {
    ObjectVt* vt;  // +0x00
};

// Refcounted handle header.
struct RefCounted {
    u8 pad00[4];
    s32 count;  // +0x04
};

static inline void copyRow(float* d, const float* s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

extern "C" s32 fn_1_1D6858(void* arg0, void* arg1) {
    void* valid1;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_1_bss_53290) != 0) {
        valid1 = arg1;
    } else {
        valid1 = 0;
    }
    fn_1_1DA200();
    fn_1_1DA200();
    SceneState* state = (SceneState*)lbl_1_bss_53298;
    state->field380 = valid1;
    fn_1_1D9718(valid1);

    void* valid0;
    if (arg0 != 0 && fn_8005A5AC(arg0, lbl_8023F728) != 0) {
        valid0 = arg0;
    } else {
        valid0 = 0;
    }
    void* holder = *(void**)((char*)valid0 + 0x34);
    void* arr16 = *(void**)((char*)holder + 0x10);
    int slot = *(int*)((char*)lbl_80239590 + 8);
    void* arr44 = *(void**)((char*)holder + 0x44);
    void* arr16b = *(void**)((char*)arr16 + 0x10);
    int nodeIndex = *(int*)((char*)arr44 + slot * 4);
    void* node = *(void**)((char*)arr16b + nodeIndex * 4);
    int elemIndex = *(int*)((char*)node + 0x18);
    void* elem;
    if (elemIndex >= 0) {
        elem = *(void**)((char*)*(void**)((char*)node + 0x10) + elemIndex * 4);
    } else {
        int n = *(int*)((char*)node + 0x08);
        if (n != 0) {
            elem = *(void**)((char*)*(void**)((char*)node + 0x10) + (n - 1) * 4);
        } else {
            elem = *(void**)((char*)node + 0x14);
        }
    }

    float m60[16];
    float mE0[16];
    float v54[3];
    struct {
        u8 hdr[0xC];
        float m[16];
    } t08;
    float tA0[16];
    fn_800A6E3C(m60, (char*)elem + 0xC);
    fn_800A6E3C(mE0, m60);
    fn_800A82D4(&t08, mE0, mE0);
    fn_800A6EFC(mE0, v54);

    u64 stamp = ((Object*)arg0)->vt->stamp(arg0);
    if (state->stamp != stamp) {
        state->stamp = stamp;
        state->counter = 0;
    } else {
        int c = state->counter + 1;
        state->counter = c;
        if (c >= 10) {
            state->counter = 9;
        }
    }

    copyRow(&t08.m[0], &mE0[12]);
    copyRow(&t08.m[4], &mE0[8]);
    copyRow(&t08.m[8], &mE0[4]);
    copyRow(&t08.m[12], &mE0[0]);
    copyRow(&tA0[0], &mE0[0]);
    copyRow(&tA0[4], &mE0[4]);
    copyRow(&tA0[8], &mE0[8]);
    copyRow(&tA0[12], &mE0[12]);
    if (fn_800A69EC((char*)state + 0x3B0 + state->counter * 0x40, &lbl_802399F0) != 0) {
        fn_800A6E3C((char*)state + 0x3B0 + state->counter * 0x40, tA0);
    }

    if (lbl_1_data_28090 != -1) {
        fn_1_1D8038(lbl_1_data_28090);
    } else if (state->indices[state->counter] == -1) {
        fn_1_1D8038(fn_1_1D73FC(v54, arg1));
    } else {
        fn_1_1D8038(fn_1_1D75B0(v54, arg1, state->indices[state->counter]));
        if (fn_1_1D8044() == -1) {
            fn_1_1D8038(fn_1_1D73FC(v54, arg1));
        }
    }
    state->indices[state->counter] = fn_1_1D8044();

    for (int i = 0; i < state->count; i++) {
        void* obj = (*(Array**)((char*)valid1 + 0x1C))->items[i];
        if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_53260) != 0) {
        } else {
            obj = 0;
        }
        if (obj != 0) {
            *(u8*)((char*)obj + 0x50) = 0;
        }
    }

    if (fn_1_1D8044() != -1) {
        state->field634 = fn_1_1D8044();
    }
    if (fn_1_1D8044() != -1) {
        void* obj = (*(Array**)((char*)valid1 + 0x1C))->items[fn_1_1D8044()];
        if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_53260) != 0) {
        } else {
            obj = 0;
        }
        if (obj != 0 && *(s32*)((char*)obj + 0x20) == fn_1_1D8044()) {
            fn_1_1D6508(valid1);
            fn_1_1D714C(valid1, arg0);
            if (lbl_1_data_2808C == 0) {
                for (int i = 0; i < state->count; i++) {
                    void* child = (*(Array**)((char*)valid1 + 0x1C))->items[i];
                    if (child != 0 && fn_8005A5AC(child, lbl_1_bss_53260) != 0) {
                    } else {
                        child = 0;
                    }
                    fn_1_1DA200();
                    if (child != 0) {
                        fn_80136080(arg0, child);
                    }
                }
            } else {
                fn_80136080(arg0, obj);
            }
            for (int i = 0; i < *(s32*)((char*)state->field6A0 + 8); i++) {
                fn_1_1DA200();
                fn_80136080(arg0, ((Array*)state->field6A0)->items[i]);
            }
        } else {
            goto block43;
        }
    } else {
    block43:
        fn_1_1DA200();
        if (state->field690 == 0) {
            void* current;
            if (state->field6AC == 1) {
                current = *(void**)((char*)lbl_1_bss_730 + 0x60);
            } else {
                current = 0;
            }
            void* spC = 0;
            void* sp10 = 0;
            int haveC = 0;
            int have10 = 0;
            void* value;
            if ((s32)fn_1_1DA200() == 1) {
                sp10 = fn_8005C2D4(current);
                value = sp10;
                have10 = 1;
            } else {
                spC = fn_8005C2D4(0);
                value = spC;
                haveC = 1;
            }
            if (value != 0) {
                ((RefCounted*)value)->count++;
            }
            if (state->field690 != 0) {
                RefCounted* old = (RefCounted*)state->field690;
                old->count--;
                if ((old->count & 0x7FFFFF) == 0) {
                    fn_800590E4(old);
                }
            }
            state->field690 = value;
            if (haveC && spC != 0) {
                RefCounted* r = (RefCounted*)spC;
                r->count--;
                if ((r->count & 0x7FFFFF) == 0) {
                    fn_800590E4(r);
                }
            }
            if (have10 && sp10 != 0) {
                RefCounted* r = (RefCounted*)sp10;
                r->count--;
                if ((r->count & 0x7FFFFF) == 0) {
                    fn_800590E4(r);
                }
            }
        }

        s32 saved = *(s32*)((char*)state->field690 + 8);
        for (int i = 0; i < state->count; i++) {
            void* obj = (*(Array**)((char*)valid1 + 0x1C))->items[i];
            if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_53260) != 0) {
            } else {
                obj = 0;
            }
            fn_1_1DA200();
            if (obj != 0) {
                fn_1_1DA200();
                int index = *(s32*)((char*)obj + 0x34) + (*(s32*)((char*)obj + 0x30) + *(s32*)((char*)obj + 0x2C));
                for (;;) {
                    Array* list = *(Array**)((char*)obj + 0x1C);
                    int limit = list != 0 ? list->count : 0;
                    if (index >= limit) {
                        break;
                    }
                    fn_8005BE88(state->field690, list->items[index]);
                    index++;
                }
            }
        }

        fn_1_1D714C(valid1, arg0);
        void* obj = (*(Array**)((char*)valid1 + 0x1C))->items[state->field634];
        if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_53260) != 0) {
        } else {
            obj = 0;
        }
        if (obj != 0) {
            fn_80136080(arg0, obj);
        }
        Array* list690 = (Array*)state->field690;
        for (int i = saved; i < list690->count; i++) {
            fn_1_1DA200();
            void* entry = list690->items[i];
            if (entry != 0 && fn_8005A5AC(entry, lbl_80240A60) != 0) {
            } else {
                entry = 0;
            }
            fn_80136080(arg0, entry);
        }
        if (list690->count > saved) {
            fn_8005BBB0(list690, saved, list690->count - saved);
        }
    }

    if (state->flag650 != 0) {
        Array* list = *(Array**)((char*)valid1 + 0x1C);
        for (int i = state->count; i < list->count; i++) {
            void* obj = list->items[i];
            if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_53260) != 0) {
            } else {
                obj = 0;
            }
            if (obj == 0) {
                void* obj2 = list->items[i];
                if (obj2 != 0 && fn_8005A5AC(obj2, lbl_1_bss_531D0) != 0) {
                } else {
                    obj2 = 0;
                }
                if (obj2 == 0) {
                    void* obj3 = list->items[i];
                    if (obj3 != 0 && fn_8005A5AC(obj3, lbl_1_bss_531CC) != 0) {
                    } else {
                        obj3 = 0;
                    }
                    if (obj3 == 0) {
                        fn_80136080(arg0, list->items[i]);
                    }
                }
            } else {
                fn_1_1DA200();
            }
        }
    }

    fn_1_1D72A4(valid1, arg0);
    return 0;
}
