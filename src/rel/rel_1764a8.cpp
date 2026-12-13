// REL unit .text 0x1764A8..0x176610 (fn_1_1764A8): initializes the
// random-state sub-object at +0x1C: installs its vtable chain
// (lbl_1_data_C10 -> lbl_1_data_BE0 -> lbl_1_data_BB0), seeds the
// 624-word state with 0x1571 filling it with the recurrence
// state[i] = i + 0x6C078965 * (state[i-1] ^ (state[i-1] >> 30)),
// clears the words at +0x9E8/+0x9EC, takes a counted handle from
// fn_80070994(0), seeds the sub-object through its slot 0xC with the
// microsecond clock from fn_1_4C3F8 divided by 1000000, and returns
// the object (releasing the handle).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct Rt {
    void** vt;
    u32 rc;
    void release() {
        Rt* o = this;
        if (o != 0) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void slotC(s32 seed);   // +0x0C
    u32 seed;         // +0x04
    s32 index;        // +0x08
    u32 state[624];   // +0x0C
};

struct Obj {
    s32 f00;          // +0x00
    u32 pad04;        // +0x04
    s32 f08;          // +0x08
    u8 pad0C[0x9E8 - 0x0C];
    s32 f9E8;         // +0x9E8
    s32 f9EC;         // +0x9EC
};

extern void* lbl_1_data_C10[];
extern void* lbl_1_data_BE0[];
extern void* lbl_1_data_BB0[];
extern "C" Rt* fn_80070994(int arg);
extern "C" long long fn_1_4C3F8(void);

extern "C" Obj* fn_1_1764A8(Obj* obj, s32 arg1) {
    obj->f00 = arg1;
    Sub* sub = (Sub*)((char*)obj + 0x1C);
    obj->f08 = 0;
    ((void**)sub)[0] = lbl_1_data_C10;
    ((void**)sub)[0] = lbl_1_data_BE0;
    ((void**)sub)[0] = lbl_1_data_BB0;
    sub->seed = 0x1571;
    sub->state[0] = 0x1571;
    sub->index = 1;
    while (sub->index < 0x270) {
        u32 prev = sub->state[sub->index - 1];
        sub->state[sub->index] = sub->index + 0x6C078965 * (prev ^ (prev >> 30));
        sub->index++;
    }
    obj->f9E8 = 0;
    obj->f9EC = 0;
    Rt* handle = 0;
    if (handle != 0) {
        handle->release();
    }
    handle = fn_80070994(0);
    s32 seed = (s32)(fn_1_4C3F8() / 1000000);
    sub->slotC(seed);
    if (handle != 0) {
        handle->release();
    }
    handle = 0;
    if (handle != 0) {
        handle->release();
    }
    return obj;
}
