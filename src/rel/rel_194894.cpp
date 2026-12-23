// REL unit .text 0x194894-0x194E98 (fn_1_194894): seven name registrations on
// the owner, each fetching an object (fn_8004E1C0 then a getter), interning a
// static string at data+off through the lazy pool lbl_802333A8, assigning it,
// releasing the temporary header, setting the mode word (0,4,0x10,0x20,0x2C,
// 0x30,0x3C), finalising, registering with the owner and dropping the refcount.
// The retail "addic." name tests are always true (the names are link-time
// addresses), so the helper keeps only the non-null branch.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and refcount
// sequence; retail register allocation and the inlined body differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

struct Obj194894 {
    u32 f0;
    u32 refs;   // 0x04
    u32 f8;     // 0x08 mode word
};

extern "C" {
extern char lbl_1_data_20160[];
extern void* lbl_802333A8;
void* fn_8004E1C0();
void* fn_8001F358(void* a);
void* fn_800ADCB4(void* a);
void* fn_800AEF70(void* a);
void* fn_8003A230(void* a);
void* fn_80046988(int size);
void* fn_8004679C(void* v);
void* fn_800468DC(void* pool, void* text);
void fn_80054CEC(void* obj, void** name);
void fn_8006BD54(void* block, void* chunk);
void fn_80054E54(void* obj);
void fn_8005B9F8(void* owner, void* obj);
void fn_800590E4(void* obj);
}

static void reg194894(void* owner, Obj194894* o, char* name, u32 mode) {
    void* tmp;
    if (name != 0) {
        if (!lbl_802333A8) {
            void* v = fn_80046988(0x10);
            if (v) {
                v = fn_8004679C(v);
            }
            lbl_802333A8 = v;
        }
        tmp = fn_800468DC(lbl_802333A8, name);
        fn_80054CEC(o, &tmp);
        if (tmp) {
            u32* h = (u32*)tmp - 2;
            u32 n = h[1] - 1;
            h[1] = n;
            if (n == 0) {
                fn_8006BD54((void*)h[0], h);
            }
        }
        o->f8 = mode;
        fn_80054E54(o);
        fn_8005B9F8(owner, o);
        u32 n = o->refs - 1;
        o->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

extern "C" void fn_1_194894(void* owner) {
    char* base = lbl_1_data_20160;
    reg194894(owner, (Obj194894*)fn_8001F358(fn_8004E1C0()), base + 0xCF4, 0x00);
    reg194894(owner, (Obj194894*)fn_800ADCB4(fn_8004E1C0()), base + 0x21C, 0x04);
    reg194894(owner, (Obj194894*)fn_800AEF70(fn_8004E1C0()), base + 0x230, 0x10);
    reg194894(owner, (Obj194894*)fn_800ADCB4(fn_8004E1C0()), base + 0x228, 0x20);
    reg194894(owner, (Obj194894*)fn_8003A230(fn_8004E1C0()), base + 0xD00, 0x2C);
    reg194894(owner, (Obj194894*)fn_800ADCB4(fn_8004E1C0()), base + 0xD08, 0x30);
    reg194894(owner, (Obj194894*)fn_8001F358(fn_8004E1C0()), base + 0xD10, 0x3C);
}
