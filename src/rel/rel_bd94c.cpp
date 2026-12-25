// REL unit .text 0xBD94C..0xBDC2C (weapons: race event stream object).
//
// fn_1_BD94C is the constructor: base fn_1_B7600(self, a, b, 4, 0x26), vtable
// lbl_1_data_11498, +0x3C = 0, +0x40 = -1.
// fn_1_BD9A0 updates it: base fn_1_B769C(self), restart the +0x40 event when
// it exists, otherwise create the +0x3C stream from the object at self+8
// (three names in lbl_1_data_11408 chosen by its +0x70/+0x71 bytes) and post
// the matching event once, then submit the +0x1C/+0x28 vectors to the stream.
// fn_1_BDB24 destroys it (vtable restore, stream release, event stop and the
// +0x71 event, base fn_1_B763C) and runs the slot-0x2C tail virtual call.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bd94c.s).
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
extern char lbl_1_data_11408[];
extern char lbl_1_data_11498[];
extern float lbl_1_rodata_152C8;
extern float lbl_1_rodata_152CC;

void* fn_1_BD94C(void* self, int a, int b) {
    fn_1_B7600(self, a, b, 4, 0x26);
    *(void**)((char*)self + 4) = lbl_1_data_11498;
    *(u32*)((char*)self + 0x3C) = 0;
    *(int*)((char*)self + 0x40) = -1;
    return self;
}

void fn_1_BD9A0(void* self) {
    fn_1_B769C(self);
    int id = *(int*)((char*)self + 0x40);
    void* obj = *(void**)((char*)self + 8);
    if (id != -1)
        fn_1_1032D0(lbl_1_bss_43CDC, id, (char*)self + 0x1C, 0,
                    lbl_1_rodata_152C8, lbl_1_rodata_152CC);
    if (*(void**)((char*)self + 0x3C) == 0) {
        char* name;
        if (*(u8*)((char*)obj + 0x70) != 0) {
            *(void**)((char*)self + 0x3C) =
                fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11408 + 0x14, 0, 0);
            name = lbl_1_data_11408 + 0x28;
        } else if (*(u8*)((char*)obj + 0x71) != 0) {
            *(void**)((char*)self + 0x3C) =
                fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11408 + 0x3C, 0, 0);
            name = lbl_1_data_11408 + 0x54;
        } else {
            *(void**)((char*)self + 0x3C) =
                fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11408 + 0x68, 0, 0);
            name = lbl_1_data_11408 + 0x7C;
        }
        if (name != 0 && *(int*)((char*)self + 0x40) == -1)
            *(int*)((char*)self + 0x40) =
                fn_1_1031B8(lbl_1_bss_43CDC, name, (char*)self + 0x1C, 0, 0,
                            lbl_1_rodata_152C8, lbl_1_rodata_152CC);
    }
    fn_1_6C33C(*(void**)((char*)self + 0x3C), (char*)self + 0x1C);
    fn_1_6C3A8(*(void**)((char*)self + 0x3C), (char*)self + 0x28);
    fn_1_6C4C0(*(void**)((char*)self + 0x3C));
    fn_1_6C160(*(void**)((char*)self + 0x3C), 0, 0);
    fn_1_6C0D8(*(void**)((char*)self + 0x3C));
}

void fn_1_BDB24(void* self) {
    if (self != 0) {
        *(void**)((char*)self + 4) = lbl_1_data_11498;
        if (*(void**)((char*)self + 0x3C) != 0)
            fn_1_69010(lbl_1_bss_16CB0, *(void**)((char*)self + 0x3C));
        int id = *(int*)((char*)self + 0x40);
        if (id != -1) {
            void* obj = *(void**)((char*)lbl_1_bss_43CDC + 0x294);
            bool stop = false;
            if (obj != 0 && (*(u32*)((char*)obj + 8) & 2) != 0)
                stop = true;
            if (stop) {
                fn_1_103308(lbl_1_bss_43CDC, id, obj);
                void* o2 = *(void**)((char*)self + 8);
                if (*(u8*)((char*)o2 + 0x71) != 0)
                    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_11408,
                                (char*)self + 0x1C, 0, 0,
                                lbl_1_rodata_152C8, lbl_1_rodata_152CC);
            }
        }
        fn_1_B763C(self, 0);
    }
    Meta* meta = *(Meta**)self;
    meta->vt->fn2C(meta, self);
}
}
