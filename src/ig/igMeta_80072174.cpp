// Engine unit .text 0x80072174..0x80072200: meta field registration of a class
// (equivalent, docs/EQUIVALENT.md). Arguments traced from the retail code:
// meta = *lbl_80233D38; base = lbl_801FD9D0; n = fn_80056B18(meta);
// fn_800566BC(meta, base+0x28, 1); fn_80045A94(fn_80056674(meta, n), 1);
// fn_80056738(meta, base+0x34, base+0x38, base+0x3C, n).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
typedef struct Meta Meta;
extern Meta* lbl_80233D38;
extern char lbl_801FD9D0[];
int fn_80056B18(Meta*);
void fn_800566BC(Meta*, void*, int);
int fn_80056674(Meta*, int);
void fn_80045A94(void*, int);
void fn_80056738(Meta*, void*, void*, void*, int);

void fn_80072174() {
    Meta* meta = lbl_80233D38;
    char* base = lbl_801FD9D0;
    int n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x28, 1);
    fn_80045A94((void*)fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x34, base + 0x38, base + 0x3C, n);
}
}
