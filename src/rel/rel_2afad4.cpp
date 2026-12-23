// MOPP AABB virtual machine (main_rel .text 0x2AFAD4-0x2B0678).
#include "rel/mopp_vm.h"

struct AabbQuery {
    MoppHits* hits;
    u8 pad04[0xC];
    s32 min[3]; // 16.16 MOPP units
    s32 radius;
    s32 max[3];
};

struct AabbState {
    s32 lo[3];
    s32 radius;
    s32 hi[3];
    s32 pad1C; // never set nor read, only copied
    s32 offset[3];
    s32 shift;
    u32 primOffset;
    u32 prop[1];
};

extern "C" void fn_1_2AFC68(AabbQuery* query, const AabbState* state, const u8* code);

extern "C" void fn_1_2AFAD4(AabbQuery* query, const MoppCode* mopp, const f32* min, const f32* max,
                             MoppHits* hits, f32 tolerance) {
    AabbState state;
    query->hits = hits;
    query->min[0] = (s32)((min[0] - mopp->offset[0]) * mopp->scale - 0.5f);
    query->min[1] = (s32)((min[1] - mopp->offset[1]) * mopp->scale - 0.5f);
    query->min[2] = (s32)((min[2] - mopp->offset[2]) * mopp->scale - 0.5f);
    query->max[0] = (s32)((max[0] - mopp->offset[0]) * mopp->scale - 0.5f);
    query->max[1] = (s32)((max[1] - mopp->offset[1]) * mopp->scale - 0.5f);
    query->max[2] = (s32)((max[2] - mopp->offset[2]) * mopp->scale - 0.5f);
    query->radius = (s32)(tolerance * mopp->scale - 0.5f);
    state.lo[0] = query->min[0] >> 16;
    state.lo[1] = query->min[1] >> 16;
    state.lo[2] = query->min[2] >> 16;
    state.hi[0] = query->max[0] >> 16;
    state.hi[1] = query->max[1] >> 16;
    state.hi[2] = query->max[2] >> 16;
    state.radius = (query->radius >> 16) + 1;
    state.offset[0] = 0;
    state.offset[1] = 0;
    state.offset[2] = 0;
    state.primOffset = 0;
    state.shift = 0;
    state.prop[0] = 0;
    fn_1_2AFC68(query, &state, mopp->data);
}

extern "C" void fn_1_2AFC68(AabbQuery* query, const AabbState* state, const u8* code) {
    AabbState local;
    for (;;) {
        u32 op = *code;
        u32 value;
        s32 lo, hi;
        s32 radius;
        s32 p1, p2;
        switch (op) {
        case 0x13:
            radius = state->radius;
            p1 = code[1] << 1;
            p2 = code[2] << 1;
            lo = state->lo[1] + state->lo[2];
            hi = state->hi[1] + state->hi[2];
            radius = radius + ((radius >> 1) + 1);
            goto split;
        case 0x14:
            radius = state->radius;
            p1 = code[1] << 1;
            p2 = code[2] << 1;
            lo = state->lo[1] + (0xFF - state->lo[2]);
            hi = state->hi[1] + (0xFF - state->hi[2]);
            radius = radius + ((radius >> 1) + 1);
            goto split;
        case 0x15:
            radius = state->radius;
            p1 = code[1] << 1;
            p2 = code[2] << 1;
            lo = state->lo[0] + state->lo[2];
            hi = state->hi[0] + state->hi[2];
            radius = radius + ((radius >> 1) + 1);
            goto split;
        case 0x16:
            radius = state->radius;
            p1 = code[1] << 1;
            p2 = code[2] << 1;
            lo = state->lo[0] + (0xFF - state->lo[2]);
            hi = state->hi[0] + (0xFF - state->hi[2]);
            radius = radius + ((radius >> 1) + 1);
            goto split;
        case 0x17:
            radius = state->radius;
            p1 = code[1] << 1;
            p2 = code[2] << 1;
            lo = state->lo[0] + state->lo[1];
            hi = state->hi[0] + state->hi[1];
            radius = radius + ((radius >> 1) + 1);
            goto split;
        case 0x18:
            radius = state->radius;
            p1 = code[1] << 1;
            p2 = code[2] << 1;
            lo = state->lo[0] + (0xFF - state->lo[1]);
            hi = state->hi[0] + (0xFF - state->hi[1]);
            radius = radius + ((radius >> 1) + 1);
            goto split;
        case 0x19:
            radius = state->radius;
            p1 = code[1] * 3;
            p2 = code[2] * 3;
            lo = state->lo[0] + state->lo[1] + state->lo[2];
            hi = state->hi[0] + state->hi[1] + state->hi[2];
            radius = radius << 2;
            goto split;
        case 0x1A:
            radius = state->radius;
            p1 = code[1] * 3;
            p2 = code[2] * 3;
            lo = state->lo[0] + state->lo[1] + (0xFF - state->lo[2]);
            hi = state->hi[0] + state->hi[1] + (0xFF - state->hi[2]);
            radius = radius << 2;
            goto split;
        case 0x1B:
            radius = state->radius;
            p1 = code[1] * 3;
            p2 = code[2] * 3;
            lo = state->lo[0] + (0xFF - state->lo[1]) + state->lo[2];
            hi = state->hi[0] + (0xFF - state->hi[1]) + state->hi[2];
            radius = radius << 2;
            goto split;
        case 0x1C:
            radius = state->radius;
            p1 = code[1] * 3;
            p2 = code[2] * 3;
            lo = state->lo[0] + (0xFF - state->lo[1]) + (0xFF - state->lo[2]);
            hi = state->hi[0] + (0xFF - state->hi[1]) + (0xFF - state->hi[2]);
            radius = radius << 2;
            goto split;
        case 0x10:
        case 0x11:
        case 0x12:
            lo = state->lo[op - 0x10];
            hi = state->hi[op - 0x10];
            p1 = code[1];
            p2 = code[2];
            radius = state->radius;
        split:
            code += 4;
            if (hi + radius < p2 && lo + radius < p2) {
                continue;
            }
            p1 += radius;
            p2 = code[-1];
            code += p2;
            if (lo > p1 && hi > p1) {
                continue;
            }
            fn_1_2AFC68(query, state, code - p2);
            continue;
        case 0x20:
        case 0x21:
        case 0x22:
            p1 = code[1];
            hi = state->hi[op - 0x20];
            lo = state->lo[op - 0x20];
            radius = state->radius;
            code += 3;
            if (hi + radius < p1 && lo + radius < p1) {
                continue;
            }
            p2 = code[-1];
            p1 += radius + 1;
            code += p2;
            if (lo > p1 && hi > p1) {
                continue;
            }
            fn_1_2AFC68(query, state, code - p2);
            continue;
        case 0x23:
        case 0x24:
        case 0x25: {
            radius = state->radius;
            hi = state->hi[op - 0x23];
            lo = state->lo[op - 0x23];
            p2 = code[2];
            p1 = code[1];
            s32 leftJump = (code[3] << 8) + code[4];
            code += 7;
            if (hi + radius < p2 && lo + radius < p2) {
                code += leftJump;
                continue;
            }
            p1 += radius;
            s32 rightJump = (code[-2] << 8) + code[-1];
            code += rightJump;
            if (lo > p1 && hi > p1) {
                continue;
            }
            fn_1_2AFC68(query, state, code - rightJump + leftJump);
            continue;
        }
        case 0x26:
        case 0x27:
        case 0x28:
            radius = state->radius;
            p1 = code[1];
            hi = state->hi[op - 0x26];
            lo = state->lo[op - 0x26];
            p2 = code[2];
            if (hi + radius < p1 && lo + radius < p1) {
                return;
            }
            p2 += radius;
            if (lo > p2 && hi > p2) {
                return;
            }
            code += 3;
            continue;
        case 0x29:
        case 0x2A:
        case 0x2B:
            p1 = (code[1] << 16) + ((code[2] << 8) + code[3]);
            p2 = (code[4] << 16) + ((code[5] << 8) + code[6]);
            radius = state->radius;
            hi = query->max[op - 0x29];
            lo = query->min[op - 0x29];
            if (hi + radius < p1 && lo + radius < p1) {
                return;
            }
            p2 += radius;
            if (lo > p2 && hi > p2) {
                return;
            }
            code += 7;
            continue;
        case 0x05:
            code += 2 + code[1];
            continue;
        case 0x06:
            code += 3 + ((code[1] << 8) + code[2]);
            continue;
        case 0x07:
            code += 4 + ((code[1] << 16) + ((code[2] << 8) + code[3]));
            continue;
        case 0x00:
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x04: {
            local.offset[0] = (code[1] + state->offset[0]) << op;
            local.offset[1] = (code[2] + state->offset[1]) << op;
            local.offset[2] = (code[3] + state->offset[2]) << op;
            local.shift = state->shift + op;
            s32 shift = 16 - local.shift;
            code += 4;
            local.lo[0] = (query->min[0] >> shift) - local.offset[0];
            local.lo[1] = (query->min[1] >> shift) - local.offset[1];
            local.lo[2] = (query->min[2] >> shift) - local.offset[2];
            local.hi[0] = (query->max[0] >> shift) - local.offset[0];
            local.hi[1] = (query->max[1] >> shift) - local.offset[1];
            local.hi[2] = (query->max[2] >> shift) - local.offset[2];
            local.radius = (query->radius >> shift) + 1;
            local.prop[0] = state->prop[0];
            local.primOffset = state->primOffset;
            state = &local;
            continue;
        }
        case 0x09:
            value = code[1];
            if (state != &local) {
                local = *state;
                state = &local;
            }
            code += 2;
            local.primOffset += value;
            continue;
        case 0x0A:
            value = (code[1] << 8) + code[2];
            if (state != &local) {
                local = *state;
                state = &local;
            }
            code += 3;
            local.primOffset += value;
            continue;
        case 0x0B:
            value = (code[1] << 24) + ((code[2] << 16) + (code[3] << 8) + code[4]);
            if (state != &local) {
                local = *state;
                state = &local;
            }
            local.primOffset = value;
            code += 5;
            continue;
        case 0x50:
            value = code[1];
            goto terminal;
        case 0x51:
            value = (code[1] << 8) + code[2];
            goto terminal;
        case 0x52:
            value = (code[1] << 16) + ((code[2] << 8) + code[3]);
            goto terminal;
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3A:
        case 0x3B:
        case 0x3C:
        case 0x3D:
        case 0x3E:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
            value = op - 0x30;
        terminal: {
            MoppHit hit;
            hit.id = value + state->primOffset;
            hit.prop = state->prop[0];
            query->hits->push(hit);
            return;
        }
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
            value = code[1];
            if (state != &local) {
                local = *state;
                state = &local;
            }
            code += 2;
            local.prop[op - 0x60] = value;
            continue;
        default: {
            fn_1_2380DC(fn_1_23624C() + 8, "unknown command %i\n", op);
            fn_1_2381A0(fn_1_23624C() + 8);
            *(int*)0 = 0; // Havok assert
            return;
        }
        }
    }
}
