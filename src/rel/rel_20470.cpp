// REL unit .text 0x20470..0x205F8 (whole auto/tu_020470).
//
// Constructor of a boot manager object (fn_1_20470, 0x188 bytes): it stores
// the owner, builds the embedded sub-objects (fn_1_22D28 on +4,
// fn_80007024 on +0x168), allocates a ring of (count + 2) 0xC-byte nodes from
// the owner's vtable slot 0x1C, links them into a circular list (each node
// points at the next and the previous one), sets the ring cursors, calls
// fn_1_22000 on the pair and finally allocates a 0x284-byte object through the
// same slot, initialised by fn_1_250E8. It returns self.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_020470.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct Node {
    Node* next; // 0x00
    Node* prev; // 0x04
    void* data; // 0x08
    Node* link; // 0x0C
    Node* ring; // 0x10
};

struct Self {
    void** owner;               // 0x000
    char pad004[0x164];         // 0x004
    char area168[0x170];        // 0x168
    char pad2D8[0x738 - 0x2D8];
    void** field738;            // 0x738
    Node* field73C;             // 0x73C
    Node* field740;             // 0x740
    Node* field744;             // 0x744
    Node* field748;             // 0x748
    u32 field74C;               // 0x74C
    u32 field750;               // 0x750
    char field754[4];           // 0x754
    char pad758[0x71EC - 0x758];
    u32 field71EC;              // 0x71EC
    u8 field71F0;               // 0x71F0
    u32 field71F4;              // 0x71F4
    void** field71F8;           // 0x71F8
    char pad71FC[4];            // 0x71FC
    u8 field7200;               // 0x7200
};

extern "C" {
void fn_1_22D28(void*);
void fn_80007024(void*, void*, void*, u32, u32);
void fn_1_22000(void*, void*, void*);
void* fn_1_250E8(void*);
extern char fn_1_218E0[];
extern char fn_1_2197C[];
}

extern "C" Self* fn_1_20470(Self* self, void** owner) {
    u32 i;
    u32 off;
    void* obj;

    self->owner = owner;
    fn_1_22D28(&self->pad004[0]);
    fn_80007024(&self->area168[0], fn_1_218E0, fn_1_2197C, 0x170, 4);
    self->field738 = owner;
    self->field750 = 8;
    self->field74C = 0;
    self->field73C = (Node*)((void* (*)(void**, u32))((void**)owner[0])[0x1C / 4])(
        owner, (self->field750 + 2) * 0xC);
    self->field748 = self->field73C;
    self->field748->next = self->field748;
    self->field748->prev = self->field748;
    self->field740 = self->field748;
    i = 1;
    off = 0xC;
    while (i < self->field750 + 2) {
        ((Node*)((u8*)self->field73C + off))->next =
            (Node*)((u8*)self->field73C + off + 0xC);
        ((Node*)((u8*)self->field73C + off))->prev =
            (Node*)((u8*)self->field73C + off - 0xC);
        off += 0xC;
        i++;
    }
    self->field73C->ring = (Node*)((u8*)self->field73C + self->field750 * 0xC + 0xC);
    *(Node**)((u8*)self->field73C + self->field750 * 0xC + 0xC) =
        (Node*)((u8*)self->field73C + 0xC);
    self->field744 = (Node*)((u8*)self->field73C + 0xC);
    fn_1_22000(&self->field754[0], self->field73C, self->field744);
    self->field71F0 = 1;
    self->field71F8 = owner;
    self->field7200 = 0;
    obj = ((void* (*)(void**, u32))((void**)owner[0])[0x1C / 4])(owner, 0x284);
    if (obj != 0)
        obj = fn_1_250E8(obj);
    self->field71F4 = (u32)obj;
    self->field71EC = 0;
    return self;
}
