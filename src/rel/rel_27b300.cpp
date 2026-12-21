// REL unit .text 0x27B300..0x27B324 (three 12-byte accessors, no .ctors or
// .bss). Retail addresses are the REL offsets; the card's 0x27B3FC column is
// the listing's second address column.
//
// Each accessor loads the word at +0x14 of its owner (a block pointer) and
// returns that block plus a fixed offset: fn_1_27B300 +0xF8, fn_1_27B30C +0xEC,
// fn_1_27B318 +0xC8. Retail asm (lwz r3,20(r3); addi r3,r3,K; blr). The owner
// is the object at +0x70 of the physics-side object: fn_1_2A9160, fn_1_2AAC60,
// fn_1_2AACD0 and fn_1_252AD4 pass it. Block and sub-object names are local
// placeholders; only the offsets are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Owner {
    u8 pad_00[0x14];
    u8* block_14;   // +0x14: block that holds the sub-objects
};

extern "C" {

u8* fn_1_27B300(Owner* self) {
    return self->block_14 + 0xF8;
}

u8* fn_1_27B30C(Owner* self) {
    return self->block_14 + 0xEC;
}

u8* fn_1_27B318(Owner* self) {
    return self->block_14 + 0xC8;
}

}
