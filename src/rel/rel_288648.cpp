// REL unit .text 0x288648..0x2886F4 region:
// fn_1_288648 calls slot 0x44 on arg0.
// fn_1_288674 toggles the word at arg0+0x68 (1 when
// it was 0), calls slot 0x10 on the sub-object at
// arg0+0x14 with arg0+0x4C + toggle*0x10, then copies
// the toggle-indexed 8-byte record at arg0+0x40 into
// +0x5C (word) and +0x60 (float), returning 1.

typedef signed int s32;
typedef float f32;

typedef void (*Slot44Fn)(void* self);
typedef void (*Slot10Fn)(void* self, void* arg);

extern "C" {
void fn_1_288648(void* arg0);
s32 fn_1_288674(void* arg0);
}

extern "C" void fn_1_288648(void* arg0) {
    ((Slot44Fn*)(*(char**)arg0))[17](arg0);
}

extern "C" s32 fn_1_288674(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* sub;
    char* rec;
    *(s32*)(arg0 + 0x68) = *(s32*)(arg0 + 0x68) == 0;
    sub = arg0 + 0x14;
    ((Slot10Fn*)(*(char**)sub))[4](
        sub, *(char**)(arg0 + 0x4C) +
                 *(s32*)(arg0 + 0x68) * 0x10);
    rec = *(char**)(arg0 + 0x40) + *(s32*)(arg0 + 0x68) * 8;
    *(s32*)(arg0 + 0x5C) = *(s32*)rec;
    *(f32*)(arg0 + 0x60) = *(f32*)(rec + 4);
    return 1;
}
