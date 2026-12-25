// REL unit .text 0x259F98..0x25A128: fn_1_259F98 calls
// fn_1_2348C8(self), stamps lbl_1_data_357A8 and stores
// the float args at +0x1C/+0x20; fn_1_259FF4 walks
// fn_1_2AA8D8(arg1) entries through fn_1_2AA8E0(arg1,i),
// and for type-1 entries adds -self->f1C * elem fields
// (+0x60/+0x64/+0x68) into +0x80/+0x84/+0x88 and
// -self->f20 * elem fields (+0x70/+0x74/+0x78) into
// +0x90/+0x94/+0x98 for each of the *(obj+0x24) elements
// at *(obj+0x28).

typedef signed int s32;
typedef float f32;

extern char lbl_1_data_357A8[];

extern "C" {
void* fn_1_259F98(void* self, f32 f1, f32 f2);
void fn_1_259FF4(void* arg0, void* arg1);
void* fn_1_2348C8(void* self);
s32 fn_1_2AA8D8(void* list);
void* fn_1_2AA8E0(void* list, s32 index);
}

extern "C" void* fn_1_259F98(void* self_, f32 f1, f32 f2) {
    char* self = (char*)self_;
    fn_1_2348C8(self_);
    *(void**)(self + 0) = lbl_1_data_357A8;
    *(f32*)(self + 0x1C) = f1;
    *(f32*)(self + 0x20) = f2;
    return self_;
}

extern "C" void fn_1_259FF4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    s32 count = fn_1_2AA8D8(arg1);
    for (s32 i = 0; i < count; i++) {
        void* obj = fn_1_2AA8E0(arg1, i);
        if (*(s32*)((char*)obj + 0x1C) == 1) {
            obj = fn_1_2AA8E0(arg1, i);
            s32 n = *(s32*)((char*)obj + 0x24);
            if (n > 0) {
                void** arr = *(void***)((char*)obj + 0x28);
                for (s32 j = 0; j < n; j++) {
                    char* elem = (char*)arr[j];
                    f32 neg1 = -*(f32*)(arg0 + 0x1C);
                    *(f32*)(elem + 0x80) =
                        *(f32*)(elem + 0x80) + neg1 * *(f32*)(elem + 0x60);
                    *(f32*)(elem + 0x84) =
                        *(f32*)(elem + 0x84) + neg1 * *(f32*)(elem + 0x64);
                    *(f32*)(elem + 0x88) =
                        *(f32*)(elem + 0x88) + neg1 * *(f32*)(elem + 0x68);
                    f32 neg2 = -*(f32*)(arg0 + 0x20);
                    *(f32*)(elem + 0x90) =
                        *(f32*)(elem + 0x90) + neg2 * *(f32*)(elem + 0x70);
                    *(f32*)(elem + 0x94) =
                        *(f32*)(elem + 0x94) + neg2 * *(f32*)(elem + 0x74);
                    *(f32*)(elem + 0x98) =
                        *(f32*)(elem + 0x98) + neg2 * *(f32*)(elem + 0x78);
                }
            }
        }
    }
}
