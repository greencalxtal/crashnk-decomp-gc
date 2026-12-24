// DOL unit .text 0x80161AAC..0x80161FF4: libpng 1.0.x write side in main.dol:
// png_do_bgr (pngtrans.c), png_destroy_write_struct and png_write_destroy
// (pngwrite.c). Flags: cflags_zlib.

typedef unsigned char u8;
typedef unsigned long u32;

struct png_struct_def;
typedef png_struct_def* png_structp;
typedef void* png_infop;
typedef void (*png_free_ptr)(png_structp, void*);

struct png_struct_def {
    void* error_fn;          // 0x00
    void* warning_fn;        // 0x04
    void* error_ptr;         // 0x08
    u8 pad_0c[0x28];
    u8 zstream[0x38];        // 0x34 z_stream
    u8* zbuf;                // 0x6C
    u8 pad_70[0x38];
    u8* prev_row;            // 0xA8
    u8* row_buf;             // 0xAC
    u8* sub_row;             // 0xB0
    u8* up_row;              // 0xB4
    u8* avg_row;             // 0xB8
    u8* paeth_row;           // 0xBC
    u8 pad_c0[0x170 - 0xC0];
    u8* filter_heuristics[5];  // 0x170: prev_filters, weights/costs tables
    u8* time_buffer;         // 0x184
    u8 pad_188[0x190 - 0x188];
    png_free_ptr free_fn;    // 0x190
    u8 pad_194[0x1A0 - 0x194];
    int num_chunk_list;      // 0x1A0
    u8* chunk_list;          // 0x1A4
    u8 pad_1a8[0x1B8 - 0x1A8];
};

struct png_row_info {
    u32 width;       // 0x00
    u32 rowbytes;    // 0x04
    u8 color_type;   // 0x08
    u8 bit_depth;    // 0x09
};

#define PNG_COLOR_MASK_COLOR 2
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_RGB_ALPHA 6

extern "C" {

void* memset(void*, int, unsigned long);
int fn_801622BC(void*);                                        // deflateEnd
void fn_801528E0(png_structp, png_infop, u32, int);            // png_free_data
void fn_801533E4(void*, void*);                                // png_destroy_struct_2
void fn_801534D0(png_structp, void*);                          // png_free
void fn_80161EF0(png_structp);                                 // png_write_destroy

// png_do_bgr
void fn_80161AAC(png_row_info* row_info, u8* row) {
    if (row_info->color_type & PNG_COLOR_MASK_COLOR) {
        u32 row_width = row_info->width;
        u8* rp;
        u32 i;
        if (row_info->bit_depth == 8) {
            if (row_info->color_type == PNG_COLOR_TYPE_RGB) {
                for (i = 0, rp = row; i < row_width; i++, rp += 3) {
                    {
                        u8 save = rp[0];
                        rp[0] = rp[2];
                        rp[2] = save;
                    }
                }
            } else if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                for (i = 0, rp = row; i < row_width; i++, rp += 4) {
                    {
                        u8 save = rp[0];
                        rp[0] = rp[2];
                        rp[2] = save;
                    }
                }
            }
        } else if (row_info->bit_depth == 16) {
            if (row_info->color_type == PNG_COLOR_TYPE_RGB) {
                for (i = 0, rp = row; i < row_width; i++, rp += 6) {
                    {
                        u8 save = rp[0];
                        rp[0] = rp[4];
                        rp[4] = save;
                    }
                    {
                        u8 save = rp[1];
                        rp[1] = rp[5];
                        rp[5] = save;
                    }
                }
            } else if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                for (i = 0, rp = row; i < row_width; i++, rp += 8) {
                    {
                        u8 save = rp[0];
                        rp[0] = rp[4];
                        rp[4] = save;
                    }
                    {
                        u8 save = rp[1];
                        rp[1] = rp[5];
                        rp[5] = save;
                    }
                }
            }
        }
    }
}

// png_destroy_write_struct
void fn_80161E20(png_structp* png_ptr_ptr, void** info_ptr_ptr) {
    png_structp png_ptr = 0;
    void* info_ptr = 0;
    png_free_ptr free_fn = 0;

    if (png_ptr_ptr != 0) {
        png_ptr = *png_ptr_ptr;
        free_fn = png_ptr->free_fn;
    }
    if (info_ptr_ptr != 0) info_ptr = *info_ptr_ptr;

    if (info_ptr != 0) {
        fn_801528E0(png_ptr, info_ptr, 0x7fff, -1);  // PNG_FREE_ALL
        if (png_ptr->num_chunk_list) {
            fn_801534D0(png_ptr, png_ptr->chunk_list);
            png_ptr->chunk_list = 0;
            png_ptr->num_chunk_list = 0;
        }
        fn_801533E4(info_ptr, (void*)free_fn);
        *info_ptr_ptr = 0;
    }
    if (png_ptr != 0) {
        fn_80161EF0(png_ptr);
        fn_801533E4(png_ptr, (void*)free_fn);
        *png_ptr_ptr = 0;
    }
}

// png_write_destroy
void fn_80161EF0(png_structp png_ptr) {
    void* error_fn;
    void* warning_fn;
    void* error_ptr;
    png_free_ptr free_fn;

    fn_801622BC(png_ptr->zstream);
    fn_801534D0(png_ptr, png_ptr->zbuf);
    fn_801534D0(png_ptr, png_ptr->row_buf);
    fn_801534D0(png_ptr, png_ptr->prev_row);
    fn_801534D0(png_ptr, png_ptr->sub_row);
    fn_801534D0(png_ptr, png_ptr->up_row);
    fn_801534D0(png_ptr, png_ptr->avg_row);
    fn_801534D0(png_ptr, png_ptr->paeth_row);
    fn_801534D0(png_ptr, png_ptr->time_buffer);
    fn_801534D0(png_ptr, png_ptr->filter_heuristics[0]);
    fn_801534D0(png_ptr, png_ptr->filter_heuristics[1]);
    fn_801534D0(png_ptr, png_ptr->filter_heuristics[2]);
    fn_801534D0(png_ptr, png_ptr->filter_heuristics[3]);
    fn_801534D0(png_ptr, png_ptr->filter_heuristics[4]);

    error_fn = png_ptr->error_fn;
    warning_fn = png_ptr->warning_fn;
    error_ptr = png_ptr->error_ptr;
    free_fn = png_ptr->free_fn;

    memset(png_ptr, 0, sizeof(png_struct_def));

    png_ptr->error_fn = error_fn;
    png_ptr->warning_fn = warning_fn;
    png_ptr->error_ptr = error_ptr;
    png_ptr->free_fn = free_fn;
}

}  // extern "C"
