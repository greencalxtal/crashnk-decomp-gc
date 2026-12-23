// main_rel unit .text 0x2B74E4-0x2B7528: constructor of the tree builder; the
// three vtable stores are the two bases then the class itself.
extern "C" {
extern char lbl_1_data_38B58[];
extern char lbl_1_data_38B70[];
extern char lbl_1_data_38B80[];
}

struct HkBuilder {
    void* vt;   // 0x00
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

extern "C" void fn_1_2B74E4(HkBuilder* self) {
    self->vt = lbl_1_data_38B70;
    self->vt = lbl_1_data_38B80;
    self->vt = lbl_1_data_38B58;
    self->unk0C = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
}
