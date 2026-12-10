// Engine unit .text 0x8006D4DC..0x8006D5F0: meta field registration of a class
// with two lazily created sub-fields. Arguments traced from the retail code:
// meta = *lbl_80233B28; base = lbl_801FC9F0; n = fn_80056B18(meta);
// fn_800566BC(meta, base+0x1C, 4); f = fn_80056674(meta, n+2);
// f->0x34 = 1; f->0x38 = lazy(lbl_80232AA0); g = fn_80056674(meta, n+3);
// g->0x38 = lazy(lbl_80232AF8);
// fn_80056738(meta, base+0x60, base+0x70, base+0x80, n).
// The lazy globals come from fn_800575B0((*(void**)lbl_802329D0)->0x34).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
typedef struct Meta Meta;
extern Meta* lbl_80233B28;
extern char lbl_801FC9F0[];
extern void* lbl_802329D0;
extern void* lbl_80232AA0;
extern void* lbl_80232AF8;
int fn_80056B18(Meta*);
void fn_800566BC(Meta*, void*, int);
int fn_80056674(Meta*, int);
void fn_80056738(Meta*, void*, void*, void*, int);
void* fn_800575B0(void*);

void fn_8006D4DC() {
    Meta* meta = lbl_80233B28;
    char* base = lbl_801FC9F0;
    int n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 4);
    char* f = (char*)fn_80056674(meta, n + 2);
    if (!lbl_80232AA0)
        lbl_80232AA0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232AA0;
    *(char*)(f + 0x34) = 1;
    char* g = (char*)fn_80056674(meta, n + 3);
    if (!lbl_80232AF8)
        lbl_80232AF8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(g + 0x38) = lbl_80232AF8;
    fn_80056738(meta, base + 0x60, base + 0x70, base + 0x80, n);
}
}
