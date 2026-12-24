// main_rel unit .text 0xF664-0xF674
// Overflow flag of the player's track buffer.

extern "C" unsigned char fn_1_F664(char* self) {
    return *(*(unsigned char**)(self + 4) + 0x11958);
}
