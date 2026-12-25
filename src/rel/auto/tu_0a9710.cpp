// main_rel unit .text 0xA9710-0xA9974
// Methods of the "delayedaction" event action (constructor fn_1_A95D0): it
// queues up to 8 triggers and forwards each one after `delay` ms. Names are
// local placeholders; only offsets and vtable slots are verified.

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Object {
    char pad[0x38];
    u32 id;  // 0x38
};

struct EvtArg {
    u8 on;       // 0x00
    Object* obj;  // 0x04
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

struct Clock {
    s32 pad[2];
    u32 dt;  // 0x08 (ms)
};
struct ClockHolder {
    s32 pad;
    Clock* clk;  // 0x04
};

extern "C" {
extern void* lbl_1_data_104C4[];  // base vtable
extern void* lbl_1_data_10880[];  // this class's vtable
extern ClockHolder* lbl_1_bss_84C0;
void fn_80006E00(void* p);

DelayedAction* fn_1_A9710(DelayedAction* self, s16 flags) {
    if (self != 0) {
        self->vtable = lbl_1_data_10880;
        self->action->destroy();
        if (self != 0) {
            self->vtable = lbl_1_data_104C4;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

s32 fn_1_A9790(DelayedAction* self, EvtArg* arg) {
    if (arg->obj == 0) return 1;
    if (!arg->on) return 1;
    int slot = -1;
    for (int i = 0; i < 8; i++) {
        if (self->pending[i].used && self->pending[i].arg.obj == arg->obj) return 1;
        if (!self->pending[i].used && slot == -1) slot = i;
    }
    if (slot == -1) return 1;
    u8 on = arg->on;
    Object* obj = arg->obj;
    s32 value = arg->value;
    self->pending[slot].used = 1;
    self->pending[slot].left = self->delay;
    self->pending[slot].arg.on = on;
    self->pending[slot].arg.obj = obj;
    self->pending[slot].arg.value = value;
    return 1;
}

void fn_1_A9858(DelayedAction* self) {
    u32 dt = lbl_1_bss_84C0->clk->dt;
    for (int i = 0; i < 8; i++) {
        if (self->pending[i].used) {
            if (dt >= self->pending[i].left) {
                self->pending[i].used = 0;
                self->pending[i].left = 0;
                self->action->trigger(&self->pending[i].arg);
            } else {
                self->pending[i].left -= dt;
            }
        }
    }
}

void fn_1_A9900(DelayedAction* self) {
    for (int i = 0; i < 8; i++) {
        self->pending[i].used = 0;
        self->pending[i].left = 0;
    }
}

void fn_1_A992C(DelayedAction* self, u32 id) {
    for (int i = 0; i < 8; i++) {
        if (self->pending[i].used && self->pending[i].arg.obj->id == id) {
            self->pending[i].used = 0;
            self->pending[i].left = 0;
        }
    }
}
}
