// REL unit .text 0x180EE8..0x18131C:
//   fn_1_180EE8 instantiate: creates a 0x64-byte object, installs the
//     vtable chain lbl_1_data_1E2F8 -> lbl_80219D14 -> lbl_80218990 ->
//     lbl_1_data_1F3DC in steps while clearing the deep-string member
//     at +8 and the holders at +0xC..+0x58, reads one word at a
//     meta-driven offset, then destroys it through
//     fn_1_180FB8(obj, 1, ctx).
//   fn_1_180FB8 destructor: walks the chain back down releasing the
//     derived holders in reverse (+0x58 down to +0x20), then +0x1C,
//     +0x10/+0xC and the base deep string (+8), frees through
//     __dl__8igObjectFPv when its short flag is positive, returns this.
//
// EQUIVALENT: same size and calls; the deep-string release differs by
// register choice (the StrDeep fold class, cf. rel_1db530).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);

struct RefObj {
    void* vtable;
    u32 refs;
};

// reference-counted pointer: count in the low 23 bits of +4
struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct StrDeep {
    char* p;
    void release() {
        if (p != 0) {
            char* h = p - 8;
            u32 n = *(u32*)(p - 4) - 1;
            *(u32*)(h + 4) = n;
            if (n == 0)
                fn_8006BD54(*(void**)h, (void*)h);
        }
    }
};

struct Obj {
    void** vt;          // 0x00
    u32 pad04;          // 0x04
    StrDeep m08;        // 0x08
    Holder m0C;         // 0x0C
    Holder m10;         // 0x10
    u8 pad14[8];        // 0x14
    Holder m1C;         // 0x1C
    Holder m20;         // 0x20
    u8 pad24[4];        // 0x24
    Holder m28;         // 0x28
    Holder m2C;         // 0x2C
    u8 pad30[8];        // 0x30
    Holder m38;         // 0x38
    u8 pad3C[4];        // 0x3C
    Holder m40;         // 0x40
    Holder m44;         // 0x44
    Holder m48;         // 0x48
    Holder m4C;         // 0x4C
    Holder m50;         // 0x50
    Holder m54;         // 0x54
    Holder m58;         // 0x58
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_1F3DC[];
extern void* lbl_802329D0;

extern "C" Obj* fn_1_180FB8(Obj* obj, short flag, void* ctx);

extern "C" void* fn_1_180EE8() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x64, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1E2F8;
        obj->m08.p = 0;
        obj->vt = lbl_80219D14;
        obj->m0C.ptr = 0;
        obj->m10.ptr = 0;
        obj->vt = lbl_80218990;
        obj->m1C.ptr = 0;
        obj->vt = lbl_1_data_1F3DC;
        obj->m20.ptr = 0;
        obj->m28.ptr = 0;
        obj->m2C.ptr = 0;
        obj->m38.ptr = 0;
        obj->m40.ptr = 0;
        obj->m44.ptr = 0;
        obj->m48.ptr = 0;
        obj->m4C.ptr = 0;
        obj->m50.ptr = 0;
        obj->m54.ptr = 0;
        obj->m58.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_180FB8(obj, 1, lbl_802329D0);
    return result;
}

extern "C" Obj* fn_1_180FB8(Obj* obj, short flag, void* ctx) {
    (void)ctx;
    if (obj != 0) {
        obj->vt = lbl_1_data_1F3DC;
        if (&obj->m58 != 0) {
            obj->m58.release();
        }
        if (&obj->m54 != 0) {
            obj->m54.release();
        }
        if (&obj->m50 != 0) {
            obj->m50.release();
        }
        if (&obj->m4C != 0) {
            obj->m4C.release();
        }
        if (&obj->m48 != 0) {
            obj->m48.release();
        }
        if (&obj->m44 != 0) {
            obj->m44.release();
        }
        if (&obj->m40 != 0) {
            obj->m40.release();
        }
        if (&obj->m38 != 0) {
            obj->m38.release();
        }
        if (&obj->m2C != 0) {
            obj->m2C.release();
        }
        if (&obj->m28 != 0) {
            obj->m28.release();
        }
        if (&obj->m20 != 0) {
            obj->m20.release();
        }
        if (obj != 0) {
            obj->vt = lbl_80218990;
            if (&obj->m1C != 0) {
                obj->m1C.release();
            }
            if (obj != 0) {
                obj->vt = lbl_80219D14;
                if (&obj->m10 != 0) {
                    obj->m10.release();
                }
                if (&obj->m0C != 0) {
                    obj->m0C.release();
                }
                if (obj != 0) {
                    obj->vt = lbl_1_data_1E2F8;
                    if (&obj->m08 != 0) {
                        obj->m08.release();
                    }
                }
            }
        }
        if (flag > 0) {
            __dl__8igObjectFPv(obj);
        }
    }
    return obj;
}
