// Engine unit .text 0x80066E64..0x80066E78: stores a halfword through one
// argument and a global word through another (fn_80066E64).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" unsigned int lbl_802339D8;

extern "C" void fn_80066E64(unsigned int* out, char* slot, unsigned short value) {
    *(unsigned short*)(slot + 8) = value;
    *out = lbl_802339D8;
}
