// main_rel unit .text 0xA95D0-0xA970C
// Constructor of the "delayedaction" event action (fn_1_A9710..fn_1_A9974 are
// its methods). Names are local placeholders; only offsets are verified.

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct EvtArg {
    u8 on;       // 0x00
    void* obj;   // 0x04
    s32 value;   // 0x08
};

struct Action {
    virtual void destroy();           // vtable +0x08
    virtual void v0C();
    virtual void v10();
    virtual s32 trigger(EvtArg* arg);  // vtable +0x14
};

struct Pending {
    u8 used;     // 0x00
    u32 left;    // 0x04 (ms)
    EvtArg arg;  // 0x08
};

struct DelayedAction {
    void* vtable;
    void* owner;         // 0x04
    u32 delay;           // 0x08 (ms)
    Action* action;      // 0x0C
    Pending pending[8];  // 0x10
};

typedef Action* (*ActionFactory)(void* owner, s32 x, void* reader, s32 row, s32 col);

extern "C" {
extern void* lbl_1_data_104C4[];  // base vtable
extern void* lbl_1_data_10880[];  // this class's vtable
void fn_1_A970C(void* self);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
u8 fn_1_179E94(void* reader, s32 row, s32 col);
f32 fn_1_1798B0(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
ActionFactory fn_1_A33CC(const char* name);

DelayedAction* fn_1_A95D0(DelayedAction* self, void* owner, s32 x, void* reader, s32 row, s32 col) {
    char name[0x100];
    self->vtable = lbl_1_data_104C4;
    self->vtable = lbl_1_data_10880;
    self->owner = owner;
    self->delay = 0;
    self->action = 0;
    fn_80007024(self->pending, (void*)fn_1_A970C, 0, sizeof(Pending), 8);
    for (int i = 0; i < 8; i++) {
        self->pending[i].used = 0;
        self->pending[i].left = 0;
    }
    if (!fn_1_179E94(reader, row, col)) {
        self->delay = (u32)(1000.0f * fn_1_1798B0(reader, row, col));
    }
    fn_1_179B38(reader, row, col + 1, name, sizeof(name));
    ActionFactory make = fn_1_A33CC(name);
    if (make != 0) {
        self->action = make(self->owner, x, reader, row, col + 2);
    }
    return self;
}
}
