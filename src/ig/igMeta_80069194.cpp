// Engine unit .text 0x80069194..0x80069220: meta field registration of a class
// (equivalent, docs/EQUIVALENT.md). Arguments traced from the retail code:
// meta = *lbl_80233A40; base = lbl_801FC4F8; n = fn_80056B18(meta);
// fn_800566BC(meta, base+0x20, 1); fn_80045A94(fn_80056674(meta, n), 1);
// fn_80056738(meta, base+0x2C, base+0x30, base+0x34, n).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
typedef struct Meta Meta;
extern Meta* lbl_80233A40;
extern char lbl_801FC4F8[];
int fn_80056B18(Meta*);
void fn_800566BC(Meta*, void*, int);
int fn_80056674(Meta*, int);
void fn_80045A94(void*, int);
void fn_80056738(Meta*, void*, void*, void*, int);

void fn_80069194() {
    Meta* meta = lbl_80233A40;
    char* base = lbl_801FC4F8;
    int n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94((void*)fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
}
