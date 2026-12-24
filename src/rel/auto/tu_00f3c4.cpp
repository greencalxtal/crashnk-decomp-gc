// main_rel unit .text 0xF3C4-0xF408
// Restart playback: rewind the buffer and feed its first record again.

struct Player {
    void* owner;
    void* buffer;
    void* handle;
};

extern "C" void fn_1_EB08(void* buffer);
extern "C" void fn_1_F4F4(Player* self);

extern "C" void fn_1_F3C4(Player* self) {
    fn_1_EB08(self->buffer);
    if (self->handle != 0) {
        fn_1_F4F4(self);
    }
}
