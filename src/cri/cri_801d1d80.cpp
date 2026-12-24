// cri unit .text 0x801D1D80-0x801D1D90 (CRI middleware, docs/CENSUS.md).
// fn_801D1D80 loads the work pointer and compares it to zero, then returns 0.
// The compare only sets cr0 and the caller never reads it, so the load and the
// compare are dropped.

extern "C" int fn_801D1D80(void* self) {
    (void)self;
    return 0;
}
