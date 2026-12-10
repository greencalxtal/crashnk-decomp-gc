// Engine unit .text 0x80065890..0x800658A4: context slot accessor
// (fn_80065890). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" char* lbl_802329D0;

extern "C" void* fn_80065890() {
    return *(void**)(lbl_802329D0 + 0x40);
}
