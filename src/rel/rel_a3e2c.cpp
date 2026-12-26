// REL unit .text 0xA3E2C..0xA451C (13 functions + the TU's static
// initializer __sinit_rel_a3e2c_cpp at 0xA44EC, from rel/float_statics.h),
// .ctors 0x278..0x27C, .bss 0x24318..0x24324.
//
// An array of timed sequencers loaded from a parsed text source. Each one
// steps through a list of durations and toggles a set of Groups (see
// rel_a33cc.cpp) on every other frame. Type and member names are local
// placeholders: only offsets are verified from the retail code.
//
// .rodata 0x14D60..0x14D70 (0.0f, 0.001f, u32->float bias) belongs to this
// unit.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/float_statics.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

struct Source {
    Allocator* allocator;   // 0x00
};

struct Group;

struct Sequence {
    Allocator* allocator;   // 0x00
    u8 loop;                // 0x04
    s32 loopStart;          // 0x08
    u8 done;                // 0x0C
    s32 frameCount;         // 0x10
    f32* times;             // 0x14
    s32 groupCount;         // 0x18
    Group** groups;         // 0x1C
    s32 frame;              // 0x20
    f32 time;               // 0x24
};

struct SequenceList {
    Allocator* allocator;   // 0x00
    s32 count;              // 0x04
    Sequence* items;        // 0x08
};

struct Global23338 {
    u8 pad0[0x14];
    void* unk14;
};

struct Clock {
    u32 unk0;
    u32 unk4;
    u32 elapsed;            // 0x08
};

struct Global84C0 {
    u32 unk0;
    Clock* clock;           // 0x04
};

extern "C" void* lbl_1_bss_E78[];
extern "C" Global23338* lbl_1_bss_23338[];
extern "C" Global84C0* lbl_1_bss_84C0[];

extern "C" void fn_80006E00(void* ptr);
extern "C" Source* fn_1_6EE4(void* manager, const char* name);
extern "C" s32 fn_1_179780(Source* src, s32 line, s32 column);
extern "C" s32 fn_1_1796E8(Source* src);
extern "C" void fn_1_179630(Source* src, s32 arg);
extern "C" s32 fn_1_179734(Source* src);
extern "C" f32 fn_1_1798B0(Source* src, s32 line, s32 column);
extern "C" u8 fn_1_179E94(Source* src, s32 line, s32 column);
extern "C" void fn_1_179B38(Source* src, s32 line, s32 column, char* out, s32 size);
extern "C" Group* fn_1_A2378(void* manager, const char* name);
extern "C" void fn_1_A38A4(Group* group, u8 flag);

extern "C" void fn_1_A40C0(Sequence* self);
extern "C" void fn_1_A40FC(Sequence* self);
extern "C" void fn_1_A4164(Sequence* self, Allocator* allocator);
extern "C" void fn_1_A416C(Sequence* self, Source* src, int line);
extern "C" void fn_1_A4358(Sequence* self);
extern "C" void fn_1_A4374(Sequence* self);

extern "C" void* fn_1_A3E2C(SequenceList* self, Allocator* allocator) {
    self->allocator = allocator;
    self->count = 0;
    self->items = 0;
    return self;
}

extern "C" SequenceList* fn_1_A3E40(SequenceList* self, short flags) {
    if (self != 0) {
        if (self->items != 0) {
            for (s32 i = 0; i < self->count; i++) {
                fn_1_A40FC(&self->items[i]);
            }
            self->allocator->free(self->items);
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A3EDC(SequenceList* self, const char* name) {
    Source* src = fn_1_6EE4(lbl_1_bss_E78[0], name);
    if (src != 0) {
        fn_1_179780(src, 0, 0);
        s32 line = 2;
        self->count = fn_1_1796E8(src) - 2;
        self->items = (Sequence*)self->allocator->alloc(self->count * sizeof(Sequence));
        for (s32 i = 0; i < self->count; i++) {
            fn_1_A40C0(&self->items[i]);
            fn_1_A4164(&self->items[i], self->allocator);
            fn_1_A416C(&self->items[i], src, line);
            line++;
        }
        fn_1_179630(src, -1);
        src->allocator->free(src);
    }
}

extern "C" Sequence* fn_1_A3FDC(SequenceList* self, s32 index) {
    if (index >= 0 && index < self->count) {
        return &self->items[index];
    }
    return 0;
}

extern "C" void fn_1_A4008(SequenceList* self) {
    for (s32 i = 0; i < self->count; i++) {
        fn_1_A4358(&self->items[i]);
    }
}

extern "C" void fn_1_A4064(SequenceList* self) {
    for (s32 i = 0; i < self->count; i++) {
        fn_1_A4374(&self->items[i]);
    }
}

extern "C" void fn_1_A40C0(Sequence* self) {
    self->allocator = 0;
    self->loop = 1;
    self->loopStart = 0;
    self->done = 0;
    self->frameCount = 0;
    self->times = 0;
    self->groupCount = 0;
    self->groups = 0;
    self->frame = 0;
    self->time = 0.0f;
}

extern "C" void fn_1_A40FC(Sequence* self) {
    if (self->times != 0) {
        self->allocator->free(self->times);
    }
    if (self->groups != 0) {
        self->allocator->free(self->groups);
    }
}

extern "C" void fn_1_A4164(Sequence* self, Allocator* allocator) {
    self->allocator = allocator;
}

// Reads the group names in columns [first, end) of a line. Auto-inlined into
// fn_1_A416C. The retail register allocation depends on the shape used here:
// this helper with its locals declared up front, `int line` (not s32) on
// fn_1_A416C, and the `index` temporary in its duration loop. The helper's
// name is a placeholder.
static inline void LoadGroups(Sequence* self, Source* src, int line, s32 first, s32 end) {
    s32 i;
    void* manager;
    self->groupCount = end - first;
    self->groups = (Group**)self->allocator->alloc(self->groupCount * sizeof(Group*));
    manager = lbl_1_bss_23338[0]->unk14;
    for (i = first; i < end; i++) {
        char name[64];
        fn_1_179B38(src, line, i, name, 64);
        self->groups[i - first] = fn_1_A2378(manager, name);
    }
}

// A line holds: loop start, the frame durations, a negative terminator, then
// group names up to the first column flagged by fn_1_179E94.
extern "C" void fn_1_A416C(Sequence* self, Source* src, int line) {
    s32 limit;
    s32 first;
    s32 end;
    s32 i;
    self->loopStart = fn_1_179780(src, line, 0);
    self->loopStart--;
    self->loop = self->loopStart >= 0;
    for (i = 1;; i++) {
        if (fn_1_1798B0(src, line, i) < 0.0f) {
            self->frameCount = i - 1;
            break;
        }
    }
    self->times = (f32*)self->allocator->alloc(self->frameCount * sizeof(f32));
    limit = self->frameCount + 1;
    for (i = 1; i < limit; i++) {
        s32 index = i - 1;
        self->times[index] = fn_1_1798B0(src, line, i);
    }
    first = limit + 1;
    end = fn_1_179734(src);
    for (i = first; i < end; i++) {
        if (fn_1_179E94(src, line, i)) {
            end = i;
            break;
        }
    }
    LoadGroups(self, src, line, first, end);
}

extern "C" void fn_1_A433C(Sequence* self) {
    self->frame = 0;
    self->time = 0.0f;
    self->done = 0;
}

extern "C" void fn_1_A4358(Sequence* self) {
    self->frame = 0;
    self->time = 0.0f;
    self->done = 0;
}

extern "C" void fn_1_A4374(Sequence* self) {
    if (!self->done) {
        f32 delta = 0.001f * lbl_1_bss_84C0[0]->clock->elapsed;
        while (delta > 0.0f) {
            f32 remain = self->times[self->frame] - self->time;
            if (delta < remain) {
                self->time += delta;
                delta = 0.0f;
            } else {
                delta -= remain;
                self->time = 0.0f;
                self->frame++;
                if (self->frame >= self->frameCount) {
                    if (self->loop) {
                        self->frame = self->loopStart;
                    } else {
                        self->frame = self->frameCount - 1;
                        self->done = 1;
                    }
                }
            }
        }
        u8 flag = (bool)((self->frame + 1) % 2);
        for (s32 i = 0; i < self->groupCount; i++) {
            if (self->groups[i] != 0) {
                fn_1_A38A4(self->groups[i], flag);
            }
        }
    }
}
