// REL unit .text 0x136B4C..0x136C2C (inside auto/tu_136a30): constructor:
// installs the vtable, builds the +0x14 subobject, appends self to the global
// singly linked list at lbl_1_bss_48BA8, stores the owner at +8 and clears the
// flags and counters at +0xC, +0x10 and +0x18.

extern "C" {
extern void* lbl_1_data_18AFC;
extern void* lbl_1_bss_48BA8;
void fn_1_138E14(char*);

void fn_1_136B4C(char* self, void* owner) {
    *(void**)self = &lbl_1_data_18AFC;
    fn_1_138E14(self + 0x14);
    char* tail = (char*)lbl_1_bss_48BA8;
    if (tail != 0) {
        while (*(char**)(tail + 4) != 0)
            tail = *(char**)(tail + 4);
        *(char**)(tail + 4) = self;
        *(void**)(self + 4) = 0;
    } else {
        lbl_1_bss_48BA8 = self;
        *(void**)(self + 4) = 0;
    }
    *(void**)(self + 8) = owner;
    *(int*)(self + 0xC) = 0;
    unsigned char b = *(unsigned char*)(self + 0x18);
    b = (b & ~0xB0u) | 0x40u;
    *(unsigned char*)(self + 0x18) = b;
    unsigned short h = *(unsigned short*)(self + 0x18);
    h &= ~0xF80u;
    *(unsigned short*)(self + 0x18) = h;
    *(int*)(self + 0x10) = 0;
}
}
