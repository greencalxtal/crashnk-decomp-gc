// REL unit .text 0x2197C..0x219F4: destructor of an object with a
// sub-object at +0x14, two vtable stores and the usual conditional delete.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Names are local placeholders: only offsets, vtable symbols and call
// targets are verified from retail.

extern "C" char lbl_1_data_26F8[];
extern "C" char lbl_1_data_2738[];
extern "C" void fn_1_215F4(void* p, int flag);
extern "C" void fn_80006E00(void* p);

extern "C" void* fn_1_2197C(void* p, int flags) {
    if (p == 0) {
        return p;
    }
    *(void**)p = lbl_1_data_26F8;
    fn_1_215F4((char*)p + 0x14, -1);
    if (p != 0) {
        *(void**)p = lbl_1_data_2738;
    }
    if ((short)flags > 0) {
        fn_80006E00(p);
    }
    return p;
}
