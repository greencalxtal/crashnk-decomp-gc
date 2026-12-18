// REL unit .text 0x8AC70..0x8AEB8 (carve of auto/tu_08ac70, kart physics).
//
// fn_1_8AC70 builds the surface-parameter table: it stores the key argument
// at +0, constructs 30 rows of 0x2C bytes at +4 with fn_1_8AE78 as the
// element constructor, opens physics/surfparm.csv through the global at
// lbl_1_bss_E78 (fn_1_6EE4), and fills min(rows - 4, 30) rows from data rows
// 4.. of the reader (reader column k = fn_1_1798B0(reader, row, k)): slots
// 1-3, 5-8 hold 1 - value, slots 4 and 9 hold 1 + value, slots 0 and 10 hold
// the value. The reader is closed through its virtual slot 0x2C (object at
// *reader, reader passed as the second argument).
// fn_1_8AE78 is the row constructor: 0 at slots 0-3 and 10, 1 at 4-9.
//
// Retail shapes are from `python3 scripts/lookup.py --rel 0x8AC70`. The
// reader stays in r3 between the fn_1_6EE4 result and the fn_1_179780 call
// (retail passes it as the first argument there, value 0 and column 1).
// Matching status: all instructions and calls agree; the register
// assignment of the loop variables differs (see docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct SurfParmRow {          // 0x2C bytes
    f32 v[11];                // 0x00 .. 0x28
};

struct SurfParmTable {
    s32 key;                  // 0x00: first argument
    SurfParmRow rows[30];     // 0x04
};

extern "C" {

extern void* lbl_1_bss_E78;

void fn_80007024(void* base, void (*ctor)(void*), void* dtor, u32 size, u32 count);
void* fn_1_6EE4(void* g, const char* name, void* slot);
s32 fn_1_179780(void* reader, s32 row, s32 col);
s32 fn_1_1796E8(void* reader);
f32 fn_1_1798B0(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
void fn_1_8AE78(void* p);

SurfParmTable* fn_1_8AC70(SurfParmTable* self, s32 key) {
    self->key = key;
    fn_80007024(self->rows, fn_1_8AE78, 0, 0x2C, 0x1E);

    void* reader = fn_1_6EE4(lbl_1_bss_E78, "physics/surfparm.csv", &lbl_1_bss_E78);
    fn_1_179780(reader, 0, 1);

    s32 count;
    if ((u32)(fn_1_1796E8(reader) - 4) < 0x1E) {
        count = fn_1_1796E8(reader) - 4;
    } else {
        count = 0x1E;
    }

    s32 off = 0;
    for (s32 i = 0; i < count; i++) {
        SurfParmRow* row = (SurfParmRow*)((char*)self + 4 + off);
        s32 line = i + 4;
        row->v[0] = fn_1_1798B0(reader, line, 0);
        row->v[1] = 1.0f - fn_1_1798B0(reader, line, 1);
        row->v[2] = 1.0f - fn_1_1798B0(reader, line, 2);
        row->v[3] = 1.0f - fn_1_1798B0(reader, line, 3);
        row->v[4] = 1.0f + fn_1_1798B0(reader, line, 4);
        row->v[5] = 1.0f - fn_1_1798B0(reader, line, 5);
        row->v[6] = 1.0f - fn_1_1798B0(reader, line, 6);
        row->v[7] = 1.0f - fn_1_1798B0(reader, line, 7);
        row->v[8] = 1.0f - fn_1_1798B0(reader, line, 8);
        row->v[9] = 1.0f + fn_1_1798B0(reader, line, 9);
        row->v[10] = fn_1_1798B0(reader, line, 10);
        off += 0x2C;
    }

    fn_1_179630(reader, -1);
    void* obj = *(void**)reader;
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[11])(obj, reader);
    return self;
}

void fn_1_8AE78(void* p) {
    SurfParmRow* r = (SurfParmRow*)p;
    r->v[0] = 0.0f;
    r->v[1] = 0.0f;
    r->v[2] = 0.0f;
    r->v[3] = 0.0f;
    r->v[4] = 1.0f;
    r->v[5] = 1.0f;
    r->v[6] = 1.0f;
    r->v[7] = 1.0f;
    r->v[8] = 1.0f;
    r->v[9] = 1.0f;
    r->v[10] = 0.0f;
}

}
