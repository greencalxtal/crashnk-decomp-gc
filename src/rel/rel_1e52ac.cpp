// REL unit .text 0x1E52AC..0x1E543C (fn_1_1E52AC): slot-0x4C notify,
// looks up the "_charMetricsList" field by name, filters it and the
// list at arg0+fieldOffset through fn_8005A5AC, derives the two
// 0.5/dimension steps from fn_8009768C results and offsets every
// 0x28-byte metrics record's four floats. Verified against the
// retail disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Metrics {
    u8 pad00[8];
    s32 f8;           // +0x08
    s32 fC;           // +0x0C
};

struct FieldObj {
    u8 pad00[8];
    s32 f8;           // +0x08
};

struct Sub20 {
    u8 pad00[0xC];
    s32 fC;           // +0x0C
};

struct Arg52 {
    u8 pad00[0x20];
    Sub20* f20;       // +0x20
};

struct RecList {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    u8* items;        // +0x10 (0x28-byte records)
};

struct Vt4C {
    u8 pad000[0x4C];
    void* (*slot4C)(void* self);               // +0x4C (getMeta)
};

extern "C" {
unsigned char fn_8005A5AC(void* object, void* meta);
void* fn_80056688(void* meta, const char* name);
Metrics* fn_8009768C(s32 a, s32 b);
extern char lbl_1_data_29BA0[];
extern void* lbl_80233850;
extern void* lbl_802425E0;
}

extern "C" void fn_1_1E52AC(Arg52* arg0) {
    void* meta = ((Vt4C*)*(void***)arg0)->slot4C(arg0);
    FieldObj* field = (FieldObj*)fn_80056688(meta, lbl_1_data_29BA0);
    if (field == 0 || fn_8005A5AC(field, lbl_80233850) == 0)
        field = 0;
    RecList* list = (RecList*)*(void**)((char*)arg0 + field->f8);
    if (list == 0 || fn_8005A5AC(list, lbl_802425E0) == 0)
        list = 0;
    Metrics* metrics1 = fn_8009768C(arg0->f20->fC, 0);
    f32 stepNeg = -0.5f / (f32)metrics1->fC;
    Metrics* metrics2 = fn_8009768C(arg0->f20->fC, 0);
    f32 stepPos = 0.5f / (f32)metrics2->f8;
    for (int i = 0; i < list->count; i++) {
        u8* rec = list->items + i * 0x28;
        *(f32*)(rec + 0x18) = *(f32*)(rec + 0x18) + stepPos;
        *(f32*)(rec + 0x1C) = *(f32*)(rec + 0x1C) + stepNeg;
        *(f32*)(rec + 0x20) = *(f32*)(rec + 0x20) + stepPos;
        *(f32*)(rec + 0x24) = *(f32*)(rec + 0x24) + stepNeg;
    }
}
