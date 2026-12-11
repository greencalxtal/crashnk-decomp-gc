// REL unit .text 0x1AED28..0x1AEE34 (inside auto/tu_1ae204): releases the
// object at self+0xB8 (its base vtables, then the owned +0x04 object chosen by
// the kind at +0x0C), then the two containers at self+0xC0/+0xC8, the
// sub-object at self+0x44 and, for a positive size argument, the allocation.

extern "C" {
extern char lbl_1_data_24838[];
extern char lbl_1_data_24828[];
extern char lbl_1_data_2481C[];
void fn_1_1AF214(void* a, int b);
void fn_1_1AF19C(void* a, int b);
void fn_1_1AE9F8(void* a, int b);
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
void fn_80006E00(void* a);

void* fn_1_1AED28(char* self, short arg) {
    if (self != 0) {
        char* p = *(char**)(self + 0xB8);
        if (p != 0) {
            *(void**)(p + 0x08) = lbl_1_data_24838;
            *(void**)(p + 0x08) = lbl_1_data_24828;
            *(void**)(p + 0x08) = lbl_1_data_2481C;
            void* q = *(void**)(p + 0x04);
            if (q != 0) {
                switch (*(int*)(p + 0x0C)) {
                case 0: fn_1_1B8DCC(q); break;
                case 1: fn_1_1B8E20(q); break;
                case 2: fn_1_1B8EB8(q); break;
                }
                *(int*)(p + 0x04) = 0;
            }
            *(int*)(p + 0x00) = 0;
            fn_1_1B8E20(p);
        }
        fn_1_1AF214(self + 0xC0, *(int*)(self + 0xBC));
        fn_1_1AF19C(self + 0xC8, *(int*)(self + 0xC4));
        fn_1_1AE9F8(self + 0x44, -1);
        if (arg > 0)
            fn_80006E00(self);
    }
    return self;
}
}
