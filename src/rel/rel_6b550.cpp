// REL unit .text 0x6B550..0x6B644.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): build the two resource
// paths of a racer and hand them to the loader.
//  - fn_1_59A10 and 59B08 each map the argument to an id; the
//    first gives the character name (59C14), "chars/%s" goes to a 0x40-byte buffer and on to
//    fn_1_68BBC with the name "player" (kind 2, +0x18 bias).
//  - fn_1_59CFC gives the kart name from the second id; "karts/%s" is
//    formatted and given with the name "kart" (kind 2, +0x10 bias).
// The format and name strings are the REL .data at lbl_1_data_D130
// (+0x9DC "chars/%s", +0x9E8 "karts/%s", +0xD4 "player", +0xCC "kart").
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

extern "C" {
extern char lbl_1_data_D130[];

void* fn_1_59A10(void*);
void* fn_1_59B08(void*);
int fn_1_59C14(void*);
int fn_1_59CFC(void*);
void fn_1_13A2DC(char*, int, const char*, ...);
// Eighth argument (r10) is the callback, null here; the ninth is a stack word, 0.
int fn_1_68BBC(void*, const char*, const char*, int, int, int, int, void (*)(void*, int), int);

void fn_1_6B550(void* self, void* arg);
}

void fn_1_6B550(void* self, void* arg) {
    char charPath[0x40];
    char kartPath[0x40];

    char* data = lbl_1_data_D130;
    void* a = fn_1_59A10(arg);
    void* b = fn_1_59B08(arg);
    int charId = fn_1_59C14(a);
    fn_1_13A2DC(charPath, 0x40, data + 0x9DC, charId);
    fn_1_68BBC(self, charPath, data + 0xD4, 2, -0x18, 0, 0, 0, 0);

    int kartId = fn_1_59CFC(b);
    fn_1_13A2DC(kartPath, 0x40, data + 0x9E8, kartId);
    fn_1_68BBC(self, kartPath, data + 0xCC, 2, -0x10, 0, 0, 0, 0);
}
