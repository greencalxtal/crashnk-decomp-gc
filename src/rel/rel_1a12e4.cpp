// REL unit .text 0x1A12E4..0x1A13F0: destructor of a string/array holder.
// It installs the class vtables, walks the +4 elements (0x10 bytes each)
// with fn_1_1A0F44 until it reports 1, then releases the element storage by
// the kind at +0xC and frees the object when the flag argument is positive.
// Returns the object. EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
extern char lbl_1_data_24940[];
extern char lbl_1_data_24930[];
extern char lbl_1_data_24924[];
extern int fn_1_1A0F44(void*, int);
extern void fn_1_1B8DCC(void*);
extern void fn_1_1B8E20(void*);
extern void fn_1_1B8EB8(void*);
extern void fn_80006E00(void*);
}

extern "C" void* fn_1_1A12E4(char* self, int flag) {
    if (self != 0) {
        *(void**)(self + 8) = lbl_1_data_24940;
        for (int i = 0; i < *(int*)(self + 0x10); i++) {
            if (fn_1_1A0F44(*(char**)(self + 4) + i * 0x10, 0) == 1)
                break;
        }
        *(void**)(self + 8) = lbl_1_data_24930;
        *(void**)(self + 8) = lbl_1_data_24924;
        void* storage = *(void**)(self + 4);
        if (storage != 0) {
            switch (*(int*)(self + 0xC)) {
            case 0:
                fn_1_1B8DCC(storage);
                break;
            case 1:
                fn_1_1B8E20(storage);
                break;
            case 2:
                fn_1_1B8EB8(storage);
                break;
            }
            *(void**)(self + 4) = 0;
        }
        *(void**)(self) = 0;
    }
    if ((short)flag > 0)
        fn_80006E00(self);
    return self;
}
