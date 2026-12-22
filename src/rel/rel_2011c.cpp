// REL unit .text 0x2011C..0x20440: the "<track>-anim-cam" animated camera
// (0x10 bytes, owned by the camera manager of rel_132c8 at +0x244): constructor,
// destructor, lookup of the track's animation and its transform node, start,
// and read of the node's matrix.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

struct Matrix {
    float m[4][4];
};

struct Shape;

struct RefNode {
    void* vtable; // 0x00
    u32 refs;     // 0x04, count in the low 23 bits
};

struct Game {
    u8 pad0[0x17C];
    s32 track; // 0x17C
};

struct Global730 {
    u8 pad0[0x60];
    void* unk60;
};

struct Global80242144 {
    u8 pad0[8];
    s32 matrixOffset;
};

extern "C" {
extern Game* lbl_1_bss_28B0;
extern void* lbl_1_bss_2B3D4; // animation manager
extern Global730* lbl_1_bss_730;
extern void* lbl_802408D8;
extern Global80242144* lbl_80242144;
extern char lbl_1_data_2698[]; // "%s-anim-cam"

void fn_80006E00(void* ptr);
void fn_800590E4(RefNode* node);
u8 fn_8005A5AC(Shape* s, void* type);
void fn_800A6E3C(Matrix* dst, const Matrix* src);
void fn_80112E94(Shape* s, RefNode* node);
RefNode* fn_80130544(void* x);
void fn_1_6BF4C(void* anim, s32 a);
void fn_1_6C3D0(void* anim, s32 a);
Shape* fn_1_6C3DC(void* anim, s32 sub);
s32 fn_1_AAAC0(void* mgr, const char* name);
void* fn_1_AAB3C(void* mgr, s32 id);
void fn_1_AABDC(void* mgr, s32 id, s32 a, s32 b, s32 c);
const char* fn_1_AE5EC(s32 track);
void fn_1_13A2DC(char* dst, u32 size, const char* fmt, ...);
}

// The inline accessors are what makes GC/2.7 fold the global's load in
// fn_1_20350.
struct AnimMgr {
    void Play(s32 id, s32 a, s32 b, s32 c) { fn_1_AABDC(this, id, a, b, c); }
    void* Get(s32 id) { return fn_1_AAB3C(this, id); }
};

static inline AnimMgr* GetAnimMgr() { return (AnimMgr*)lbl_1_bss_2B3D4; }

struct RefPtr {
    RefNode* ptr;
    ~RefPtr() { Release(); }
    void Release() {
        RefNode* p = ptr;
        if (p != 0) {
            p->refs--;
            if ((p->refs & 0x7FFFFF) == 0) {
                fn_800590E4(p);
            }
        }
    }
    void Init(RefNode* p) { ptr = p; if (ptr != 0) ptr->refs++; }
    void Reset() { Release(); ptr = 0; }
    void Create(void* x) { Release(); ptr = fn_80130544(x); }
};

struct AnimCam {
    void* pool;  // 0x0
    void* anim;  // 0x4
    s32 id;      // 0x8, -1 when the track has no animated camera
    RefPtr node; // 0xC
};

static inline Shape* CastShape(Shape* s) {
    if (s != 0 && fn_8005A5AC(s, lbl_802408D8)) {
        return s;
    }
    return 0;
}

extern "C" void fn_1_2022C(AnimCam* self);

extern "C" AnimCam* fn_1_2011C(AnimCam* self, void* pool) {
    self->pool = pool;
    self->anim = 0;
    self->id = -1;
    self->node.Init(0);
    fn_1_2022C(self);
    return self;
}

extern "C" AnimCam* fn_1_20180(AnimCam* self, s16 flags) {
    if (self != 0) {
        self->node.Reset();
        self->node.~RefPtr();
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_2022C(AnimCam* self) {
    char name[256];
    void* mgr = lbl_1_bss_2B3D4;
    fn_1_13A2DC(name, 256, lbl_1_data_2698, fn_1_AE5EC(lbl_1_bss_28B0->track));
    self->id = fn_1_AAAC0(mgr, name);
    if (self->id != -1) {
        self->anim = fn_1_AAB3C(mgr, self->id);
        if (self->anim == 0) {
            self->id = -1;
            return;
        }
        Shape* shape = CastShape(fn_1_6C3DC(self->anim, 0));
        void* pool = lbl_1_bss_730->unk60;
        self->node.Create(pool);
        fn_80112E94(shape, self->node.ptr);
    }
}

extern "C" u8 fn_1_20350(AnimCam* self) {
    if (self->id == -1) {
        return 0;
    }
    AnimMgr* mgr = GetAnimMgr();
    mgr->Play(self->id, 0, 0, -1);
    void* anim = mgr->Get(self->id);
    fn_1_6C3D0(anim, 2);
    fn_1_6BF4C(anim, 0);
    return 1;
}

extern "C" void fn_1_203D8(AnimCam* self, Matrix* out) {
    if (self->node.ptr != 0) {
        Matrix m2;
        Matrix m1;
        fn_800A6E3C(&m1, (Matrix*)((u8*)self->node.ptr + lbl_80242144->matrixOffset));
        fn_800A6E3C(&m2, &m1);
        fn_800A6E3C(out, &m2);
    }
}
