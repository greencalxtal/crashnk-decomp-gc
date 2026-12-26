// main_rel unit .text 0xEF90-0xEFAC
// Constructor of the record player: keep the owner, clear the rest.

struct Player {
    void* owner;
    void* buffer;
    void* handle;
    void* stage;
    unsigned char pending;
};

extern "C" void* fn_1_EF90(Player* self, void* owner) {
    self->owner = owner;
    self->buffer = 0;
    self->handle = 0;
    self->stage = 0;
    self->pending = 0;
    return self;
}
