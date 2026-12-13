// REL unit .text 0x17DB44..0x17DE00:
//   fn_1_17DB44 instantiate: creates a 0x180-byte object, installs the
//     vtable chain lbl_1_data_1E2F8 -> lbl_80219D14 -> lbl_1_data_1F95C
//     in steps while clearing the deep-string member at +8, the holders
//     at +0xC/+0x10/+0x1C/+0xCC/+0xD0/+0x10C/+0x110 and constructing the
//     sub-objects at +0x64/+0x118 through fn_800A66FC, reads one word
//     at a meta-driven offset, then destroys it through
//     fn_1_17DC00(obj, 1, ctx).
//   fn_1_17DC00 destructor: walks the chain back down releasing the
//     derived holders (+0x110..+0xCC and +0x1C), the mid holders
//     (+0x10/+0xC) and the base deep string (+8), frees through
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
extern "C" void fn_800A66FC(void* sub);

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
    void** vt;          // 0x000
    u32 pad04;          // 0x004
    StrDeep m08;        // 0x008
    Holder m0C;         // 0x00C
    Holder m10;         // 0x010
    u8 pad14[8];        // 0x014
    Holder m1C;         // 0x01C
    u8 pad20[0x64 - 0x20];
    u8 sub64[0xCC - 0x64];  // 0x064: sub-object
    Holder mCC;         // 0x0CC
    Holder mD0;         // 0x0D0
    u8 padD4[0x10C - 0xD4];
    Holder m10C;        // 0x10C
    Holder m110;        // 0x110
    u8 pad114[4];       // 0x114
    u8 sub118[0x180 - 0x118];  // 0x118: sub-object
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_1_data_1F95C[];
extern void* lbl_802329D0;

extern "C" Obj* fn_1_17DC00(Obj* obj, short flag, void* ctx);

extern "C" void* fn_1_17DB44() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x180, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1E2F8;
        obj->m08.p = 0;
        obj->vt = lbl_80219D14;
        obj->m0C.ptr = 0;
        obj->m10.ptr = 0;
        obj->vt = lbl_1_data_1F95C;
        obj->m1C.ptr = 0;
        fn_800A66FC(obj->sub64);
        obj->mCC.ptr = 0;
        obj->mD0.ptr = 0;
        obj->m10C.ptr = 0;
        obj->m110.ptr = 0;
        fn_800A66FC(obj->sub118);
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_17DC00(obj, 1, lbl_802329D0);
    return result;
}

extern "C" Obj* fn_1_17DC00(Obj* obj, short flag, void* ctx) {
    (void)ctx;
    if (obj != 0) {
        obj->vt = lbl_1_data_1F95C;
        if (&obj->m110 != 0) {
            obj->m110.release();
        }
        if (&obj->m10C != 0) {
            obj->m10C.release();
        }
        if (&obj->mD0 != 0) {
            obj->mD0.release();
        }
        if (&obj->mCC != 0) {
            obj->mCC.release();
        }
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
        if (flag > 0) {
            __dl__8igObjectFPv(obj);
        }
    }
    return obj;
}
