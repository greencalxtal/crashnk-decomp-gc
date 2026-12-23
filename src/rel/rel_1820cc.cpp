// REL unit .text 0x1820CC..0x182428 (fn_1_1820CC): scene cleanup walk.
// When the object is of the class at lbl_8023EBE8, walks the container
// at +0x20 backwards: for each element matching the class at
// lbl_80239550 (arg1 nonzero) or lbl_80239380 (arg1 zero) through
// fn_8005A5AC, releases its reference, removes it with
// fn_800288A4(container, index), and clears the vacated last slot.
// When the object is of the class at lbl_802408D8, walks the
// container at +0x1C backwards: for children of the EBE8 class,
// walks their +0x20 lists removing matching grandchildren through
// fn_1_E937C; for children of the 408D8 class, walks their +0x1C
// sub-lists, removing matching leaves through fn_1_E9208 and
// recursing into E9364-class sub-objects.
//
// EQUIVALENT: same calls and stores; GC/2.7 register allocation and
// loop scheduling differ in the nested walks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);
extern "C" u8 fn_8005A5AC(void* obj, void* klass);
extern "C" void fn_800288A4(void* cont, s32 index);
extern "C" void* fn_1_E9400(void* list);
extern "C" s32 fn_1_E9374(void* list);
extern "C" void fn_1_E937C(void* list, s32 index);
extern "C" void* fn_1_ECF38(void* list, s32 index);
extern "C" u32 fn_1_E9188(void* sub);
extern "C" void* fn_1_E9180(void* sub);
extern "C" void* fn_1_E9350(void* child, s32 index);
extern "C" s32 fn_1_E91FC(void* sub);
extern "C" void* fn_1_E92EC(void* sub, s32 index);
extern "C" void fn_1_E9208(void* sub, s32 index);
extern "C" s32 fn_1_E9190(void* sub);
extern "C" void* fn_1_E9438();
extern "C" void* fn_1_E9364();
extern "C" void* fn_1_182438();
extern "C" void* fn_1_182428();

extern void* lbl_80239380;
extern void* lbl_80239550;
extern void* lbl_8023EBE8;
extern void* lbl_802408D8;

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Rt {
    void** vt;
    u32 rc;
};

struct Obj {
    u8 pad00[0x1C];
    Sub* cont1C;      // +0x1C
    Sub* cont20;      // +0x20
};

extern "C" void fn_1_1820CC(Obj* obj, u8 arg1);

extern "C" void fn_1_1820CC(Obj* obj, u8 arg1) {
    if (fn_8005A5AC(obj, lbl_8023EBE8) != 0) {
        Sub* cont = obj->cont20;
        for (s32 i = cont->count - 1; i >= 0; i--) {
            void* elem = cont->items[i];
            int match = arg1 != 0 ? fn_8005A5AC(elem, lbl_80239550) != 0
                                  : fn_8005A5AC(elem, lbl_80239380) != 0;
            if (match) {
                Rt* e = (Rt*)cont->items[i];
                if (e != 0) {
                    e->rc = e->rc - 1;
                    if ((e->rc & 0x7FFFFF) == 0) {
                        fn_800590E4(e);
                    }
                }
                fn_800288A4(cont, i);
                cont->items[cont->count] = 0;
            }
        }
    }
    if (fn_8005A5AC(obj, lbl_802408D8) != 0) {
        s32 count = obj->cont1C != 0 ? obj->cont1C->count : 0;
        for (s32 j = count - 1; j >= 0; j--) {
            u8* child = (u8*)obj->cont1C->items[j];
            if (fn_8005A5AC(child, lbl_8023EBE8) != 0) {
                void* list = fn_1_E9400(child + 0x20);
                for (s32 k = fn_1_E9374(list) - 1; k >= 0; k--) {
                    list = fn_1_E9400(child + 0x20);
                    void* grandchild = fn_1_ECF38(list, k);
                    int match = arg1 != 0 ? fn_8005A5AC(grandchild, lbl_80239550) != 0
                                          : fn_8005A5AC(grandchild, lbl_80239380) != 0;
                    if (match) {
                        list = fn_1_E9400(child + 0x20);
                        fn_1_E937C(list, k);
                    }
                }
            }
            if (fn_8005A5AC(child, lbl_802408D8) != 0) {
                s32 count2 = 0;
                if (fn_1_E9188(child + 0x1C) != 0) {
                    count2 = fn_1_E9374(fn_1_E9180(child + 0x1C));
                }
                for (s32 m = count2 - 1; m >= 0; m--) {
                    void* sub = fn_1_E9350(child, m);
                    if (fn_8005A5AC(sub, fn_1_E9438()) != 0) {
                        for (s32 n = fn_1_E91FC(sub) - 1; n >= 0; n--) {
                            void* leaf = fn_1_E92EC(sub, n);
                            int match = arg1 != 0 ? fn_8005A5AC(leaf, fn_1_182438()) != 0
                                                  : fn_8005A5AC(leaf, fn_1_182428()) != 0;
                            if (match) {
                                fn_1_E9208(sub, n);
                            }
                        }
                    }
                    if (fn_8005A5AC(sub, fn_1_E9364()) != 0) {
                        for (s32 o = fn_1_E9190(sub) - 1; o >= 0; o--) {
                            fn_1_1820CC((Obj*)fn_1_E9350(sub, o), arg1);
                        }
                    }
                }
            }
        }
    }
}
