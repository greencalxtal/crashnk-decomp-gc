// REL unit .text 0x1F8144..0x1F82A0: meta object of vvSSSpriteMultiGroup2.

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

extern char lbl_1_data_2C110[];
extern char lbl_1_data_2C11C[];

extern "C" {
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_1F82A0();
void fn_1_1F7EFC();
void fn_1_1F82F4();
void fn_1_1F8414();

void vvSSSpriteMultiGroup2_getMetaObject(Ref* out) {
    u8* pool = lbl_1_bss_59A80;
    metaOnce(pool);
    Ref b = fn_80057240(0, pool + 0x3C4, (void*)igGroup_getMetaObject, (void*)fn_1_E9364, (void*)fn_1_1F82A0,
                        lbl_1_data_2C11C, 0x28, (void*)fn_1_1F7EFC, 0, (void*)fn_1_1F82F4,
                        (void*)fn_1_1F8414, lbl_1_data_2C110);
    *out = b;
}
}
