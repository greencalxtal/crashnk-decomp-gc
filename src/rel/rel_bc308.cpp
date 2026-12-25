// REL unit .text 0xBC308..0xBC53C (weapons: hazard/obstacle stream object).
//
// fn_1_BC308 is the constructor: base fn_1_B7600(self, a, b, 0, 0x27), vtable
// lbl_1_data_11324, stream at +0x3C created by fn_1_68E30, event id +0x40 = -1.
// fn_1_BC37C updates it: base fn_1_B769C(self), submit the vectors at +0x1C
// and +0x28 to the stream, and either create the two events
// (lbl_1_data_11304/11314) once or restart the existing one through
// fn_1_1032D0 with its id.
// fn_1_BC480 destroys it: vtable restore, stream release, event stop, base
// fn_1_B763C(self, 0), then a virtual call at slot 0x2C of the meta object's
// vtable (with self as argument, even when self is null, as retail does).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bc308.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct Meta;
struct VTable {
    char pad[0x2C];
    void (*fn2C)(Meta* meta, void* self);
};
struct Meta {
    VTable* vt;
};

extern "C" {
void fn_1_B7600(void* self, int a, int b, int c, int d);
void fn_1_B769C(void* self);
void fn_1_B763C(void* self, int a);
void* fn_1_68E30(void* pool, char* name, int a, int b);
void fn_1_69010(void* pool, void* p);
void fn_1_6C33C(void* stream, void* v);
void fn_1_6C3A8(void* stream, void* m);
void fn_1_6C4C0(void* stream);
void fn_1_6C160(void* stream, int a, int b);
void fn_1_6C0D8(void* stream);
int fn_1_1031B8(void* mgr, char* name, void* pos, int a, int b, float f1, float f2);
void fn_1_1032D0(void* mgr, int id, void* pos, int a, float f1, float f2);
void fn_1_103308(void* mgr, int id, void* obj);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_112F0[];
extern char lbl_1_data_11304[];
extern char lbl_1_data_11314[];
extern char lbl_1_data_11324[];
extern float lbl_1_rodata_15290;
extern float lbl_1_rodata_15294;

void* fn_1_BC308(void* self, int a, int b) {
    fn_1_B7600(self, a, b, 0, 0x27);
    *(void**)((char*)self + 4) = lbl_1_data_11324;
    *(u32*)((char*)self + 0x3C) = 0;
    *(int*)((char*)self + 0x40) = -1;
    *(void**)((char*)self + 0x3C) =
        fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_112F0, 0, 0);
    return self;
}

void fn_1_BC37C(void* self) {
    fn_1_B769C(self);
    fn_1_6C33C(*(void**)((char*)self + 0x3C), (char*)self + 0x1C);
    fn_1_6C3A8(*(void**)((char*)self + 0x3C), (char*)self + 0x28);
    fn_1_6C4C0(*(void**)((char*)self + 0x3C));
    fn_1_6C160(*(void**)((char*)self + 0x3C), 0, 0);
    fn_1_6C0D8(*(void**)((char*)self + 0x3C));
    int id = *(int*)((char*)self + 0x40);
    if (id == -1) {
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_11304, (char*)self + 0x1C, 0, 0,
                    lbl_1_rodata_15290, lbl_1_rodata_15294);
        *(int*)((char*)self + 0x40) =
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_11314, (char*)self + 0x1C, 0, 0,
                        lbl_1_rodata_15290, lbl_1_rodata_15294);
    } else {
        fn_1_1032D0(lbl_1_bss_43CDC, id, (char*)self + 0x1C, 0,
                    lbl_1_rodata_15290, lbl_1_rodata_15294);
    }
}

void fn_1_BC480(void* self) {
    if (self != 0) {
        *(void**)((char*)self + 4) = lbl_1_data_11324;
        if (*(void**)((char*)self + 0x3C) != 0)
            fn_1_69010(lbl_1_bss_16CB0, *(void**)((char*)self + 0x3C));
        int id = *(int*)((char*)self + 0x40);
        if (id != -1) {
            void* obj = *(void**)((char*)lbl_1_bss_43CDC + 0x294);
            bool stop = false;
            if (obj != 0 && (*(u32*)((char*)obj + 8) & 2) != 0)
                stop = true;
            if (stop)
                fn_1_103308(lbl_1_bss_43CDC, id, obj);
        }
        fn_1_B763C(self, 0);
    }
    Meta* meta = *(Meta**)self;
    meta->vt->fn2C(meta, self);
}
}
