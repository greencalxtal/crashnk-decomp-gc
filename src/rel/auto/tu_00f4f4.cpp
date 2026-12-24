// main_rel unit .text 0xF4F4-0xF540
// Feed the first record of the track buffer to the player.

struct Player {
    void* owner;
    void* buffer;
};

extern "C" void* fn_1_E9D8(void* buffer, unsigned long* sizeOut);
extern "C" void fn_1_F0BC(Player* self, void* entry, int len);

extern "C" void fn_1_F4F4(Player* self) {
    unsigned long size = 0;
    void* entry = fn_1_E9D8(self->buffer, &size);
    fn_1_F0BC(self, entry, size);
}
