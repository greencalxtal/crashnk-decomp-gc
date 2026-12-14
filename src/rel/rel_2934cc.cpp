// REL unit .text 0x2934CC..0x29355C (carved from auto/tu_2934cc):
// fn_1_2934CC calls slot 2 on the object at arg0+0x1E0;
// fn_1_2934FC transforms arg1 through the matrix at arg0+0xA0 into a
// stack vec4 with fn_1_2F1DAC and calls slot 5 on the same +0x1E0
// object with that buffer.  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).

typedef float f32;

typedef void (*Slot2Fn)(void *self);
typedef void (*Slot5Fn)(void *self, void *buf);

extern "C" {
void fn_1_2934CC(void *arg0);
void fn_1_2934FC(void *arg0, void *arg1);
void fn_1_2F1DAC(f32 *out, void *transform, void *point);

void fn_1_2934CC(void *arg0) {
    void *obj = *(void **)((char *)arg0 + 0x1E0);
    ((Slot2Fn *)(*(void **)obj))[2](obj);
}

void fn_1_2934FC(void *arg0, void *arg1) {
    f32 buf[4];
    fn_1_2F1DAC(buf, (void *)((char *)arg0 + 0xA0), arg1);
    void *obj = *(void **)((char *)arg0 + 0x1E0);
    ((Slot5Fn *)(*(void **)obj))[5](obj, buf);
}
}
