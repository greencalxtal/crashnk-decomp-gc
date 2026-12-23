// REL unit .text 0x1A03F0..0x1A05D8:
//   fn_1_1A03F0(arg0, arg1): arg0+8 = fn_1_1B0520(arg1); copies 0xC bytes
//     from the cursor at arg1+0xC to arg0+0xC (cursor += 0xC), then 4 bytes
//     to arg0+0x18 (cursor += 4).
//   fn_1_1A0468(arg0, arg1): releases the sub-object at arg0+8 (vtable
//     chain at its +8, then the owned +4 object chosen by the kind at
//     +0x0C), installs the base vtable at +0 and, for a positive size
//     argument, frees the allocation. Returns arg0.
//   fn_1_1A0578(arg0): 1 when arg0+8 is null or fn_1_1B06CC(arg0+8,
//     fn_1_1A23AC()) returns nonzero, else 0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;

extern "C" {
extern char lbl_1_data_24810[];
extern char lbl_1_data_2481C[];
extern char lbl_1_data_24828[];
extern char lbl_1_data_24838[];
extern char lbl_1_data_24848[];

void* fn_1_1B0520(void* a);
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
void fn_80006E00(void* a);
void* fn_1_1A23AC();
u8 fn_1_1B06CC(void* a, void* b);
void* memcpy(void* dst, const void* src, int n);
}

struct Reader {
    u8 pad0[0xC];
    char* cursor;  // 0x0C
};

struct ObjF0 {
    u8 pad0[8];
    void* f8;  // 0x08
    u8 pad0C[0x10];
};

extern "C" void fn_1_1A03F0(ObjF0* arg0, Reader* arg1) {
    arg0->f8 = fn_1_1B0520(arg1);
    memcpy((char*)arg0 + 0xC, arg1->cursor, 0xC);
    arg1->cursor += 0xC;
    memcpy((char*)arg0 + 0x18, arg1->cursor, 4);
    arg1->cursor += 4;
}

extern "C" void* fn_1_1A0468(char* self, s16 arg) {
    if (self != 0) {
        *(void**)self = lbl_1_data_24848;
        char* p = *(char**)(self + 8);
        if (p != 0) {
            *(void**)(p + 8) = lbl_1_data_24838;
            *(void**)(p + 8) = lbl_1_data_24828;
            *(void**)(p + 8) = lbl_1_data_2481C;
            void* q = *(void**)(p + 4);
            if (q != 0) {
                switch (*(int*)(p + 0xC)) {
                case 0: fn_1_1B8DCC(q); break;
                case 1: fn_1_1B8E20(q); break;
                case 2: fn_1_1B8EB8(q); break;
                }
                *(int*)(p + 4) = 0;
            }
            *(int*)(p + 0) = 0;
            fn_1_1B8E20(p);
            *(int*)(self + 8) = 0;
        }
        if (self != 0) {
            *(void**)self = lbl_1_data_24810;
        }
        if (arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_1A0578(ObjF0* arg0) {
    s32 result = 0;
    if ((arg0->f8 == 0) || (fn_1_1B06CC(arg0->f8, fn_1_1A23AC()) != 0)) {
        result = 1;
    }
    return result;
}
