// DOL unit .text 0x80154B50..0x80154B64: fn_80154B50 (libpng 1.0.x read side).
// fn_80154B64 (the 3960-byte transform routine, png_do_read_transformations
// shape, paired-singles code) is not carved yet and stays in the original DOL
// object. Struct layout: see png_80154224.cpp.

typedef unsigned char u8;
typedef unsigned long u32;

struct png_struct_def;
typedef png_struct_def* png_structp;

struct png_struct_def {
    u8 pad_00[0x18];
    void* read_user_transform_fn;  // 0x18
    u8 pad_1c[0x30 - 0x1C];
    u32 transformations;           // 0x30
};

extern "C" {

// Sets the read user transform callback and its transformation bit (oris 0x10).
void fn_80154B50(png_structp png, void* fn) {
    png->transformations |= 0x100000;
    png->read_user_transform_fn = fn;
}

}  // extern "C"
