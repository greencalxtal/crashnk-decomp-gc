// main_rel unit .text 0xB16A4-0xB3B4C: the remaining weapon spawners after
// rel_af964.cpp (thrown projectile, dropped object, two missiles).

#include "fake_tgmath.h"
#include "rel/twins.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

// field-by-field float load, as retail does (no integer copy)
static inline void Load(Vec4& v, const char* p) {
    v.x = AT(f32, p, 0);
    v.y = AT(f32, p, 4);
    v.z = AT(f32, p, 8);
    v.w = AT(f32, p, 12);
}

// retail rounds every product before the sum, so scale and add stay apart
static inline void Scale(Vec4& v, f32 k) {
    v.x *= k;
    v.y *= k;
    v.z *= k;
}

static inline void Add(Vec4& v, const Vec4& o) {
    v.x += o.x;
    v.y += o.y;
    v.z += o.z;
}

static inline void Sub(Vec4& v, const Vec4& o) {
    v.x -= o.x;
    v.y -= o.y;
    v.z -= o.z;
}

static inline f32 Dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// returns the length from before
static inline f32 Normalize(Vec4& v) {
    f32 len = sqrtf(v.z * v.z + (v.x * v.x + v.y * v.y));
    if (len != 0.0f)
        Scale(v, 1.0f / len);
    else
        len = 0.0f;
    return len;
}

// scratch for fn_1_AF8B0: the word at +0 and the four at +0x10
struct Frame {
    f32 f[8];
};

static inline void LoadFrame(Frame& out, const char* mtx) {
    out.f[0] = AT(f32, mtx, 0x40);
    out.f[4] = AT(f32, mtx, 0x50);
    out.f[5] = AT(f32, mtx, 0x54);
    out.f[6] = AT(f32, mtx, 0x58);
    out.f[7] = AT(f32, mtx, 0x5C);
}

struct Rotation {
    f32 scalar;    // 0x00
    f32 pad4[3];
    Vec4 vector;   // 0x10
};

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    char* object;           // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;
    u8 type;

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            char* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & AT(u32, object, 0x38)) ||
                filterType == AT(u8, object, 8)) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
extern char* lbl_1_bss_3ECE4;
extern char* lbl_1_bss_60E68;
extern char* lbl_1_bss_730;
extern char* lbl_1_bss_1E0A4;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_36990;
extern char lbl_1_bss_2C714;
extern f32 lbl_1_bss_2C710;

double cos(double x);
double sin(double x);
double fn_80082188(double x);   // acos

Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
void fn_1_2D6E8(void* a, void* b);
void* fn_1_136A10(void* a, s32 b);
u8 fn_1_232BAC(void* world, void* start, void* end, s32 a, s32 b);
void fn_1_37C78(void* phys, void* velocity);
u8 fn_1_5744C(void* self);
void fn_1_5AF9C(f32* out, f32* vector, Rotation* rotation);
void fn_1_8B920(void* phys, void* frame);
char* fn_1_AEE48(char* self, s32 mode);
s32 fn_1_B4CAC(void* self, Vec4* pos, Vec4* off, s32 mode);
void fn_1_B58F0(Vec4* out, void* self);
void fn_1_B6EBC(void* self, f32 v);
void fn_1_B6EC4(void* self, f32* dir);
void* fn_1_BC7E0(void* self, void* pool, void* pos, void* owner);
void fn_1_BD5E0(void* p, void* v);
void* fn_1_BDC5C(void* self, void* pool, void* pos, void* owner);
void fn_1_BE7E4(void* self, void* target);
void* fn_1_D7A2C(void* unused, Vec4* pos, Frame* frame, void* owner, s32 d);
void* fn_1_D7ACC(void* unused, Vec4* pos, Frame* frame, void* owner, s32 d);

void* fn_1_B16A4(char* self);
s32 fn_1_B1B74(char* self);
void* fn_1_B2074(char* self, Vec4* dir, s32 value, u8 flag);
void* fn_1_B2D50(char* self, Vec4* dir, s32 value);
}

#define PHYS(self) AT(char*, AT(char*, AT(char*, AT(char*, self, 4), 0x78), 0x2C), 0)
// the same body of a spawned object
#define OBJ_PHYS(obj) AT(char*, AT(char*, AT(char*, obj, 0x70), 0x2C), 0)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// 0xB16A4: a projectile thrown ahead with the target fn_1_AEE48 picks
void* fn_1_B16A4(char* self) {
    if (AT(u8, AT(char*, lbl_1_bss_1E0A4, 0x20), 0x18) == 0)
        return 0;
    char* cfg = lbl_1_bss_3ECE4;
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 pos = tmp;
    pos.w = 1.0f;

    char* phys = PHYS(self);
    Vec4 fwd; Load(fwd, phys + 0x10);
    Vec4 ahead = fwd;
    Scale(ahead, 0.5f);
    Vec4 shot; Load(shot, phys + 0x40);
    f32 dot = Dot(shot, fwd);
    Add(ahead, pos);
    Vec4 up; Load(up, phys + 0x20);
    Vec4 spawn = ahead;
    spawn.w = fwd.w;
    Add(spawn, up);
    if (dot < -0.01f)
        Scale(shot, 0.0f);
    Vec4 push = fwd;
    Scale(push, 5.0f);
    Add(shot, push);
    Vec4 aim = fwd;
    Scale(aim, 1250.0f);
    Add(aim, pos);

    char* target = fn_1_AEE48(self, 5);
    char* ent = AT(char*, self, 4);
    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0x110);
    if (obj != 0)
        obj = fn_1_BC7E0(obj, pool, &spawn, ent);

    AT(u8, obj, 0x44) = fn_1_5744C(AT(void*, self, 4));
    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));
    fn_1_8B920(OBJ_PHYS(obj), &frame);
    fn_1_37C78(OBJ_PHYS(obj), &shot);
    Load(AT(Vec4, obj, 0xA0), (char*)&aim);
    fn_1_B6EC4(obj, &fwd.x);
    fn_1_B6EBC(obj, AT(f32, cfg, 0x150));
    AT(s32, obj, 0x78) = AT(s32, cfg, 0x15C);
    fn_1_BD5E0(obj, target);
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}

// 0xB1B74: an object dropped behind the user, put on the ground if the ray hits
s32 fn_1_B1B74(char* self) {
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 pos = tmp;
    pos.w = 1.0f;

    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));
    f32 t = 1.0f;
    f32 rate = AT(f32, AT(char*, AT(char*, self, 4), 0x78), 0x42C) / 20.0f;
    if (rate < t)
        t = rate;
    if (t > 0.3f) {
        // function static of retail: value at 2C710, guard at 2C714
        if (!lbl_1_bss_2C714) {
            lbl_1_bss_2C714 = 1;
            lbl_1_bss_2C710 = 2.0f;
        }
        Vec4 vel; Load(vel, PHYS(self) + 0x40);
        Normalize(vel);
        Scale(vel, t * lbl_1_bss_2C710);
        Add(pos, vel);
    }

    Vec4 aim; Load(aim, PHYS(self) + 0x20);
    Normalize(aim);
    Scale(aim, 0.3f);
    fn_1_B58F0(&tmp, self);
    Add(aim, tmp);

    Vec4 from = pos;
    char* world = AT(char*, lbl_1_bss_60E68, 0x74);
    if (fn_1_232BAC(world, &aim, &from, 0, 0)) {
        Load(pos, world + 0x40);
        Scale(pos, 0.15f);
        Add(pos, *(Vec4*)(world + 0x30));
    }

    if (fn_1_5744C(AT(void*, self, 4)))
        fn_1_D7A2C(lbl_1_bss_36990, &pos, &frame, AT(void*, self, 4), 0);
    else
        fn_1_D7ACC(lbl_1_bss_36990, &pos, &frame, AT(void*, self, 4), 0);
    return 0;
}

// the first object in the manager's list with bit 1 of its flags set
static inline char* FindTarget() {
    char* target = 0;
    Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    for (; !Test(it.cur == fn_1_2B4A0(it.list)); it.next(mask, type)) {
        char* o = it.cur.node->object;
        if (AT(u32, o, 0x38) & 2) {
            target = o;
            break;
        }
    }
    return target;
}

// dir = point - the user's position, normalized
static inline void Toward(Vec4& dir, const Vec4& point, char* self) {
    dir = point;
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Sub(dir, tmp);
    Normalize(dir);
}

// direction that leads a moving target at the missile's speed
static inline void Lead(Vec4& dir, char* self, char* target) {
    Vec4 at; Load(at, target + 0x10);
    at.w = 1.0f;
    char* tphys = AT(char*, AT(char*, AT(char*, target, 0x78), 0x2C), 0);
    Vec4 vel; Load(vel, tphys + 0x40);
    Vec4 d;
    fn_1_B58F0(&d, self);
    d.x = at.x - d.x;
    d.y = at.y - d.y;
    d.z = at.z - d.z;
    f32 speed = AT(f32, lbl_1_bss_3ECE4, 0x2AC);
    f32 a = Dot(vel, vel) - speed * speed;
    f32 b = 2.0f * Dot(vel, d);
    f32 disc = b * b - 4.0f * a * Dot(d, d);

    if (disc > 0.0f && a < 1.0f) {
        f32 root = sqrtf(disc);
        f32 t = (-b - root) / (2.0f * a);
        if (t < 0.0f)
            t = (-b + root) / (2.0f * a);
        Load(dir, AT(char*, AT(char*, AT(char*, target, 0x78), 0x2C), 0) + 0x40);
        Scale(dir, t);
        dir.x += AT(f32, target, 0x10);
        dir.y += AT(f32, target, 0x14);
        dir.z += AT(f32, target, 0x18);
        Vec4 tmp;
        fn_1_B58F0(&tmp, self);
        Sub(dir, tmp);
        Scale(dir, 1.0f / t);
        Normalize(dir);
    } else {
        Load(at, target + 0x10);
        at.w = 1.0f;
        Toward(dir, at, self);
    }
}

// 0xB2074: a missile turned around the user's up axis towards its direction
void* fn_1_B2074(char* self, Vec4* dir, s32 value, u8 flag) {
    char* phys = PHYS(self);
    Vec4 up; Load(up, phys + 0x20);
    Vec4 fwd; Load(fwd, phys + 0x10);
    Vec4 right; Load(right, phys + 0x30);
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 pos = tmp;
    pos.w = 1.0f;
    Add(pos, up);

    char* target = FindTarget();

    Vec4 shot;
    if (value != 3) {
        Vec4 aim; Load(aim, PHYS(self) + 0x20);
        Scale(aim, 2.0f);
        fn_1_B58F0(&tmp, self);
        Add(aim, tmp);
        fn_1_B4CAC(self, &aim, dir, value);
        Toward(shot, aim, self);
    } else {
        // retail does not check target for 0 here
        Lead(shot, self, target);
    }

    f32 dot = Dot(fwd, shot);
    f32 angle = (f32)fn_80082188(MAX(-1.0f, MIN(1.0f, dot)));
    if (Dot(right, shot) > 0.0f)
        angle = -angle;
    angle = 0.5f * angle;

    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));
    // retail turns the frame into a local it never reads
    Rotation rotation;
    Frame turned;
    rotation.scalar = (f32)cos(angle);
    rotation.vector = up;
    Scale(rotation.vector, (f32)sin(angle));
    fn_1_5AF9C(turned.f, frame.f, &rotation);
    Scale(shot, AT(f32, lbl_1_bss_3ECE4, 0x2AC));

    char* ent = AT(char*, self, 4);
    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0xC0);
    if (obj != 0)
        obj = fn_1_BDC5C(obj, pool, &pos, ent);

    fn_1_37C78(OBJ_PHYS(obj), &shot);
    fn_1_8B920(OBJ_PHYS(obj), &frame);
    AT(s32, obj, 0x78) = 45000;
    fn_1_BE7E4(obj, target);
    fn_1_B6EBC(obj, AT(f32, lbl_1_bss_3ECE4, 0x2AC));
    fn_1_B6EC4(obj, &shot.x);
    if (flag)
        AT(u8, obj, 0xB4) = 1;
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}

// 0xB2D50: the same without a target on the missile; it may fly backwards
void* fn_1_B2D50(char* self, Vec4* dir, s32 value) {
    char* phys = PHYS(self);
    Vec4 up; Load(up, phys + 0x20);
    Vec4 fwd; Load(fwd, phys + 0x10);
    Vec4 right; Load(right, phys + 0x30);
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 pos = tmp;
    pos.w = 1.0f;
    Add(pos, up);

    char* target = FindTarget();

    Vec4 shot;
    if (value != 3) {
        Vec4 aim; Load(aim, PHYS(self) + 0x20);
        Scale(aim, 2.0f);
        fn_1_B58F0(&tmp, self);
        Add(aim, tmp);
        fn_1_B4CAC(self, &aim, dir, value);
        // drop the aim point to the ground up to 10 units below it
        Vec4 to; Load(to, PHYS(self) + 0x20);
        Scale(to, -10.0f);
        Add(to, aim);
        char* world = AT(char*, lbl_1_bss_60E68, 0x74);
        if (fn_1_232BAC(world, &aim, &to, 0, 0))
            Load(aim, world + 0x30);
        Toward(shot, aim, self);
    } else {
        // retail does not check target for 0 here
        Lead(shot, self, target);
    }

    f32 dot = Dot(fwd, shot);
    u8 behind = dot < 0.0f;
    f32 angle = (f32)fn_80082188(MAX(-1.0f, MIN(1.0f, dot)));
    if (Dot(right, shot) > 0.0f)
        angle = -angle;
    angle = 0.5f * angle;

    Frame frame;
    LoadFrame(frame, AT(char*, PHYS(self), 0x94));
    // retail turns the frame into a local it never reads
    Rotation rotation;
    Frame turned;
    Vec4 axis;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    rotation.scalar = (f32)cos(angle);
    rotation.vector = axis;   // w is never written, as in retail
    Scale(rotation.vector, (f32)sin(angle));
    fn_1_5AF9C(turned.f, frame.f, &rotation);

    f32 speed = behind ? AT(f32, lbl_1_bss_3ECE4, 0x2C8) : AT(f32, lbl_1_bss_3ECE4, 0x2C4);
    Scale(shot, speed);

    char* ent = AT(char*, self, 4);
    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0xC0);
    if (obj != 0)
        obj = fn_1_BDC5C(obj, pool, &pos, ent);

    fn_1_37C78(OBJ_PHYS(obj), &shot);
    fn_1_8B920(OBJ_PHYS(obj), &frame);
    AT(s32, obj, 0x78) = 45000;
    fn_1_B6EBC(obj, speed);
    fn_1_B6EC4(obj, &shot.x);
    AT(u8, obj, 0xB5) = 1;
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}
