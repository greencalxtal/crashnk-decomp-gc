// REL unit .text 0x1803E8..0x180818:
//   fn_1_1803E8 meta field setup: registers six fields from the string
//     table at lbl_1_data_1E678 (+0x964), stores each one's lazily
//     built pooled value at +0x38 of its field record (no +0x34 byte
//     stores in this variant), and names them from +0x9C8/+0x9E0/+0x9F8
//     (fields-init shape, cf. rel_1db8ec).
//   fn_1_180624 instantiate: creates a 0x24-byte object, installs
//     lbl_1_data_1F514, clears the holders at +8..+0x20, reads one word
//     at a meta-driven offset, releases the holders in reverse and
//     destroys the object.
//
// EQUIVALENT: same calls and stores; fields-init base rematerialisation
// class for fn_1_1803E8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_49828;
extern Glob* lbl_802329D0;
extern u32 lbl_8023E1C8;
extern u32 lbl_802422E8;
extern u32 lbl_80233838;
extern u32 lbl_802420A0;
extern u32 lbl_80233B00;
extern u32 lbl_80239948;
extern char lbl_1_data_1E678[];

void fn_1_1803E8() {
    void* meta = lbl_1_bss_49828;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x964, 6);
    u8* f0 = fn_80056674(meta, idx);
    if (lbl_8023E1C8 == 0)
        lbl_8023E1C8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) = lbl_8023E1C8;
    u8* f1 = fn_80056674(meta, idx + 1);
    if (lbl_802422E8 == 0)
        lbl_802422E8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_802422E8;
    u8* f2 = fn_80056674(meta, idx + 2);
    if (lbl_80233838 == 0)
        lbl_80233838 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80233838;
    u8* f3 = fn_80056674(meta, idx + 3);
    if (lbl_802420A0 == 0)
        lbl_802420A0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = lbl_802420A0;
    u8* f4 = fn_80056674(meta, idx + 4);
    if (lbl_80233B00 == 0)
        lbl_80233B00 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_80233B00;
    u8* f5 = fn_80056674(meta, idx + 5);
    if (lbl_80239948 == 0)
        lbl_80239948 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = lbl_80239948;
    fn_80056738(meta, base + 0x9C8, base + 0x9E0, base + 0x9F8, idx);
}
}

extern "C" void fn_800590E4(void* p);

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

struct Obj {
    void** vt;          // 0x00
    u32 pad04;          // 0x04
    Holder m08;         // 0x08
    Holder m0C;         // 0x0C
    Holder m10;         // 0x10
    Holder m14;         // 0x14
    Holder m18;         // 0x18
    Holder m1C;         // 0x1C
    Holder m20;         // 0x20
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1F514[];
extern void* lbl_802329D0;

extern "C" void* fn_1_180624() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1F514;
        obj->m08.ptr = 0;
        obj->m0C.ptr = 0;
        obj->m10.ptr = 0;
        obj->m14.ptr = 0;
        obj->m18.ptr = 0;
        obj->m1C.ptr = 0;
        obj->m20.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vt = lbl_1_data_1F514;
        if (&obj->m20 != 0) {
            obj->m20.release();
        }
        if (&obj->m1C != 0) {
            obj->m1C.release();
        }
        if (&obj->m18 != 0) {
            obj->m18.release();
        }
        if (&obj->m14 != 0) {
            obj->m14.release();
        }
        if (&obj->m10 != 0) {
            obj->m10.release();
        }
        if (&obj->m0C != 0) {
            obj->m0C.release();
        }
        if (&obj->m08 != 0) {
            obj->m08.release();
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
