// main_rel unit .text 0x2AD1E0-0x2AEAB4
// Havok MOPP ray cast: the virtual machine that walks the MOPP bytecode along a
// ray and tests the triangles it reaches.
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec4 {
    f32 v[4];
} __attribute__((aligned(16)));

struct MoppCode {
    u8 pad0[0x10];
    Vec4 info; // 0x10: offset xyz, w = scale
    u8 data[1]; // 0x20
};

struct MoppMesh {
    u8 pad0[0x18];
    Vec4* verts;    // 0x18
    u8 pad1c[0x8];
    u16 (*tris)[3]; // 0x24
};

struct MoppHit {
    s32 key;      // 0x00
    f32 fraction; // 0x04
    u8 pad8[0x8];
    Vec4 pos;    // 0x10
    Vec4 normal; // 0x20, not normalised
};

struct MoppRayVM {
    u8 pad0[0x10];
    MoppCode* code; // 0x10
    f32 invScale;   // 0x14
    u32 lo[3];      // 0x18: ray end (0 start, 1 end) with the smaller coordinate
    u32 hi[3];      // 0x24
    Vec4 start;     // 0x30
    Vec4 end;       // 0x40
    u8 hit;         // 0x50
    u8 pad51[3];
    MoppHit* out;   // 0x54
    MoppMesh* mesh; // 0x58
};

struct MoppState {
    s32 offset[3];
    s32 shift;
    u32 primitiveOffset;
    u32 properties[1]; // op 0x60+n writes slot n; retail reserves only slot 0
};

extern f32 lbl_1_bss_67154;

extern "C" {
char* fn_1_23624C(void);
void fn_1_2380DC(void* stream, const char* fmt, ...);
void fn_1_2381A0(void* stream);
void fn_1_2493F0(void);
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);

u8 fn_1_2AD1E0(MoppRayVM* self, MoppMesh* mesh, MoppCode* code, const Vec4* start,
               const Vec4* end, MoppHit* out);
void fn_1_2AD434(MoppRayVM* self, u32 key);
void fn_1_2AD804(MoppRayVM* self, const MoppState* state, const u8* pc, Vec4* ray);
}

// (1 - t) * a + t * b on xyz. Retail leaves w uninitialised; it is not read.
static inline void lerp(Vec4* dst, const Vec4* a, const Vec4* b, f32 t) {
    f32 s = 1.0f - t;
    f32 x = s * a->v[0] + t * b->v[0];
    f32 y = s * a->v[1] + t * b->v[1];
    f32 z = s * a->v[2] + t * b->v[2];
    dst->v[0] = x;
    dst->v[1] = y;
    dst->v[2] = z;
}

u8 fn_1_2AD1E0(MoppRayVM* self, MoppMesh* mesh, MoppCode* code, const Vec4* start,
               const Vec4* end, MoppHit* out) {
    MoppState state;
    Vec4 ray[2];

    self->mesh = mesh;
    self->code = code;
    self->out = out;
    fn_80007024(ray, (void*)fn_1_2493F0, 0, sizeof(Vec4), 2);

    state.offset[0] = 0;
    state.offset[1] = 0;
    state.offset[2] = 0;
    ray[0].v[0] = start->v[0] - code->info.v[0];
    ray[1].v[0] = end->v[0] - code->info.v[0];
    ray[0].v[1] = start->v[1] - code->info.v[1];
    ray[1].v[1] = end->v[1] - code->info.v[1];
    ray[0].v[2] = start->v[2] - code->info.v[2];
    ray[1].v[2] = end->v[2] - code->info.v[2];
    self->start.v[0] = start->v[0];
    self->start.v[1] = start->v[1];
    self->start.v[2] = start->v[2];
    self->start.v[3] = start->v[3];
    self->end.v[0] = end->v[0];
    self->end.v[1] = end->v[1];
    self->end.v[2] = end->v[2];
    self->end.v[3] = end->v[3];
    self->invScale = 1.0f / self->code->info.v[3];

    if (end->v[0] - start->v[0] < 0.0f) {
        self->hi[0] = 0;
        self->lo[0] = 1;
    } else {
        self->lo[0] = 0;
        self->hi[0] = 1;
    }
    if (end->v[1] - start->v[1] < 0.0f) {
        self->hi[1] = 0;
        self->lo[1] = 1;
    } else {
        self->lo[1] = 0;
        self->hi[1] = 1;
    }
    if (end->v[2] - start->v[2] < 0.0f) {
        self->hi[2] = 0;
        self->lo[2] = 1;
    } else {
        self->lo[2] = 0;
        self->hi[2] = 1;
    }

    self->hit = 0;
    self->out->fraction = lbl_1_bss_67154;
    state.primitiveOffset = 0;
    state.shift = 0;
    state.properties[0] = 0;
    fn_1_2AD804(self, &state, code->data, ray);
    return self->hit;
}

// Segment against triangle `key`, keeping the closest hit.
void fn_1_2AD434(MoppRayVM* self, u32 key) {
    const u16* tri = self->mesh->tris[key];
    const Vec4* v0 = &self->mesh->verts[tri[0]];
    const Vec4* v1 = &self->mesh->verts[tri[1]];
    const Vec4* v2 = &self->mesh->verts[tri[2]];
    f32 ax = v0->v[0] - v1->v[0];
    f32 ay = v0->v[1] - v1->v[1];
    f32 az = v0->v[2] - v1->v[2];
    f32 bx = v2->v[0] - v1->v[0];
    f32 by = v2->v[1] - v1->v[1];
    f32 bz = v2->v[2] - v1->v[2];
    f32 nx = by * az - bz * ay;
    f32 ny = bz * ax - bx * az;
    f32 nz = bx * ay - by * ax;
    f32 d = v0->v[2] * nz + (nx * v0->v[0] + v0->v[1] * ny);
    f32 distStart = (nz * self->start.v[2] + (nx * self->start.v[0] + ny * self->start.v[1])) - d;
    f32 distEnd = (nz * self->end.v[2] + (nx * self->end.v[0] + ny * self->end.v[1])) - d;
    f32 t, u, px, py, pz, tol;
    f32 ex, ey, ez, dx, dy, dz;
    f32 cx, cy, cz;

    if (distStart * distEnd >= 0.0f) {
        return;
    }
    t = distStart / (distStart - distEnd);
    u = 1.0f - t;
    px = u * self->start.v[0] + t * self->end.v[0];
    py = u * self->start.v[1] + t * self->end.v[1];
    pz = u * self->start.v[2] + t * self->end.v[2];
    tol = 0.0001f * (nz * nz + (nx * nx + ny * ny));

    // edge v0-v1
    ex = v1->v[0] - v0->v[0];
    ey = v1->v[1] - v0->v[1];
    ez = v1->v[2] - v0->v[2];
    dx = px - v0->v[0];
    dy = py - v0->v[1];
    dz = pz - v0->v[2];
    cx = ey * nz - ez * ny;
    cy = ez * nx - ex * nz;
    cz = ex * ny - ey * nx;
    if (dz * cz + (dx * cx + dy * cy) > tol) {
        return;
    }

    // edge v0-v2
    ex = v2->v[0] - v0->v[0];
    ey = v2->v[1] - v0->v[1];
    ez = v2->v[2] - v0->v[2];
    cx = ny * ez - nz * ey;
    cy = nz * ex - nx * ez;
    cz = nx * ey - ny * ex;
    if (dz * cz + (dx * cx + dy * cy) > tol) {
        return;
    }

    // edge v1-v2
    ex = v2->v[0] - v1->v[0];
    ey = v2->v[1] - v1->v[1];
    ez = v2->v[2] - v1->v[2];
    dx = px - v1->v[0];
    dy = py - v1->v[1];
    dz = pz - v1->v[2];
    cx = ny * ez - nz * ey;
    cy = nz * ex - nx * ez;
    cz = nx * ey - ny * ex;
    if (dz * cz + (dx * cx + dy * cy) < -tol) {
        return;
    }

    self->hit = 1;
    if (self->hit && t >= self->out->fraction) {
        return;
    }
    self->out->normal.v[0] = nx;
    self->out->normal.v[1] = ny;
    self->out->normal.v[2] = nz;
    self->out->normal.v[3] = 0.0f; // retail stores an uninitialised f12 in both w slots
    self->out->key = key;
    self->out->pos.v[0] = px;
    self->out->pos.v[1] = py;
    self->out->pos.v[2] = pz;
    self->out->pos.v[3] = 0.0f;
    self->out->fraction = t;
}

#define U16(p) (((p)[0] << 8) + (p)[1])
#define U24(p) (((p)[0] << 16) + ((p)[1] << 8) + (p)[2])

// Make `local` the current state before changing it.
#define OWN_STATE()          \
    if (state != &local) {   \
        local = *state;      \
        state = &local;      \
    }

void fn_1_2AD804(MoppRayVM* self, const MoppState* state, const u8* pc, Vec4* ray) {
    MoppState local;

    for (;;) {
        u32 op = pc[0];
        s32 axis = 999;
        s32 rightOff = op;
        s32 leftOff;
        f32 s, e;         // ray start/end along the node's direction
        f32 leftMax;      // upper bound of the left child
        f32 rightMin;     // lower bound of the right child

        switch (op) {
#define SPLIT_DIR(SUM, MUL, BIAS)                                          \
    {                                                                      \
        s32 sh = 16 - state->shift;                                        \
        s32 o = SUM(state->offset);                                        \
        leftMax = ((f32)((pc[1] * MUL - BIAS) << sh) + (f32)o) * self->invScale;  \
        rightMin = ((f32)((pc[2] * MUL - BIAS) << sh) + (f32)o) * self->invScale; \
        s = SUM(ray[0].v);                                                 \
        e = SUM(ray[1].v);                                                 \
        leftOff = 0;                                                       \
        rightOff = pc[3];                                                  \
        pc += 4;                                                           \
    }
#define YPZ(a) ((a)[1] + (a)[2])
#define YMZ(a) ((a)[1] - (a)[2])
#define XPZ(a) ((a)[0] + (a)[2])
#define XMZ(a) ((a)[0] - (a)[2])
#define XPY(a) ((a)[0] + (a)[1])
#define XMY(a) ((a)[0] - (a)[1])
#define PPP(a) ((a)[0] + (a)[1] + (a)[2])
#define PPM(a) ((a)[0] + (a)[1] - (a)[2])
#define PMP(a) ((a)[0] - (a)[1] + (a)[2])
#define PMM(a) ((a)[0] - (a)[1] - (a)[2])
        case 0x13:
            SPLIT_DIR(YPZ, 2, 0);
            break;
        case 0x14:
            SPLIT_DIR(YMZ, 2, 0xff);
            break;
        case 0x15:
            SPLIT_DIR(XPZ, 2, 0);
            break;
        case 0x16:
            SPLIT_DIR(XMZ, 2, 0xff);
            break;
        case 0x17:
            SPLIT_DIR(XPY, 2, 0);
            break;
        case 0x18:
            SPLIT_DIR(XMY, 2, 0xff);
            break;
        case 0x19:
            SPLIT_DIR(PPP, 3, 0);
            break;
        case 0x1a:
            SPLIT_DIR(PPM, 3, 0xff);
            break;
        case 0x1b:
            SPLIT_DIR(PMP, 3, 0xff);
            break;
        case 0x1c:
            SPLIT_DIR(PMM, 3, 0x1fe);
            break;
        case 0x10:
        case 0x11:
        case 0x12: {
            s32 sh = 16 - state->shift;
            axis = op - 0x10;
            leftMax = self->invScale * (f32)((pc[1] << sh) + state->offset[axis]);
            rightMin = self->invScale * (f32)((pc[2] << sh) + state->offset[axis]);
            s = ray[0].v[axis];
            e = ray[1].v[axis];
            leftOff = 0;
            rightOff = pc[3];
            pc += 4;
            break;
        }
        case 0x20:
        case 0x21:
        case 0x22: {
            s32 sh = 16 - state->shift;
            f32 plane;
            axis = op - 0x20;
            plane = (f32)((pc[1] << sh) + state->offset[axis]);
            leftMax = self->invScale * (plane + (f32)(1 << sh));
            rightMin = self->invScale * plane;
            s = ray[0].v[axis];
            e = ray[1].v[axis];
            leftOff = 0;
            rightOff = pc[2];
            pc += 3;
            break;
        }
        case 0x23:
        case 0x24:
        case 0x25: {
            s32 sh = 16 - state->shift;
            axis = op - 0x23;
            leftMax = self->invScale * (f32)((pc[1] << sh) + state->offset[axis]);
            rightMin = self->invScale * (f32)((pc[2] << sh) + state->offset[axis]);
            s = ray[0].v[axis];
            e = ray[1].v[axis];
            leftOff = U16(pc + 3);
            rightOff = U16(pc + 5);
            pc += 7;
            break;
        }
        case 0x26:
        case 0x27:
        case 0x28: {
            s32 a = op - 0x26;
            s32 sh = 16 - state->shift;
            f32 min = self->invScale * (f32)((pc[1] << sh) + state->offset[a]);
            f32 max = self->invScale * (f32)((pc[2] << sh) + state->offset[a]);
            f32 upper = ray[self->hi[a]].v[a];
            f32 lower = ray[self->lo[a]].v[a];
            if (upper < min && lower < min) {
                return;
            }
            if (lower > max && upper > max) {
                return;
            }
            pc += 3;
            continue;
        }
        case 0x29:
        case 0x2a:
        case 0x2b: {
            s32 a = op - 0x29;
            f32 min = self->invScale * (f32)U24(pc + 1);
            f32 max = self->invScale * (f32)U24(pc + 4);
            f32 upper = ray[self->hi[a]].v[a];
            f32 lower = ray[self->lo[a]].v[a];
            if (upper < min && lower < min) {
                return;
            }
            if (lower > max && upper > max) {
                return;
            }
            pc += 7;
            continue;
        }
        case 0x05:
            pc += 2 + pc[1];
            continue;
        case 0x06:
            pc += 3 + U16(pc + 1);
            continue;
        case 0x07:
            pc += 4 + U24(pc + 1);
            continue;
        case 0x00:
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x04: {
            s32 shift = state->shift;
            local.offset[0] = state->offset[0] + (pc[1] << (16 - shift));
            local.offset[1] = state->offset[1] + (pc[2] << (16 - shift));
            local.offset[2] = state->offset[2] + (pc[3] << (16 - shift));
            local.shift = shift + op;
            local.properties[0] = state->properties[0];
            local.primitiveOffset = state->primitiveOffset;
            state = &local;
            pc += 4;
            continue;
        }
        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            fn_1_2AD434(self, op - 0x30 + state->primitiveOffset);
            return;
        case 0x50:
            fn_1_2AD434(self, pc[1] + state->primitiveOffset);
            return;
        case 0x51:
            fn_1_2AD434(self, U16(pc + 1) + state->primitiveOffset);
            return;
        case 0x52:
            fn_1_2AD434(self, U24(pc + 1) + state->primitiveOffset);
            return;
        case 0x09: {
            u32 add = pc[1];
            OWN_STATE();
            pc += 2;
            local.primitiveOffset += add;
            continue;
        }
        case 0x0a: {
            u32 add = U16(pc + 1);
            OWN_STATE();
            pc += 3;
            local.primitiveOffset += add;
            continue;
        }
        case 0x0b: {
            u32 base = (pc[1] << 24) + (pc[2] << 16) + (pc[3] << 8) + pc[4];
            OWN_STATE();
            local.primitiveOffset = base;
            pc += 5;
            continue;
        }
        case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67:
        case 0x68: case 0x69: case 0x6a: case 0x6b: case 0x6c: case 0x6d: case 0x6e: case 0x6f: {
            u32 value = pc[1];
            OWN_STATE();
            pc += 2;
            local.properties[op - 0x60] = value;
            continue;
        }
        default:
            fn_1_2380DC(fn_1_23624C() + 8, "unknown command %i\n", op);
            fn_1_2381A0(fn_1_23624C() + 8);
            *(volatile int*)0 = 0;
            return;
        }

        // two-way node
        if (e < rightMin && s < rightMin) {
            pc += leftOff;
            continue;
        }
        pc += rightOff;
        if (s > leftMax && e > leftMax) {
            continue;
        }

        // The ray crosses both children: recurse into the near one with a
        // clipped copy, then clip `ray` itself and go on with the far one.
        {
            f32 sL = s - leftMax;
            f32 sR = s - rightMin;
            f32 eL = e - leftMax;
            f32 eR = e - rightMin;
            Vec4 tmp[2];
            int i;

            fn_80007024(tmp, (void*)fn_1_2493F0, 0, sizeof(Vec4), 2);
            for (i = 0; i < 4; i++) {
                tmp[0].v[i] = ray[0].v[i];
            }
            for (i = 0; i < 4; i++) {
                tmp[1].v[i] = ray[1].v[i];
            }

            if (sL < eL) {
                // ascending: left first
                if (sL * eL < 0.0f) {
                    lerp(&tmp[1], &ray[0], &ray[1], sL / (sL - eL));
                }
                fn_1_2AD804(self, state, pc - rightOff + leftOff, tmp);
                if (sR * eR < 0.0f) {
                    lerp(&ray[0], &ray[0], &ray[1], sR / (sR - eR));
                }
                if (self->hit) {
                    for (i = 0; i < 3; i++) {
                        ray[1].v[i] = self->out->pos.v[i] - self->code->info.v[i];
                    }
                    if (axis < 3 && ray[1].v[axis] < rightMin) {
                        return;
                    }
                }
            } else {
                // descending: right first
                if (sR * eR < 0.0f) {
                    lerp(&tmp[1], &ray[0], &ray[1], sR / (sR - eR));
                }
                fn_1_2AD804(self, state, pc, tmp);
                if (sL * eL < 0.0f) {
                    lerp(&ray[0], &ray[0], &ray[1], sL / (sL - eL));
                }
                if (self->hit) {
                    for (i = 0; i < 3; i++) {
                        ray[1].v[i] = self->out->pos.v[i] - self->code->info.v[i];
                    }
                    if (axis < 3 && ray[1].v[axis] > leftMax) {
                        return;
                    }
                }
                pc = pc - rightOff + leftOff;
            }
        }
    }
}
