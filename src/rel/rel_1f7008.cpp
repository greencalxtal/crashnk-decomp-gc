// REL unit .text 0x1F7008..0x1F7154: meta object of vvSSSpriteGroup2List.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;

struct Rt {
    void** vt;
    u32 rc;
};
extern "C" void fn_800590E4(void* p);

// Refcounted handle: copy and assignment add a reference, the destructor
// releases it.
struct Ref {
    Rt* p;
    Ref() { p = 0; }
    Ref(const Ref& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
    }
    Ref& operator=(const Ref& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
        return *this;
    }
    ~Ref() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

extern "C" Ref fn_80057240(int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

// The file's statics (.bss 0x59A80): guard of the first registration and the
// class slots.
extern u8 lbl_1_bss_59A80[];

static inline void metaOnce(u8* b) {
    if ((s8)b[0x36E] == 0) {
        b[0x36D] = 0;
        b[0x36E] = 1;
    }
    if (b[0x36D] == 0) b[0x36D] = 1;
}

extern char lbl_1_data_2BEF8[];
extern char lbl_1_data_2BF00[];

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_1F6F48();
void fn_1_1F7154();

void vvSSSpriteGroup2List_getMetaObject(Ref* out) {
    u8* pool = lbl_1_bss_59A80;
    metaOnce(pool);
    Ref b = fn_80057240(0, pool + 0x380, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                        (void*)fn_1_1F7154, lbl_1_data_2BF00, 0x14, (void*)fn_1_1F6F48, 0, 0, 0,
                        lbl_1_data_2BEF8);
    *out = b;
}
}
