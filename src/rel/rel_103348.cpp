// REL unit .text 0x103348..0x103380 (carved from auto/tu_103348).
//
// Dispatcher for a sound handle (bank index in the high 16 bits, voice in the
// low 16): calls fn_1_106E48 on the bank in the table at +0x2AC.

typedef short s16;
typedef int s32;

extern "C" {
s32 fn_1_106E48(void* bank, s16 voice);

s32 fn_1_103348(char* self, s32 handle) {
    s16 bank = (s16)(handle >> 16);
    s16 voice = (s16)handle;
    void** banks = *(void***)(self + 0x2AC);
    return fn_1_106E48(banks[bank], voice);
}
} // extern "C"
