// REL unit .text 0x19EE88..0x19EF7C (fn_1_19EE88): igObject instantiate.
// Allocates 0x20 bytes through __nw__8igObjectFUlP12igMemoryPool, constructs the
// vtable chain (lbl_1_data_1E2F8, lbl_1_data_240CC, lbl_1_data_25F18), reads the word at the meta-driven
// offset (*(void**)lbl_802329D0 + 0x390), then destroys the object through
// the release chain and __dl__8igObjectFPv; returns the word read.
//
// Matching (byte-for-byte).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* header);
extern char lbl_1_data_1E2F8;
extern char lbl_1_data_240CC;
extern char lbl_1_data_25F18;
extern void* lbl_802329D0;
}

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[0x4];
    void* f8;  // 0x8
};

extern "C" void* fn_1_19EE88() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = &lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = &lbl_1_data_240CC;
        o->vt = &lbl_1_data_25F18;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = &lbl_1_data_25F18;
        if (o != 0) {
            o->vt = &lbl_1_data_240CC;
            if (o != 0) {
                o->vt = &lbl_1_data_1E2F8;
                if (&o->f8 != 0) {
                        char* p = (char*)o->f8;
                        if (p != 0) {
                            u32* h = (u32*)(p - 8);
                            u32 n = h[1] - 1;
                            h[1] = n;
                            if (n == 0) fn_8006BD54((void*)h[0], (void*)h);
                        }
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
