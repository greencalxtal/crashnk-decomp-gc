// REL unit .text 0x1AE204..0x1AE9F8: array constructors. Each
// fn_1_1AE204/1AE358/1AE3F0/1AE53C/1AE69C/1AE7B0/1AE8B0(arg0, n) with
// n > 0 allocates block = fn_1_1B8D58(n * total) into *arg0, constructs
// n objects in the block after an n-word pointer array (element
// strides 0x94/0xC/0x44/0x60/0x4C/0x5C/0xD0; expanded constructor chains
// with vtable stores — mostly at object +0 — interleaved field clears,
// -0x7BA handle words and -1.0f float blocks; fn_1_1AE3F0 also copies
// three floats from lbl_80239B10 twice) and stores each object pointer
// into the pointer array.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same stores/calls in
// the same order; register allocation/scheduling differs (W7
// rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_data_24810[];
extern char lbl_1_data_24848[];
extern char lbl_1_data_24BE4[];
extern char lbl_1_data_24BF4[];
extern char lbl_1_data_24C00[];
extern char lbl_1_data_24C0C[];
extern char lbl_1_data_24C60[];
extern f32 lbl_80239B10[];
void* fn_1_1B8D58(s32 size);
void fn_800590E4(void* p);
}

static inline void subCtor(char* p) {
    *(void**)p = lbl_1_data_24810;
    *(s32*)(p + 4) = 0;
    *(void**)p = lbl_1_data_24C0C;
}

extern "C" void fn_1_1AE204(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0x98);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0x94;
            if (e != 0) {
                subCtor(e); *(s32*)(e + 8) = 0;
                subCtor(e + 0xC); *(s32*)(e + 0x14) = 0;
                subCtor(e + 0x18); *(s32*)(e + 0x20) = 0;
                subCtor(e + 0x24); *(s32*)(e + 0x2C) = 0;
                subCtor(e + 0x30); *(s32*)(e + 0x38) = 0;
                subCtor(e + 0x3C); *(s32*)(e + 0x44) = 0;
                subCtor(e + 0x48); *(s32*)(e + 0x50) = 0;
                subCtor(e + 0x54); *(s32*)(e + 0x5C) = 0;
                subCtor(e + 0x60); *(s32*)(e + 0x68) = 0;
                *(s32*)(e + 0x7C) = 0;
                *(s32*)(e + 0x80) = 0;
                *(s32*)(e + 0x84) = 0;
                *(s32*)(e + 0x88) = 0;
                *(s32*)(e + 0x6C) = -0x7BA;
                *(f32*)(e + 0x70) = -1.0f;
                *(s32*)(e + 0x74) = -1;
                *(s32*)(e + 0x78) = -1;
            }
            ((void**)block)[i] = e;
        }
    }
}

extern "C" void fn_1_1AE358(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0x10);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0xC;
            if (e != 0) {
                *(s32*)(e + 0) = 0;
                *(s32*)(e + 4) = 0;
                *(s32*)(e + 8) = 0;
            }
            ((void**)block)[i] = e;
        }
    }
}

extern "C" void fn_1_1AE3F0(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0x48);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0x44;
            if (e != 0) {
                *(void**)e = lbl_1_data_24810;
                *(s32*)(e + 4) = 0;
                *(void**)e = lbl_1_data_24848;
                *(s32*)(e + 8) = 0;
                *(s32*)(e + 0x18) = -1;
                *(void**)e = lbl_1_data_24BE4;
                *(void**)(e + 0x20) = 0;
                *(s32*)(e + 0x1C) = 0;
                {
                    void* r = *(void**)(e + 0x20);
                    if (r != 0) {
                        u32* refs = (u32*)((char*)r + 4);
                        *refs = *refs - 1;
                        if ((*refs & 0x7FFFFF) == 0) {
                            fn_800590E4(r);
                        }
                    }
                }
                *(void**)(e + 0x20) = 0;
                *(f32*)(e + 0x28) = lbl_80239B10[0];
                *(f32*)(e + 0x2C) = lbl_80239B10[1];
                *(f32*)(e + 0x30) = lbl_80239B10[2];
                *(f32*)(e + 0x34) = lbl_80239B10[0];
                *(f32*)(e + 0x38) = lbl_80239B10[1];
                *(f32*)(e + 0x3C) = lbl_80239B10[2];
                *(f32*)(e + 0x24) = 1.0f;
                *(u8*)(e + 0x40) = 0;
            }
            ((void**)block)[i] = e;
        }
    }
}

static inline void initFloatBlock8(char* e) {
    *(f32*)(e + 0x24) = -1.0f;
    *(f32*)(e + 0x28) = -1.0f;
    *(f32*)(e + 0x2C) = -1.0f;
    *(f32*)(e + 0x30) = -1.0f;
    *(f32*)(e + 0x34) = -1.0f;
    *(f32*)(e + 0x38) = -1.0f;
    *(f32*)(e + 0x3C) = -1.0f;
    *(f32*)(e + 0x40) = -1.0f;
}

extern "C" void fn_1_1AE53C(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0x64);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0x60;
            if (e != 0) {
                *(void**)e = lbl_1_data_24810;
                *(s32*)(e + 4) = 0;
                *(void**)e = lbl_1_data_24848;
                *(s32*)(e + 8) = 0;
                *(s32*)(e + 0x18) = -1;
                *(void**)e = lbl_1_data_24BF4;
                *(s32*)(e + 0x1C) = -0x7BA;
                initFloatBlock8(e);
                *(s32*)(e + 0x44) = 0;
                initFloatBlock8(e);
                *(s32*)(e + 0x1C) = -0x7BA;
                *(u8*)(e + 0x48) = 0;
                *(void**)e = lbl_1_data_24C60;
                *(s32*)(e + 0x44) = 0;
                initFloatBlock8(e);
                *(s32*)(e + 0x1C) = -0x7BA;
                *(u8*)(e + 0x48) = 0;
                *(s32*)(e + 0x4C) = -0x7BA;
                *(s32*)(e + 0x50) = -0x7BA;
                *(s32*)(e + 0x54) = -0x7BA;
                *(s32*)(e + 0x58) = -0x7BA;
                *(s32*)(e + 0x5C) = -0x7BA;
            }
            ((void**)block)[i] = e;
        }
    }
}

extern "C" void fn_1_1AE69C(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0x50);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0x4C;
            if (e != 0) {
                *(void**)e = lbl_1_data_24810;
                *(s32*)(e + 4) = 0;
                *(void**)e = lbl_1_data_24848;
                *(s32*)(e + 8) = 0;
                *(s32*)(e + 0x18) = -1;
                *(void**)e = lbl_1_data_24BF4;
                *(s32*)(e + 0x1C) = -0x7BA;
                initFloatBlock8(e);
                *(s32*)(e + 0x44) = 0;
                initFloatBlock8(e);
                *(s32*)(e + 0x1C) = -0x7BA;
                *(u8*)(e + 0x48) = 0;
            }
            ((void**)block)[i] = e;
        }
    }
}

extern "C" void fn_1_1AE7B0(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0x60);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0x5C;
            if (e != 0) {
                *(void**)e = lbl_1_data_24810;
                *(s32*)(e + 4) = 0;
                *(void**)e = lbl_1_data_24848;
                *(s32*)(e + 8) = 0;
                *(s32*)(e + 0x18) = -1;
                *(void**)e = lbl_1_data_24C00;
                *(s32*)(e + 0x48) = -0x7BA;
                *(s32*)(e + 0x50) = -0x7BA;
                *(s32*)(e + 0x48) = -0x7BA;
                *(s32*)(e + 0x50) = -0x7BA;
                *(u8*)(e + 0x1C) = 0;
                *(f32*)(e + 0x2C) = -1.0f;
                *(f32*)(e + 0x30) = -1.0f;
                *(f32*)(e + 0x34) = -1.0f;
                *(f32*)(e + 0x38) = -1.0f;
                *(f32*)(e + 0x3C) = -1.0f;
                *(s32*)(e + 0x48) = -0x7BA;
                *(s32*)(e + 0x50) = -0x7BA;
                *(f32*)(e + 0x40) = -1.0f;
                *(s32*)(e + 0x44) = -1;
                *(s32*)(e + 0x58) = 0;
            }
            ((void**)block)[i] = e;
        }
    }
}

extern "C" void fn_1_1AE8B0(s32* arg0, s32 arg1) {
    if (arg1 > 0) {
        char* block = (char*)fn_1_1B8D58(arg1 * 0xD4);
        *arg0 = (s32)(u32)block;
        for (s32 i = 0; i < arg1; i++) {
            char* e = block + arg1 * 4 + i * 0xD0;
            if (e != 0) {
                subCtor(e + 0x44); *(s32*)(e + 0x4C) = 0;
                subCtor(e + 0x50); *(s32*)(e + 0x58) = 0;
                subCtor(e + 0x5C); *(s32*)(e + 0x64) = 0;
                subCtor(e + 0x68); *(s32*)(e + 0x70) = 0;
                subCtor(e + 0x74); *(s32*)(e + 0x7C) = 0;
                subCtor(e + 0x80); *(s32*)(e + 0x88) = 0;
                subCtor(e + 0x8C); *(s32*)(e + 0x94) = 0;
                subCtor(e + 0x98); *(s32*)(e + 0xA0) = 0;
                subCtor(e + 0xA4); *(s32*)(e + 0xAC) = 0;
                *(s32*)(e + 0xB0) = -0x7BA;
                *(f32*)(e + 0xB4) = -1.0f;
                *(s32*)(e + 0xB8) = 0;
                *(s32*)(e + 0xC0) = 0;
                *(s32*)(e + 0xC8) = 0;
                *(s32*)(e + 0xCC) = 0;
            }
            ((void**)block)[i] = e;
        }
    }
}
