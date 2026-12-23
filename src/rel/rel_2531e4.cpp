// REL unit .text 0x2531E4..0x253FE0 (Havok physics: subspace).
//
//   fn_1_2531E4  first non-zero collection slot 0x30(arg).
//   fn_1_253268  first collection whose name matches arg.
//   fn_1_2532EC  loads a subspace from the token stream.
//   fn_1_253A20  deletes the three factory singletons.
//   fn_1_253AD0  deleting destructor.
//   fn_1_253CB4  constructor.
//   fn_1_253D54  vector<8-byte pair>::assign(first, last).

#include "global.h"

struct Deletable {
    virtual ~Deletable();
};

struct Vec {
    u32 cap;           // 0x00
    u32 size;          // 0x04
    Deletable** data;  // 0x08
};

struct Token {
    char pad0[0x10];
};

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

struct Str {
    u32 w[3];
};

struct Params {
    char pad0[0x120];
    void* f120;                // 0x120
    char pad124[4];
    u8 f128;                   // 0x128
    char* (*create)(void*);    // 0x12C
};

struct Solver {
    char pad0[0x1C];
    f32 shortFreq;  // 0x1C
    f32 longFreq;   // 0x20
    char pad24[0x10];
    u8 enabled;     // 0x34
};

struct Stream {
    char pad0[8];
    s32 version;  // 0x08
};

struct Subspace {
    void* vt;             // 0x00
    u32 memSize;          // 0x04
    char pad8[0x10];
    char name[0xC8];      // 0x18
    Token token;          // 0xE0
    Params* params;       // 0xF0
    char* resolver;       // 0xF4
    Vec collections;      // 0xF8
    Vec actions;          // 0x104
    Vec other;            // 0x110
    Deletable* disabled;  // 0x11C
    Deletable* enabled;   // 0x120
    char* world;          // 0x124
};

struct Pair8 {
    u32 a, b;
    Pair8& operator=(const Pair8& o) {
        a = o.a;
        b = o.b;
        return *this;
    }
};

struct PairVec {
    u32 cap;
    u32 size;
    Pair8* data;
};

// The unit's .bss block, addressed from one base by retail.
struct Statics {
    u32 unk0;
    f32 noFrequency;  // 0x04, "no deactivation" frequency
    u32 unk8;
    Deletable* collectionFactory;  // 0x0C
    Deletable* actionFactory;      // 0x10
    Deletable* resolverFactory;    // 0x14
};

#define VCALL(obj, off, type) (*(type)(*(char**)(obj) + (off)))

extern "C" {
extern char lbl_1_data_35414[];  // Subspace vtable
extern s32 lbl_1_data_35410;     // live subspace count
extern Statics lbl_1_bss_66898;
extern void* lbl_1_bss_66474;       // object registry
extern const f32 lbl_1_rodata_195F8;  // 0.0f
extern const f32 lbl_1_rodata_19850;  // 1.0f
extern const char lbl_1_rodata_19810[];  // "GRAVITY"
extern const char lbl_1_rodata_19818[];  // "TOLERANCE"
extern const char lbl_1_rodata_19824[];  // "HAS_DEACTIVATOR"
extern const char lbl_1_rodata_19834[];  // "DEACTIVATOR_SHORT_FREQUENCY"
extern const char lbl_1_rodata_19854[];  // "DEACTIVATOR_LONG_FREQUENCY"
extern const char lbl_1_rodata_19870[];  // "END_SUBSPACE"
extern const char lbl_1_rodata_19880[];  // "RESOLVER"
extern const char lbl_1_rodata_1988C[];  // "Unknown resolver in subspace"
extern const char lbl_1_rodata_198AC[];  // "BEGIN_COLLECTION"
extern const char lbl_1_rodata_198C0[];  // "Unknown entity collection type in subspace"
extern const char lbl_1_rodata_198EC[];  // "END_COLLECTION"
extern const char lbl_1_rodata_198FC[];  // "NO_COLLISION"
extern const char lbl_1_rodata_1990C[];  // "BEGIN_DISABLED_COLLISIONS_LIST"
extern const char lbl_1_rodata_1992C[];  // "BEGIN_ENABLED_COLLISION_GROUPS"
extern const char lbl_1_rodata_1994C[];  // "BEGIN_ACTION"
extern const char lbl_1_rodata_1995C[];  // "Unknown action type in subspace"
extern const char lbl_1_rodata_1997C[];  // "END_ACTION"
extern const char lbl_1_rodata_19988[];  // "Unexpected token importing subspace"
extern const char lbl_1_rodata_199AC[];  // "vector::assign length error\n"
extern char __files[];

int fprintf(void* stream, const char* fmt, ...);
void abort(void);

void* fn_1_236CD0(u32 size, int align);
void* fn_1_236D64(u32 size, int align);
void fn_1_236D24(void* p);
void fn_1_236F64(void* self, u32 size, int align);
int fn_1_239428(void* name, void* arg);
void fn_1_23A1C8(void* vec, void* pos, int n, void* value);
void fn_1_23A71C(void* registry, void* object);
void* fn_1_23FD1C(void* factory, Token* token, void* owner);
void* fn_1_23FDB4(void* self);
void fn_1_241DB4(void* self, Stream* in);
void* fn_1_241F74(void* self, void* owner);
void fn_1_2416E0(void* self, const char* msg, Stream* in, const char* end);
void fn_1_2417DC(const char* msg);
void fn_1_2417E0(void* self, char* name);
void fn_1_2419B0(void* self, const char* msg);
void fn_1_2419F0(void* self);
void fn_1_241A70(void* self, int flags);
void fn_1_241B54(void* self);
void fn_1_2440F8(void* self, Stream* in);
void* fn_1_2443A4(void* self, void* owner);
void* fn_1_246950(void* factory, Token* token, void* owner);
void* fn_1_2469E8(void* self);
void* fn_1_24E1BC(void* factory, Token* token, void* owner);
void* fn_1_24E254(void* self);
u8 fn_1_252604(Token* token, const char* str);  // token != str
u8 fn_1_2526B8(Token* token, const char* str);  // token == str
void fn_1_2528AC(Str* str, int flags);
void fn_1_252930(Str* out, const char* text, int n);
void fn_1_253FE0(Vec* v, int flags);
void fn_1_2557A8(Stream* in, u8* out);
void fn_1_25585C(Stream* in, Str* expected);
void fn_1_2559BC(Stream* in, Token* out);
void fn_1_255C2C(Stream* in, Vec4* out);
void fn_1_255EA8(Stream* in, f32* out);
void fn_1_255FD4(Stream* in, char* out);
void* fn_1_27AF40(void* self, f32 tolerance);
void* fn_1_2A8BA8(void* self, void* arg);
void fn_1_2AA8A4(char* world, int value);
void fn_1_2AA8AC(char* world, Vec4* gravity);
void fn_1_2AADA4(char* world, void* resolver);
void* fn_1_2AA0C4(void* self, void* arg);
void fn_1_383CC(PairVec* v);  // clear
}

// Allocator whose size is recorded at +4 before the constructor runs.
static inline void* NewSized(u32 size, int align) {
    void* p = fn_1_236D64(size, align);
    *(u32*)((char*)p + 4) = size;
    return p;
}

static inline void Expect(Stream* in, const char* text) {
    Str s;
    fn_1_252930(&s, text, 0);
    fn_1_25585C(in, &s);
    fn_1_2528AC(&s, -1);
}

static inline f32 Period(f32 frequency) {
    if (lbl_1_rodata_195F8 != frequency) {
        return lbl_1_rodata_19850 / frequency;
    }
    return lbl_1_bss_66898.noFrequency;
}

static inline void CheckEnabled(Solver* s) {
    if (s->shortFreq == lbl_1_bss_66898.noFrequency && s->longFreq == lbl_1_bss_66898.noFrequency) {
        s->enabled = 0;
    }
}

static inline void Push(Vec* v, void* item) {
    void* value = item;
    fn_1_23A1C8(v, v->data + v->size, 1, &value);
}

extern "C" {

void* fn_1_2531E4(Subspace* self, void* arg) {
    Deletable** p = self->collections.data;
    void* result = 0;
    while (p < self->collections.data + self->collections.size) {
        void* obj = *p;
        result = VCALL(obj, 0x30, void* (**)(void*, void*))(obj, arg);
        if (result != 0)
            break;
        p++;
    }
    return result;
}

void* fn_1_253268(Subspace* self, void* arg) {
    char** p = (char**)self->collections.data;
    while (p < (char**)self->collections.data + self->collections.size) {
        if (fn_1_239428(*(void**)(*p + 0x14), arg) == 0) {
            return *p;
        }
        p++;
    }
    return 0;
}

void fn_1_2532EC(Subspace* self, Stream* in) {
    Vec4 gravity __attribute__((aligned(16)));
    f32 tolerance;
    f32 shortFreq;
    f32 longFreq;
    u8 hasDeactivator;

    fn_1_255FD4(in, self->name);
    fn_1_2417E0(self, self->name);
    Expect(in, lbl_1_rodata_19810);
    fn_1_255C2C(in, &gravity);
    Expect(in, lbl_1_rodata_19818);
    fn_1_255EA8(in, &tolerance);
    if (in->version >= 0x53C) {
        Expect(in, lbl_1_rodata_19824);
        fn_1_2557A8(in, &hasDeactivator);
        if (hasDeactivator) {
            Expect(in, lbl_1_rodata_19834);
            fn_1_255EA8(in, &shortFreq);
            Expect(in, lbl_1_rodata_19854);
            fn_1_255EA8(in, &longFreq);
        }
    }

    Params* params = self->params;
    if (params->create != 0) {
        self->world = params->create(params->f120);
    } else if (params->f128 != 0) {
        void* mem = NewSized(0x90, 0xD);
        if (mem != 0) {
            mem = fn_1_2A8BA8(mem, self->params->f120);
        }
        self->world = (char*)mem;
    } else {
        void* mem = NewSized(0x90, 0xD);
        if (mem != 0) {
            mem = fn_1_2AA0C4(mem, self->params->f120);
        }
        self->world = (char*)mem;
    }
    fn_1_23A71C(lbl_1_bss_66474, self->world);
    fn_1_2AA8AC(self->world, &gravity);

    void* deactivator = NewSized(0x18, 0x13);
    if (deactivator != 0) {
        deactivator = fn_1_27AF40(deactivator, tolerance);
    }
    fn_1_23A71C(lbl_1_bss_66474, deactivator);
    *(void**)(self->world + 0x70) = deactivator;

    if (in->version >= 0x53C) {
        if (hasDeactivator) {
            Solver* solver = *(Solver**)(self->world + 0x84);
            solver->shortFreq = Period(shortFreq);
            CheckEnabled(solver);
            solver = *(Solver**)(self->world + 0x84);
            solver->longFreq = Period(longFreq);
            CheckEnabled(solver);
        } else {
            (*(Solver**)(self->world + 0x84))->enabled = 0;
        }
    }

    Expect(in, lbl_1_rodata_19880);
    fn_1_2559BC(in, &self->token);
    if (lbl_1_bss_66898.resolverFactory == 0) {
        void* mem = NewSized(0x14, 0x1A);
        if (mem != 0) {
            mem = fn_1_24E254(mem);
        }
        lbl_1_bss_66898.resolverFactory = (Deletable*)mem;
    }
    self->resolver = (char*)fn_1_24E1BC(lbl_1_bss_66898.resolverFactory, &self->token, self);
    if (self->resolver == 0) {
        fn_1_2419B0(self, lbl_1_rodata_1988C);
    } else {
        VCALL(self->resolver, 0x28, void (**)(void*, Stream*))(self->resolver, in);
        fn_1_2AADA4(self->world, *(void**)(self->resolver + 0xF4));
    }

    while (fn_1_2559BC(in, &self->token), fn_1_252604(&self->token, lbl_1_rodata_19870)) {
        u8 known = 0;
        if (fn_1_2526B8(&self->token, lbl_1_rodata_198AC)) {
            fn_1_2559BC(in, &self->token);
            if (lbl_1_bss_66898.collectionFactory == 0) {
                void* mem = NewSized(0x14, 0x1A);
                if (mem != 0) {
                    mem = fn_1_2469E8(mem);
                }
                lbl_1_bss_66898.collectionFactory = (Deletable*)mem;
            }
            char* item = (char*)fn_1_246950(lbl_1_bss_66898.collectionFactory, &self->token, self);
            if (item == 0) {
                fn_1_2416E0(self, lbl_1_rodata_198C0, in, lbl_1_rodata_198EC);
            } else {
                VCALL(item, 0x28, void (**)(void*, Stream*))(item, in);
                Push(&self->collections, item);
                void* entities = VCALL(item, 0x40, void* (**)(void*))(item);
                char* world = self->world;
                VCALL(world, 0x1C, void (**)(void*, void*, int))(world, entities, 0);
            }
            known = 1;
        }
        if (fn_1_2526B8(&self->token, lbl_1_rodata_198FC)) {
            fn_1_255FD4(in, self->name);
            fn_1_255FD4(in, self->name);
            known = 1;
        }
        if (fn_1_2526B8(&self->token, lbl_1_rodata_1990C)) {
            void* mem = NewSized(0x100, 0x1A);
            if (mem != 0) {
                mem = fn_1_2443A4(mem, self);
            }
            self->disabled = (Deletable*)mem;
            fn_1_2440F8(self->disabled, in);
            known = 1;
        }
        if (fn_1_2526B8(&self->token, lbl_1_rodata_1992C)) {
            void* mem = NewSized(0x100, 0x1A);
            if (mem != 0) {
                mem = fn_1_241F74(mem, self);
            }
            self->enabled = (Deletable*)mem;
            fn_1_241DB4(self->enabled, in);
            known = 1;
        }
        if (fn_1_2526B8(&self->token, lbl_1_rodata_1994C)) {
            fn_1_2559BC(in, &self->token);
            if (lbl_1_bss_66898.actionFactory == 0) {
                void* mem = NewSized(0x14, 0x1A);
                if (mem != 0) {
                    mem = fn_1_23FDB4(mem);
                }
                lbl_1_bss_66898.actionFactory = (Deletable*)mem;
            }
            void* action = fn_1_23FD1C(lbl_1_bss_66898.actionFactory, &self->token, self);
            if (action == 0) {
                fn_1_2416E0(self, lbl_1_rodata_1995C, in, lbl_1_rodata_1997C);
            } else {
                VCALL(action, 0x28, void (**)(void*, Stream*))(action, in);
                Push(&self->actions, action);
            }
            known = 1;
        }
        if (!known) {
            fn_1_2417DC(lbl_1_rodata_19988);
        }
    }
    fn_1_2AA8A4(self->world, 1);
}

void fn_1_253A20(void) {
    if (lbl_1_bss_66898.collectionFactory != 0) {
        delete lbl_1_bss_66898.collectionFactory;
        lbl_1_bss_66898.collectionFactory = 0;
    }
    if (lbl_1_bss_66898.actionFactory != 0) {
        delete lbl_1_bss_66898.actionFactory;
        lbl_1_bss_66898.actionFactory = 0;
    }
    if (lbl_1_bss_66898.resolverFactory != 0) {
        delete lbl_1_bss_66898.resolverFactory;
        lbl_1_bss_66898.resolverFactory = 0;
    }
}

Subspace* fn_1_253AD0(Subspace* self, s16 flags) {
    if (self != 0) {
        self->vt = lbl_1_data_35414;
        if (self->resolver != 0) {
            delete (Deletable*)self->resolver;
        }
        for (Deletable** p = self->collections.data; p < self->collections.data + self->collections.size; p++) {
            delete *p;
        }
        for (Deletable** q = self->actions.data; q < self->actions.data + self->actions.size; q++) {
            delete *q;
        }
        delete self->disabled;
        delete self->enabled;
        fn_1_253FE0(&self->other, 0);
        if (self->actions.data != 0) {
            fn_1_236D24(self->actions.data);
        }
        if (self->collections.data != 0) {
            fn_1_236D24(self->collections.data);
        }
        fn_1_241A70(self, 0);
        if (flags > 0) {
            fn_1_236F64(self, self->memSize, 0x1A);
        }
    }
    return self;
}

Subspace* fn_1_253CB4(Subspace* self, Params* params) {
    fn_1_241B54(self);
    self->vt = lbl_1_data_35414;
    self->collections.cap = 0;
    self->collections.size = 0;
    self->collections.data = 0;
    self->actions.cap = 0;
    self->actions.size = 0;
    self->actions.data = 0;
    self->other.cap = 0;
    self->other.size = 0;
    self->other.data = 0;
    fn_1_2419F0(self);
    self->params = params;
    self->world = 0;
    self->disabled = 0;
    self->enabled = 0;
    lbl_1_data_35410++;
    return self;
}

void fn_1_253D54(PairVec* v, Pair8* first, Pair8* last) {
    u32 n = last - first;
    if (n <= v->cap) {
        const u32& m = v->size < n ? v->size : n;
        Pair8* out = v->data;
        Pair8* end = out + m;
        for (; out < end; ++out, ++first) {
            *out = *first;
        }
        if (n < v->size) {
            for (Pair8* p = out; p < v->data + v->size; ++p) {
            }
            v->size = n;
        } else if (v->size < n) {
            while (first != last) {
                if (out != 0) {
                    *out = *first;
                }
                first++;
                out++;
                v->size++;
            }
        }
    } else {
        if (n > 0x1FFFFFFF) {
            fprintf(&__files[0xA0], lbl_1_rodata_199AC);
            abort();
        }
        fn_1_383CC(v);
        if (v->data != 0) {
            fn_1_236D24(v->data);
            v->data = 0;
            v->cap = 0;
        }
        v->data = (Pair8*)fn_1_236CD0(n * 8, 0xE);
        v->cap = n;
        Pair8* out = v->data;
        while (first != last) {
            if (out != 0) {
                *out = *first;
            }
            first++;
            out++;
            v->size++;
        }
    }
}

}
