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

extern "C" void fn_1_1E10A8(void* self);

extern "C" void fn_1_1E11D8(void* self, void* x);

extern "C" void fn_1_1E1650(void* c, s32 i, s32 j) {
    s32 n = countOf(c);
    if (n == 0 || i < 0 || i >= n || j < 0 || j >= n) return;
    void** d = dataOf(c);
    void* t = d[i];
    d[i] = d[j];
    d[j] = t;
}

extern "C" void fn_1_1E0F98(void* self);
