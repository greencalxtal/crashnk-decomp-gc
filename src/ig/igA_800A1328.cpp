// Engine unit .text 0x800A1328..0x800A16E8: one registration sequence that
// wires the global object at lbl_80239928 to the callback tables of
// lbl_80239A88 and lbl_80239AB0, a 24-float expansion, and a 3-bit selector
// that copies one of the eight corner triples (3 functions). Reconstructed
// from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_80239928;
extern void* lbl_80239A88;
extern void* lbl_80239AB0;

void fn_800AA850();
void fn_800ACF80();
void fn_800B0BFC(void* object, void* other, void* callback);
void fn_800B0CBC(void* object, void* other, void* callback);
void fn_800B0C5C(void* object, void* other, void* callback);
void fn_800B0D1C(void* object, void* callback);
void fn_800B0D58(void* object, void* callback);
void fn_800B0D94(void* object, void* callback);
void fn_800B0DD0(void* object, void* callback);
void fn_800B0E0C(void* object, void* callback);
void fn_800B0E48(void* object, void* callback);
void fn_800B0E84(void* object, void* callback);
void fn_800B0EC0(void* object, void* callback);
void fn_800B0EFC(void* object, void* callback);

void fn_800A1A44();
void fn_800A1ACC();
void fn_800A19B0();
void fn_800A1CE8();
void fn_800A1C98();
void fn_800A1DDC();
void fn_800A20A0();
void fn_800A211C();
void fn_800A1B38();
void fn_800A1EBC();
void fn_800A2024();
void fn_800A1FA8();
void fn_800A21B8();
void fn_800A2234();
void fn_800A2254();
void fn_800A2280();
void fn_800A2298();
}

static inline void initIfNeeded(void* object, void (*init)()) {
    if (object == 0 || (*(igU32*)((char*)object + 0x24) & 4) == 0)
        init();
}

extern "C" void fn_800A1328() {
    fn_800B0BFC(lbl_80239928, lbl_80239928, (void*)fn_800A1A44);
    {
        void* object = lbl_80239928;
        initIfNeeded(lbl_80239A88, fn_800AA850);
        fn_800B0BFC(object, lbl_80239A88, (void*)fn_800A1ACC);
    }
    {
        void* object = lbl_80239928;
        initIfNeeded(lbl_80239AB0, fn_800ACF80);
        fn_800B0BFC(object, lbl_80239AB0, (void*)fn_800A19B0);
    }
    fn_800B0CBC(lbl_80239928, lbl_80239928, (void*)fn_800A1CE8);
    fn_800B0CBC(lbl_80239928, lbl_80239A88, (void*)fn_800A1C98);
    fn_800B0CBC(lbl_80239928, lbl_80239AB0, (void*)fn_800A1DDC);
    fn_800B0C5C(lbl_80239928, lbl_80239928, (void*)fn_800A20A0);
    fn_800B0C5C(lbl_80239928, lbl_80239AB0, (void*)fn_800A211C);
    fn_800B0D1C(lbl_80239928, (void*)fn_800A1B38);
    fn_800B0D94(lbl_80239928, (void*)fn_800A1EBC);
    fn_800B0D58(lbl_80239928, (void*)fn_800A2024);
    fn_800B0E0C(lbl_80239928, (void*)fn_800A1FA8);
    fn_800B0DD0(lbl_80239928, (void*)fn_800A21B8);
    fn_800B0E48(lbl_80239928, (void*)fn_800A2234);
    fn_800B0E84(lbl_80239928, (void*)fn_800A2254);
    fn_800B0EC0(lbl_80239928, (void*)fn_800A2280);
    fn_800B0EFC(lbl_80239928, (void*)fn_800A2298);
}

extern "C" void fn_800A156C(igF32* self, igF32* out) {
    igF32 a5;
    igF32 a4;
    igF32 a3;
    igF32 a2;
    igF32 a7;
    igF32 a6;
    a2 = self[2];
    a3 = self[3];
    out[0] = a2;
    a4 = self[4];
    out[1] = a3;
    a7 = self[7];
    out[2] = a4;
    a6 = self[6];
    out[3] = a2;
    a5 = self[5];
    out[4] = a3;
    out[5] = a7;
    out[6] = a2;
    out[7] = a6;
    out[8] = a4;
    out[9] = a2;
    out[10] = a6;
    out[11] = a7;
    out[12] = a5;
    out[13] = a3;
    out[14] = a4;
    out[15] = a5;
    out[16] = a3;
    out[17] = a7;
    out[18] = a5;
    out[19] = a6;
    out[20] = a4;
    out[21] = a5;
    out[22] = a6;
    out[23] = a7;
}

// Index bit 2/1/0 selects the x/y/z source among the pairs
// (self[2], self[5]), (self[3], self[6]), (self[4], self[7]).
// At optimization level 2 (retail jump-table register choice).
#pragma optimization_level 2
extern "C" void fn_800A15E8(igF32* self, igU32 index, igF32* out) {
    switch (index) {
    case 7: { igF32 a = self[2]; igF32 b = self[3]; out[0] = a; igF32 c = self[4]; out[1] = b; out[2] = c; break; }
    case 6: { igF32 a = self[2]; igF32 b = self[3]; out[0] = a; igF32 c = self[7]; out[1] = b; out[2] = c; break; }
    case 5: { igF32 a = self[2]; igF32 b = self[6]; out[0] = a; igF32 c = self[4]; out[1] = b; out[2] = c; break; }
    case 4: { igF32 a = self[2]; igF32 b = self[6]; out[0] = a; igF32 c = self[7]; out[1] = b; out[2] = c; break; }
    case 3: { igF32 a = self[5]; igF32 b = self[3]; out[0] = a; igF32 c = self[4]; out[1] = b; out[2] = c; break; }
    case 2: { igF32 a = self[5]; igF32 b = self[3]; out[0] = a; igF32 c = self[7]; out[1] = b; out[2] = c; break; }
    case 1: { igF32 a = self[5]; igF32 b = self[6]; out[0] = a; igF32 c = self[4]; out[1] = b; out[2] = c; break; }
    case 0: { igF32 a = self[5]; igF32 b = self[6]; out[0] = a; igF32 c = self[7]; out[1] = b; out[2] = c; break; }
    }
}
#pragma optimization_level 4
