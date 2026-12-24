// main_rel unit .text 0xFA04-0xFB60
// Track data source: blocks come from a memory image, an object or the loaded track.

struct SourceBase {
    unsigned long f0;
};
struct Source : SourceBase {
    virtual void v08();
    virtual void v0c();
    virtual int size(void* arg);
    char pad08[0xc];
    unsigned char useImage;  // +0x14
    void* object;            // +0x18
    char image[0xc];         // +0x1c
};

extern "C" {
extern void* lbl_1_bss_34B8;
extern int lbl_1_data_1FBC[13];
int fn_1_E438(void* record, int index, int* sizeOut, void** out);
int fn_1_E45C(void* record, int index, int* sizeOut, void** out);
void fn_1_464E0(void* obj, int kind);
}

extern "C" int fn_1_FA04(void* self, int index, void* arg, void** out, int* sizeOut) {
    return fn_1_E438(lbl_1_bss_34B8, index, sizeOut, out);
}

extern "C" int fn_1_FA34(Source* self, unsigned long index, void* arg, void** out, int* sizeOut) {
    if (self->useImage) {
        if (index == 0) {
            *out = self->image;
            *sizeOut = 0xc;
            return 1;
        }
        return 0;
    }
    if (self->object != 0) {
        if (index == 0) {
            *out = self->object;
            *sizeOut = self->size(arg);
            return 1;
        }
        return 0;
    }
    return fn_1_E45C(lbl_1_bss_34B8, index, sizeOut, out);
}

extern "C" void fn_1_FAE4(void* self, void* obj) {
    fn_1_464E0(obj, 7);
}

extern "C" void fn_1_FB0C(char* self, int value) {
    for (int i = 0; i < 13; i++) {
        if (value == lbl_1_data_1FBC[i]) {
            *(int*)(self + 0x10) = i;
            return;
        }
    }
}

extern "C" int fn_1_FB48(char* self) {
    return lbl_1_data_1FBC[*(int*)(self + 0x10)];
}
