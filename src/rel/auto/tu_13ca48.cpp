// REL unit .text 0x13CA48..0x13CBA8 (carved from auto/tu_13cbfc's neighbour).
//
// fn_1_13CA48: clears two words of a small holder (+0 null, +4 = -1).
// fn_1_13CA5C: destructor for the gob device: restores the vtable, optionally
// tears down the device-side state, then frees self when the flag is positive.
// vvFsDeviceGob_getMetaObject: allocates the 0x618-byte meta object through the
// virtual allocator slot 0x1C of self and fills in its tables.
//
// Offsets and call targets are traced from the retail disassembly. Names are
// local placeholders.

extern "C" {
extern char lbl_1_data_1B1A0[];
extern char lbl_1_data_1B114[];
extern char lbl_1_data_1B124[];
extern void* lbl_1_bss_48C04;

void fn_1_13BB68(void* p, void* parent, const char* name);
void fn_1_13BBF4(void* self, int flag);
void fn_1_14152C(void);
void fn_1_140508(void);
void fn_1_13FF3C(void);
void fn_1_13CA10(void* p);
void fn_80006E00(void* p);
void fn_80007024(void* array, void* ctor, void* dtor, unsigned int size, unsigned int count);
char* strcpy(char*, const char*);
}

extern "C" void fn_1_13CA48(int* self) {
    self[0] = 0;
    self[1] = -1;
}

extern "C" void* fn_1_13CA5C(void* self, int flag) {
    if (self != 0) {
        *(void**)((char*)self + 4) = lbl_1_data_1B1A0;
        if (*((unsigned char*)self + 0x594) != 0) {
            ((void (*)(void*))(*(void***)lbl_1_bss_48C04)[3])(lbl_1_bss_48C04);
            fn_1_14152C();
            fn_1_140508();
            fn_1_13FF3C();
        }
        fn_1_13BBF4(self, 0);
        if ((short)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void* vvFsDeviceGob_getMetaObject(void* self) {
    void* (*alloc)(void*, int) = (void* (*)(void*, int))(*(void***)self)[7];
    void* obj = alloc(self, 0x618);
    if (obj == 0) {
        return 0;
    }
    fn_1_13BB68(obj, self, lbl_1_data_1B114);
    *(void**)((char*)obj + 4) = lbl_1_data_1B1A0;
    *((char*)obj + 0x594) = 0;
    fn_80007024((char*)obj + 0x598, (void*)fn_1_13CA10, 0, 8, 0x10);
    strcpy((char*)obj + 0x38C, lbl_1_data_1B124);
    strcpy((char*)obj + 0x20C, lbl_1_data_1B124);
    return obj;
}
