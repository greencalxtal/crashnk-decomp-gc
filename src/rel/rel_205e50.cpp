// REL unit .text 0x205E50..0x205FD8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame motion update for one linked effect node. arg1 (+0x3C node) has
// an active flag at +0x8; while active the node's +0x24 accumulator grows by
// +0x30 * dt and clamps at +0x34 (clearing the flag), otherwise it decays by
// +0x38 * dt and the control block unlinks itself from the +0x50 list and is
// pushed back onto the front of arg0's +0x40 list (three intrusive pointer
// swaps) before returning. The common tail integrates the node's +0x18/+0x1C/
// +0x20 by the +0x28/+0x2C/+0x24 accelerations, integrates the control
// position +0xC/+0x10/+0x14 by the +0x18/+0x1C/+0x20 velocities, and applies
// half-step damping from +0x40/+0x44/+0x48.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;

struct Node {
    u8 pad00[0x18];
    float v18;  // 0x18
    float v1C;  // 0x1C
    float v20;  // 0x20
    float v24;  // 0x24
};

struct Ctl {
    Ctl* prev;  // 0x00
    Ctl* next;  // 0x04
    u8 active;  // 0x08
    u8 pad09[0x3];
    float p0C;  // 0x0C
    float p10;  // 0x10
    float p14;  // 0x14
    float v18;  // 0x18
    float v1C;  // 0x1C
    float v20;  // 0x20
    float a24;  // 0x24
    float a28;  // 0x28
    float a2C;  // 0x2C
    float f30;  // 0x30
    float f34;  // 0x34
    float f38;  // 0x38
    Node* node; // 0x3C
    float d40;  // 0x40
    float d44;  // 0x44
    float d48;  // 0x48
};

struct Sys {
    u8 pad00[0x40];
    Ctl* head;  // 0x40
};

extern "C" void fn_1_205E50(Sys* sys, Ctl* c, float dt) {
    if (c->active != 0) {
        c->node->v24 += c->f30 * dt;
        if (c->node->v24 >= c->f34) {
            c->active = 0;
            c->node->v24 = c->f34;
        }
    } else {
        c->node->v24 -= c->f38 * dt;
        if (c->node->v24 < 0.0f) {
            c->next->prev = c->prev;
            c->prev->next = c->next;
            c->prev = 0;
            c->next = 0;
            c->prev = sys->head;
            c->next = (Ctl*)&sys->head;
            sys->head->next = c;
            sys->head = c;
            return;
        }
    }
    float ax = c->a28 * dt;
    float ay = c->a2C * dt;
    float az = c->a24 * dt;
    c->node->v18 = c->node->v18 + ax;
    c->node->v1C = c->node->v1C + ay;
    c->node->v20 = c->node->v20 + az;
    float h = dt * 0.5f;
    float dx = c->v18 * dt;
    float dy = c->v1C * dt;
    float dz = c->v20 * dt;
    c->p0C = c->p0C + dx;
    c->p10 = c->p10 + dy;
    c->p14 = c->p14 + dz;
    float gx = c->d40 * h;
    float gy = c->d44 * h;
    float gz = c->d48 * h;
    c->v18 = c->v18 + gx;
    c->v1C = c->v1C + gy;
    c->v20 = c->v20 + gz;
}
