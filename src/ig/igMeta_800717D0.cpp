// Engine unit .text 0x800717D0..0x8007185C: meta field registration of a class
// (equivalent, docs/EQUIVALENT.md). Arguments traced from the retail code:
// meta = *lbl_80233D20; base = lbl_801FD798; n = fn_80056B18(meta);
// fn_800566BC(meta, base+0x24, 1); fn_80045A94(fn_80056674(meta, n), 1);
// fn_80056738(meta, base+0x30, base+0x34, base+0x38, n).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
typedef struct Meta Meta;
extern Meta* lbl_80233D20;
extern char lbl_801FD798[];
int fn_80056B18(Meta*);
void fn_800566BC(Meta*, void*, int);
int fn_80056674(Meta*, int);
void fn_80045A94(void*, int);
void fn_80056738(Meta*, void*, void*, void*, int);

void fn_800717D0() {
    Meta* meta = lbl_80233D20;
    char* base = lbl_801FD798;
    int n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x24, 1);
    fn_80045A94((void*)fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x30, base + 0x34, base + 0x38, n);
}
}
