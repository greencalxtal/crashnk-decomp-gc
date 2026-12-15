// Engine unit .text 0x800B4F90..0x800B8BC0: the primitive renderer.
// Sends `count` vertices starting at `start` to the GX FIFO (direct stores
// to 0xCC008000) in the vertex format held in the object's format word
// (+0x554), after the opcode word `mode` is pushed via fn_8018F18C.
//
// Three emission paths, selected by object state:
//   - chunked quads (byte at +0x558 set): vertices are converted in chunks
//     of 0x20 into a stack ring buffer (fn_800A8D9C) and expanded to quads,
//     with the per-case offset source selected by the format word.
//   - indexed (index-buffer object at +0x430 present): each vertex index is
//     read from the u16 index buffer; the generic bit-driven loop runs when
//     format bit 0x40000000 is set, otherwise a switch on the exact format.
//   - sequential (no index buffer): vertices are consumed in order; the
//     pre-transformed position buffer (+0x560) is first filled by the
//     skinning helpers when format bit 0x10 is set.
//
// Attribute groups are pos / normal group (A, plus B and C when bit 0x100
// is set) / colour / texcoord0. When the material has no vertex streams
// (hasStreams clear) each group degrades to a single byte or halfword write
// of the vertex argument, chosen by the <0xFF test on ref+0xC. The paired-
// single matrix blocks are the bone transform M * v with no translation
// (same layout as fn_800B4310). Reconstructed from the retail disassembly;
// scalar equivalent. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU32 u32;
typedef igS32 s32;
typedef igU8 u8;
typedef igS16 s16;
typedef igS8 s8;
typedef igU16 u16;

struct Vec3 {
    f32 unk0, unk4, unk8;
};
struct Ref;
struct Self;
struct AllocVtbl;
struct AllocObj {
    AllocVtbl* vtbl;
};
struct AllocVtbl {
    u8 _000[0xC4];
    void* (*unkC4)(void*, s32);
};
struct Vtbl {
    u8 _000[0x58];
    u32* (*unk58)(Ref*);
    u8 _05C[0x340 - 0x5C];
    u32 (*unk340)(Self*, u32);
};
struct Stream {
    char* unk0;                 // +0x00 position stream
    char* unk4;                 // +0x04 normal stream A
    char* unk8;                 // +0x08 colour stream
    u8 _00C[0x2C - 0xC];
    char* unk2C;                // +0x2C texcoord stream 0
    u8 _030[0x3C - 0x30];
    char* unk3C;                // +0x3C quad offset stream
    u8 _040[0x44 - 0x40];
    u32 unk44;                  // +0x44
    u32 unk48;                  // +0x48
};
struct Ref {
    Vtbl* unk0;                 // +0x00 vtable
    s32 unk4;                   // +0x04
    Stream* unk8;               // +0x08
    u32 unkC;                   // +0x0C
    u8 _010[0x20 - 0x10];
    f32* unk20;                 // +0x20 skin weights
    u8* unk24;                  // +0x24 skin bone indices
    u8 _028[0x34 - 0x28];
    u32 unk34;                  // +0x34 (texcount in bits 3..5)
};
struct RefIdx {
    u8 _000[0xC];
    char* unkC;                 // +0x0C u16 index buffer
};
struct Conv {
    u8 _000[0x8];
    s32 unk8;                   // +0x08
    u8 _00C[0x10 - 0xC];
    char* unk10;                // +0x10
};
struct Self {
    Vtbl* vtable;               // +0x000
    u8 _004[0x50 - 0x4];
    f32* unk50;                 // +0x050 bone matrices
    u8 _054[0x42C - 0x54];
    Ref* unk42C;                // +0x42C material ref
    RefIdx* unk430;             // +0x430 index-buffer ref
    u8 _434[0x448 - 0x434];
    s32 unk448;                 // +0x448
    u8 _44C[0x454 - 0x44C];
    Conv* unk454;               // +0x454 quad converter state
    u8 _458[0x550 - 0x458];
    s32 unk550;                 // +0x550 FIFO cookie
    u32 unk554;                 // +0x554 vertex format word
    u8 unk558;                  // +0x558 chunked-quad flag
    u8 _559[0x55C - 0x559];
    f32 unk55C;                 // +0x55C uniform quad half-size
    Vec3* unk560;               // +0x560 transformed positions
    s32 unk564;                 // +0x564 transformed buffer capacity
    u8 _568[0x6AC - 0x568];
    s32 unk6AC;                 // +0x6AC
};

extern "C" {
extern f32 lbl_8023A278[];
void fn_80007024(void*, void*, s32, s32, s32);
void fn_800A6E3C(void*, void*, void*);
void fn_800A8D9C(void*, void*, void*, s32);
void fn_800B4188(Vec3*, s32, f32*, f32*, u8*, s32, Vec3*);
void fn_800B4284(Vec3*, s32, f32*, u8*, s32, Vec3*);
void fn_8018F18C(s32, s32, s32);
void fn_800B8BC0();
AllocObj* fn_8005A8B4(Self*);
}

static void fifoF(f32 v) {
    *(volatile f32*)0xCC008000 = v;
}
static void fifoFall(s32 v, s32 byteMode) {
    if (byteMode != 0) {
        *(volatile s8*)0xCC008000 = (s8)v;
    } else {
        *(volatile s16*)0xCC008000 = (s16)v;
    }
}
static void emitVec3(const char* base, s32 off) {
    fifoF(*(f32*)(base + off));
    fifoF(*(f32*)(base + off + 4));
    fifoF(*(f32*)(base + off + 8));
}
static void emitVec2(const char* base, s32 off) {
    fifoF(*(f32*)(base + off));
    fifoF(*(f32*)(base + off + 4));
}
// out = M[ref->unk24[bonePos * stride]] * v, no translation.
static void emitBone(Self* a, Ref* ref, s32 stride, const char* vec, s32 bonePos) {
    Vec3* v = (Vec3*)vec;
    u8 bi = ref->unk24[bonePos * stride];
    f32* m = a->unk50 + bi * 16;
    fifoF(m[0] * v->unk0 + m[4] * v->unk4 + m[8] * v->unk8);
    fifoF(m[1] * v->unk0 + m[5] * v->unk4 + m[9] * v->unk8);
    fifoF(m[2] * v->unk0 + m[6] * v->unk4 + m[10] * v->unk8);
}

// One streamed vertex: pos, normal group, colour, tex0; each group falls
// back to a single byte/halfword write of `fallback` when !has.
static void emitStreamed(s32 has, s32 byteMode, u32 fmt, const char* pos,
                         const char* nrmA, const char* nrmB, const char* nrmC,
                         const char* color, const char* tex0, s32 off12,
                         s32 fallback) {
    if ((fmt & 1) != 0) {
        if (has != 0) {
            emitVec3(pos, off12);
        } else {
            fifoFall(fallback, byteMode);
        }
    }
    if ((fmt & 0x102) != 0) {
        if (has != 0) {
            emitVec3(nrmA, off12);
            if ((fmt & 0x100) != 0) {
                emitVec3(nrmB, off12);
                emitVec3(nrmC, off12);
            }
        } else {
            fifoFall(fallback, byteMode);
        }
    }
    if ((fmt & 4) != 0) {
        if (has != 0) {
            fifoF(*(f32*)(color + fallback * 4));
        } else {
            fifoFall(fallback, byteMode);
        }
    }
    if ((fmt & 8) != 0) {
        if (has != 0) {
            emitVec2(tex0, fallback * 8);
        } else {
            fifoFall(fallback, byteMode);
        }
    }
}

extern "C" void fn_800B4F90(Self* a, s32 count, s32 start, s32 mode) {
    Ref* ref;
    Stream* stream;
    char* posStream;
    char* nrmA;
    char* colorStream;
    char* tex0Stream;
    char* nrmB;
    char* nrmC;
    s32 has;
    s32 byteMode;
    u32 fmt;
    u32 flagWord;

    // Stream getters on the material ref; each reloads ref/stream, and the
    // flag-gated ones publish through the vtable slot 0x58 call.
    stream = a->unk42C->unk8;
    posStream = stream->unk0;
    if (stream->unk4 != 0) {
        (void)a->unk42C->unk0->unk58(a->unk42C);
        nrmA = a->unk42C->unk8->unk4;
    } else {
        nrmA = 0;
    }
    colorStream = a->unk42C->unk8->unk8;
    tex0Stream = a->unk42C->unk8->unk2C;
    if (a->unk42C->unk8->unk44 != 0) {
        if ((*a->unk42C->unk0->unk58(a->unk42C) & 0x400000) != 0) {
            nrmB = a->unk42C->unk8->unk4 + 0xC;
        } else {
            nrmB = 0;
        }
    } else {
        nrmB = 0;
    }
    if (a->unk42C->unk8->unk48 != 0) {
        if ((*a->unk42C->unk0->unk58(a->unk42C) & 0x800000) != 0) {
            nrmC = a->unk42C->unk8->unk4 + 0x18;
        } else {
            nrmC = 0;
        }
    } else {
        nrmC = 0;
    }

    if (count == 0) {
        return;
    }
    ref = a->unk42C;
    has = 0;
    if (a->unk448 != -1 && a->unk6AC == 0) {
        has = 1;
    }
    byteMode = ref->unkC < 0xFF;
    (void)a->vtable->unk340(a, ref->unkC);
    lbl_8023A278[2] = lbl_8023A278[2] + (f32)count;
    flagWord = a->vtable->unk340(a, (u32)(u32*)lbl_8023A278);

    if (a->unk558 != 0) {
        // Chunked quad expansion through the conversion ring buffer.
        u8 sp48buf[0x180];
        u8 sp8buf[0x40];
        Conv* conv;
        char* quadPos;
        s32 remaining;
        s32 cur;

        fn_80007024(sp48buf, (void*)&fn_800B8BC0, 0, 0xC, 0x20);
        conv = a->unk454;
        fn_800A6E3C(sp8buf, conv->unk10 + ((conv->unk8 - 1) << 6), conv->unk10);
        quadPos = a->unk42C->unk8->unk0;
        remaining = count;
        cur = start;
        while (remaining > 0) {
            s32 chunk = remaining > 0x20 ? 0x20 : remaining;
            s32 j;

            fn_800A8D9C(sp8buf, quadPos + cur * 0xC, sp48buf, chunk);
            fmt = a->unk554;
            switch (fmt) {
            case 0x1:
            case 0x5:
            case 0x41:
            case 0x45:
            case 0x81:
            case 0x85:
                for (j = 0; j < chunk; j++) {
                    Vec3* p = (Vec3*)(sp48buf + j * 0xC);
                    f32 ox;
                    f32 oy;
                    s32 withColor;

                    withColor = (fmt & 4) != 0;
                    if (fmt == 0x1 || fmt == 0x5) {
                        ox = a->unk55C;
                        oy = a->unk55C;
                    } else if (fmt == 0x41 || fmt == 0x45) {
                        f32* pair = (f32*)(a->unk42C->unk8->unk3C + (cur + j) * 8);
                        ox = pair[0];
                        oy = pair[1];
                    } else {
                        ox = *(f32*)(a->unk42C->unk8->unk3C + (cur + j) * 4);
                        oy = ox;
                    }
                    fn_8018F18C(0x98, a->unk550, 4);
                    fifoF(p->unk0 - ox);
                    fifoF(p->unk4 + oy);
                    fifoF(p->unk8);
                    if (withColor != 0) {
                        fifoFall(cur + j, byteMode);
                    }
                    fifoF(0.0f);
                    fifoF(0.0f);
                    fifoF(p->unk0 - ox);
                    fifoF(p->unk4 - oy);
                    fifoF(p->unk8);
                    if (withColor != 0) {
                        fifoFall(cur + j, byteMode);
                    }
                    fifoF(0.0f);
                    fifoF(1.0f);
                    fifoF(p->unk0 + ox);
                    fifoF(p->unk4 + oy);
                    fifoF(p->unk8);
                    if (withColor != 0) {
                        fifoFall(cur + j, byteMode);
                    }
                    fifoF(1.0f);
                    fifoF(0.0f);
                    fifoF(p->unk0 + ox);
                    fifoF(p->unk4 - oy);
                    fifoF(p->unk8);
                    if (withColor != 0) {
                        fifoFall(cur + j, byteMode);
                    }
                    fifoF(1.0f);
                    fifoF(1.0f);
                }
                break;
            default:
                break;
            }
            remaining -= chunk;
            cur += chunk;
        }
        return;
    }

    if (a->unk430 != 0) {
        // Indexed path.
        char* idxBase;
        s32 boneStride;
        s32 i;

        idxBase = a->unk430->unkC;
        fmt = a->unk554;
        boneStride = 0;
        if ((u8)flagWord != 0) {
            boneStride = (s32)((*ref->unk0->unk58(ref) >> 4) & 0xF);
        }
        if (count >= 0xFFFF) {
            count = 0xFFFE;
        }
        fn_8018F18C(mode, a->unk550, (u16)count);
        if ((fmt & 0x40000000) != 0) {
            s32 texcount = (s32)((ref->unk34 >> 3) & 7);

            for (i = 0; i < count; i++) {
                s32 g = start + i;
                s32 idx = *(u16*)(idxBase + g * 2);
                s32 k;

                if ((fmt & 0x10) != 0) {
                    emitVec3((char*)a->unk560, i * 0xC);
                } else if (has != 0) {
                    emitVec3(posStream, idx * 0xC);
                } else {
                    fifoFall(idx, byteMode);
                }
                if ((fmt & 0x102) != 0) {
                    if (has != 0) {
                        emitVec3(nrmA, idx * 0xC);
                        if ((fmt & 0x100) != 0) {
                            emitVec3(nrmB, idx * 0xC);
                            emitVec3(nrmC, idx * 0xC);
                        }
                    } else {
                        fifoFall(idx, byteMode);
                    }
                } else if ((fmt & 0x20) != 0) {
                    emitBone(a, ref, boneStride, nrmA + idx * 0xC, idx);
                } else if ((fmt & 0x200) != 0) {
                    for (k = 0; k < 3; k++) {
                        emitBone(a, ref, boneStride, nrmA + idx * 0x24 + k * 0xC, idx);
                    }
                }
                if ((fmt & 4) != 0) {
                    if (has != 0) {
                        fifoF(*(f32*)(colorStream + idx * 4));
                    } else {
                        fifoFall(idx, byteMode);
                    }
                }
                for (k = 0; k < texcount; k++) {
                    if (has != 0) {
                        char* tp = *(char**)((char*)ref->unk8 + (k + 0xB) * 4);
                        emitVec2(tp, idx * 8);
                    } else {
                        fifoFall(idx, byteMode);
                    }
                }
            }
            return;
        }
        switch (fmt & 0xBFFFFFFF) {
        case 0x1:
        case 0x3:
        case 0x5:
        case 0x7:
        case 0x9:
        case 0xB:
        case 0xD:
        case 0xF:
        case 0x101:
        case 0x105:
        case 0x109:
        case 0x10D:
            for (i = 0; i < count; i++) {
                s32 idx = *(u16*)(idxBase + (start + i) * 2);
                emitStreamed(has, byteMode, fmt, posStream, nrmA, nrmB, nrmC,
                             colorStream, tex0Stream, idx * 0xC, idx);
            }
            break;
        case 0x10:
        case 0x14:
        case 0x18:
        case 0x1C:
        case 0x30:
        case 0x34:
        case 0x38:
        case 0x3C:
        case 0x210:
        case 0x214:
        case 0x218:
        case 0x21C:
            for (i = 0; i < count; i++) {
                s32 idx = *(u16*)(idxBase + (start + i) * 2);
                s32 k;

                emitVec3((char*)a->unk560, i * 0xC);
                if ((fmt & 0x200) != 0) {
                    for (k = 0; k < 3; k++) {
                        emitBone(a, ref, boneStride, nrmA + idx * 0x24 + k * 0xC, idx);
                    }
                } else if ((fmt & 0x20) != 0) {
                    emitBone(a, ref, boneStride, nrmA + idx * 0xC, idx);
                }
                if ((fmt & 4) != 0) {
                    fifoFall(idx, byteMode);
                }
                if ((fmt & 8) != 0) {
                    fifoFall(idx, byteMode);
                }
            }
            break;
        default:
            break;
        }
        return;
    }

    // Sequential path.
    {
        s32 boneStride;
        s32 i;

        if (count >= 0xFFFF) {
            count = 0xFFFE;
        }
        fmt = a->unk554;
        fn_8018F18C(mode, a->unk550, (u16)count);
        boneStride = 0;
        if ((u8)flagWord != 0) {
            boneStride = (s32)((*ref->unk0->unk58(ref) >> 4) & 0xF);
        }
        if ((fmt & 0x10) != 0) {
            s32 off = start * boneStride;

            if (a->unk564 < count) {
                a->unk564 = count;
                a->unk560 = (Vec3*)fn_8005A8B4(a)->vtbl->unkC4(a->unk560, a->unk564 * 0xC);
            }
            if (boneStride != 1) {
                fn_800B4188((Vec3*)(posStream + start * 0xC), count, a->unk50,
                            ref->unk20 + off * 4, ref->unk24 + off, boneStride, a->unk560);
            } else {
                fn_800B4284((Vec3*)(posStream + start * 0xC), count, a->unk50,
                            ref->unk24 + off, boneStride, a->unk560);
            }
        }
        if ((fmt & 0x40000000) != 0) {
            s32 texcount = (s32)((ref->unk34 >> 3) & 7);

            for (i = 0; i < count; i++) {
                s32 g = start + i;
                s32 k;

                if ((fmt & 0x10) != 0) {
                    emitVec3((char*)a->unk560, i * 0xC);
                } else if (has != 0) {
                    emitVec3(posStream, g * 0xC);
                } else {
                    fifoFall(g, byteMode);
                }
                if ((fmt & 0x102) != 0) {
                    if (has != 0) {
                        emitVec3(nrmA, g * 0xC);
                        if ((fmt & 0x100) != 0) {
                            emitVec3(nrmB, g * 0xC);
                            emitVec3(nrmC, g * 0xC);
                        }
                    } else {
                        fifoFall(g, byteMode);
                    }
                } else if ((fmt & 0x20) != 0) {
                    emitBone(a, ref, boneStride, nrmA + g * 0xC, g);
                } else if ((fmt & 0x200) != 0) {
                    for (k = 0; k < 3; k++) {
                        emitBone(a, ref, boneStride, nrmA + g * 0x24 + k * 0xC, g);
                    }
                }
                if ((fmt & 4) != 0) {
                    if (has != 0) {
                        fifoF(*(f32*)(colorStream + g * 4));
                    } else {
                        fifoFall(g, byteMode);
                    }
                }
                for (k = 0; k < texcount; k++) {
                    if (has != 0) {
                        char* tp = *(char**)((char*)ref->unk8 + (k + 0xB) * 4);
                        emitVec2(tp, g * 8);
                    } else {
                        fifoFall(g, byteMode);
                    }
                }
            }
            return;
        }
        switch (fmt & 0xBFFFFFFF) {
        case 0x1:
        case 0x3:
        case 0x5:
        case 0x7:
        case 0x9:
        case 0xB:
        case 0xD:
        case 0xF:
        case 0x101:
        case 0x105:
        case 0x109:
        case 0x10D:
            for (i = 0; i < count; i++) {
                s32 g = start + i;
                emitStreamed(has, byteMode, fmt, posStream, nrmA, nrmB, nrmC,
                             colorStream, tex0Stream, g * 0xC, g);
            }
            break;
        case 0x10:
        case 0x14:
        case 0x18:
        case 0x1C:
        case 0x30:
        case 0x34:
        case 0x38:
        case 0x3C:
        case 0x210:
        case 0x214:
        case 0x218:
        case 0x21C:
            for (i = 0; i < count; i++) {
                s32 g = start + i;
                s32 k;

                emitVec3((char*)a->unk560, i * 0xC);
                if ((fmt & 0x200) != 0) {
                    for (k = 0; k < 3; k++) {
                        emitBone(a, ref, boneStride, nrmA + g * 0x24 + k * 0xC, g);
                    }
                } else if ((fmt & 0x20) != 0) {
                    emitBone(a, ref, boneStride, nrmA + g * 0xC, g);
                }
                if ((fmt & 4) != 0) {
                    fifoFall(g, byteMode);
                }
                if ((fmt & 8) != 0) {
                    fifoFall(g, byteMode);
                }
            }
            break;
        default:
            break;
        }
    }
}
