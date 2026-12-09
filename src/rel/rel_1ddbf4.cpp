// REL unit .text 0x1DDBF4..0x1DDCDC (GUI list tick, from tu_1dd184).
//
// Advances two floats of every node of a circular list by dt, clamps the
// active ones, and moves the expired inactive ones onto a second list.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

struct Node {
    Node* next;                     // 0x00
    Node* prev;                     // 0x04
    u8 pad08[0xC];
    f32 field14;                    // 0x14
    f32 field18;                    // 0x18
    u8 pad1C[8];
    u8 active;                      // 0x24
    u8 pad25[3];
    f32 max;                        // 0x28
};

struct Sentinel {
    Node* next;                     // 0x00
    Node* prev;                     // 0x04
};

struct Obj {
    u8 pad00[0x24];
    f32 field24;                    // 0x24
    f32 field28;                    // 0x28
    f32 field2C;                    // 0x2C
    u8 pad30[0x14];
    Sentinel head1;                 // 0x44
    Sentinel head2;                 // 0x4C
    s32 pad54;                      // 0x54
    f32 field58;                    // 0x58
};

extern const f32 lbl_1_rodata_17318;

extern "C" void fn_1_1DDBF4(Obj* self, f32 dt) {
    self->field58 -= dt;
    Node* node = self->head1.next;
    Node* next = node->next;
    while (node != (Node*)&self->head1) {
        node->field18 += self->field24 * dt;
        if (node->active != 0) {
            node->field14 += self->field28 * dt;
            if (node->field14 >= node->max) {
                node->active = 0;
                node->field14 = node->max;
            }
        } else {
            node->field14 -= self->field2C * dt;
            if (node->field14 < lbl_1_rodata_17318) {
                node->prev->next = node->next;
                node->next->prev = node->prev;
                node->next = 0;
                node->prev = 0;
                node->next = self->head2.next;
                node->prev = (Node*)&self->head2;
                self->head2.next->prev = node;
                self->head2.next = node;
            }
        }
        node = next;
        next = next->next;
    }
}
