// DOL unit .text 0x8015362C..0x80154224: libpng 1.0.8 pngread.c, first part
// (png_create_read_struct_2 .. png_read_row; no interlace handling, no jmpbuf).
#include "png/png_priv.h"

#define PNG_ZBUF_SIZE 8192

#define Z_PARTIAL_FLUSH 1
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_STREAM_ERROR (-2)
#define Z_MEM_ERROR (-4)
#define Z_VERSION_ERROR (-6)
#define inflateInit(strm) fn_80164620((strm), "1.1.3", sizeof(png_zstream))

extern "C" {

// png_create_read_struct_2. A null user_png_ver is dereferenced by the compare
// loop before its null test, as in libpng.
png_structp fn_8015362C(const char* user_png_ver, void* error_ptr, png_error_ptr error_fn,
                        png_error_ptr warn_fn, void* mem_ptr, png_malloc_ptr malloc_fn,
                        png_free_ptr free_fn) {
    png_structp png;
    int i;

    if ((png = (png_structp)fn_80153338(PNG_STRUCT_PNG, malloc_fn)) == 0) {
        return 0;
    }
    fn_8015361C(png, mem_ptr, malloc_fn, free_fn);
    png_set_error_fn(png, error_ptr, error_fn, warn_fn);

    i = 0;
    do {
        if (user_png_ver[i] != lbl_80221888[i]) {
            png->flags |= PNG_FLAG_LIBRARY_MISMATCH;
        }
    } while (lbl_80221888[i++]);

    if (png->flags & PNG_FLAG_LIBRARY_MISMATCH) {
        if (user_png_ver == 0 || user_png_ver[0] != lbl_80221888[0] ||
            (user_png_ver[0] == '0' && user_png_ver[2] < '9')) {
            png_error(png, "Incompatible libpng version in application and library");
        }

        // 1.0.6 was not binary compatible (insertion of info->free_me)
        if (user_png_ver[4] == '6' && user_png_ver[2] == '0' && user_png_ver[0] == '1' &&
            user_png_ver[5] == '\0') {
            png_error(png, "Application must be recompiled; version 1.0.6 was incompatible");
        }
    }

    png->zbuf_size = PNG_ZBUF_SIZE;
    png->zbuf = (u8*)fn_8015342C(png, png->zbuf_size);
    png->zstream.zalloc = fn_801526AC;
    png->zstream.zfree = fn_80152728;
    png->zstream.opaque = png;

    switch (inflateInit(&png->zstream)) {
        case Z_OK:
            break;
        case Z_MEM_ERROR:
        case Z_STREAM_ERROR:
            png_error(png, "zlib memory error");
            break;
        case Z_VERSION_ERROR:
            png_error(png, "zlib version error");
            break;
        default:
            png_error(png, "Unknown zlib error");
    }

    png->zstream.next_out = png->zbuf;
    png->zstream.avail_out = png->zbuf_size;
    png_set_read_fn(png, 0, 0);
    return png;
}

// png_read_init_2
void fn_80153850(png_structp png, const char* user_png_ver, u32 png_struct_size, u32 png_info_size) {
    int i = 0;

    do {
        if (user_png_ver[i] != lbl_80221888[i]) {
            png->error_fn = 0;
            png_error(png, "Application uses deprecated png_read_init() and must be recompiled.");
        }
    } while (lbl_80221888[i++]);

    if (sizeof(png_struct) > png_struct_size || sizeof(png_info) > png_info_size) {
        png->error_fn = 0;
        png_error(png, "Application and library have different sized structs. Please recompile.");
    }

    memset(png, 0, sizeof(png_struct));

    png->zbuf_size = PNG_ZBUF_SIZE;
    png->zbuf = (u8*)fn_8015342C(png, png->zbuf_size);
    png->zstream.zalloc = fn_801526AC;
    png->zstream.zfree = fn_80152728;
    png->zstream.opaque = png;

    switch (inflateInit(&png->zstream)) {
        case Z_OK:
            break;
        case Z_MEM_ERROR:
        case Z_STREAM_ERROR:
            png_error(png, "zlib memory");
            break;
        case Z_VERSION_ERROR:
            png_error(png, "zlib version");
            break;
        default:
            png_error(png, "Unknown zlib error");
    }

    png->zstream.next_out = png->zbuf;
    png->zstream.avail_out = png->zbuf_size;
    png_set_read_fn(png, 0, 0);
}

// png_read_info
void fn_801539CC(png_structp png, png_infop info) {
    if (png->sig_bytes < 8) {
        u32 num_checked = png->sig_bytes;
        u32 num_to_check = 8 - num_checked;

        png_read_data(png, &(info->signature[num_checked]), num_to_check);
        png->sig_bytes = 8;

        if (fn_8015262C(info->signature, num_checked, num_to_check)) {
            if (num_checked < 4 && fn_8015262C(info->signature, num_checked, num_to_check - 4)) {
                png_error(png, "Not a PNG file");
            } else {
                png_error(png, "PNG file corrupted by ASCII conversion");
            }
        }
    }

    for (;;) {
        u8 chunk_length[4];
        u32 length;

        png_read_data(png, chunk_length, 4);
        length = png_get_uint_32(chunk_length);

        fn_80152748(png);
        fn_8015C510(png, png->chunk_name, 4);

        if (!memcmp(png->chunk_name, lbl_80298068, 4)) {
            fn_8015C9E4(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_80298078, 4)) {
            png_handle_IEND(png, info, length);
        } else if (fn_80152D7C(png, png->chunk_name)) {
            if (!memcmp(png->chunk_name, lbl_80298070, 4)) {
                png->mode |= PNG_HAVE_IDAT;
            }
            png_handle_unknown(png, info, length);
            if (!memcmp(png->chunk_name, lbl_80298080, 4)) {
                png->mode |= PNG_HAVE_PLTE;
            } else if (!memcmp(png->chunk_name, lbl_80298070, 4)) {
                if (!(png->mode & PNG_HAVE_IHDR)) {
                    png_error(png, "Missing IHDR before IDAT");
                } else if (png->color_type == PNG_COLOR_TYPE_PALETTE && !(png->mode & PNG_HAVE_PLTE)) {
                    png_error(png, "Missing PLTE before IDAT");
                }
                break;
            }
        } else if (!memcmp(png->chunk_name, lbl_80298080, 4)) {
            fn_8015CC50(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_80298070, 4)) {
            if (!(png->mode & PNG_HAVE_IHDR)) {
                png_error(png, "Missing IHDR before IDAT");
            } else if (png->color_type == PNG_COLOR_TYPE_PALETTE && !(png->mode & PNG_HAVE_PLTE)) {
                png_error(png, "Missing PLTE before IDAT");
            }

            png->idat_size = length;
            png->mode |= PNG_HAVE_IDAT;
            break;
        } else if (!memcmp(png->chunk_name, lbl_80298088, 4)) {
            fn_8015DF1C(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_80298090, 4)) {
            fn_8015D248(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_80298098, 4)) {
            fn_8015CEEC(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980A0, 4)) {
            fn_8015E140(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980A8, 4)) {
            fn_8015E3DC(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980B0, 4)) {
            fn_8015E4F0(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980B8, 4)) {
            fn_8015E7A0(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980C0, 4)) {
            fn_8015E2C8(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980C8, 4)) {
            fn_8015D0A8(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980D8, 4)) {
            fn_8015D7E4(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980D0, 4)) {
            fn_8015DA7C(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980E0, 4)) {
            png_handle_tEXt(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980E8, 4)) {
            fn_8015E980(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980F0, 4)) {
            fn_8015DCA8(png, info, length);
        } else if (!memcmp(png->chunk_name, lbl_802980F8, 4)) {
            png_handle_zTXt(png, info, length);
        } else {
            png_handle_unknown(png, info, length);
        }
    }
}

// png_read_update_info
void fn_80153F10(png_structp png, png_infop info) {
    if (!(png->flags & PNG_FLAG_ROW_INIT)) {
        png_read_start_row(png);
    }
    fn_80155ADC(png, info);
}

// png_read_row
void fn_80153F60(png_structp png, u8* row, u8* dsp_row) {
    int ret;

    if (!(png->flags & PNG_FLAG_ROW_INIT)) {
        png_read_start_row(png);
    }
    if (!(png->mode & PNG_HAVE_IDAT)) {
        png_error(png, "Invalid attempt to read row data");
    }

    png->zstream.next_out = png->row_buf;
    png->zstream.avail_out = png->irowbytes;
    do {
        if (!(png->zstream.avail_in)) {
            while (!png->idat_size) {
                u8 chunk_length[4];

                png_crc_finish(png, 0);

                png_read_data(png, chunk_length, 4);
                png->idat_size = png_get_uint_32(chunk_length);

                fn_80152748(png);
                fn_8015C510(png, png->chunk_name, 4);
                if (memcmp(png->chunk_name, lbl_80298070, 4)) {
                    png_error(png, "Not enough image data");
                }
            }
            png->zstream.avail_in = png->zbuf_size;
            png->zstream.next_in = png->zbuf;
            if (png->zbuf_size > png->idat_size) {
                png->zstream.avail_in = png->idat_size;
            }
            fn_8015C510(png, png->zbuf, png->zstream.avail_in);
            png->idat_size -= png->zstream.avail_in;
        }
        ret = inflate(&png->zstream, Z_PARTIAL_FLUSH);
        if (ret == Z_STREAM_END) {
            if (png->zstream.avail_out || png->zstream.avail_in || png->idat_size) {
                png_error(png, "Extra compressed data");
            }
            png->mode |= PNG_AFTER_IDAT;
            png->flags |= PNG_FLAG_ZLIB_FINISHED;
            break;
        }
        if (ret != Z_OK) {
            png_error(png, png->zstream.msg ? png->zstream.msg : "Decompression error");
        }
    } while (png->zstream.avail_out);

    png->row_info.color_type = png->color_type;
    png->row_info.width = png->iwidth;
    png->row_info.channels = png->channels;
    png->row_info.bit_depth = png->bit_depth;
    png->row_info.pixel_depth = png->pixel_depth;
    png->row_info.rowbytes = (png->row_info.width * (u32)png->row_info.pixel_depth + 7) >> 3;

    if (png->row_buf[0]) {
        png_read_filter_row(png, &(png->row_info), png->row_buf + 1, png->prev_row + 1, (int)(png->row_buf[0]));
    }

    png_memcpy_check(png, png->prev_row, png->row_buf, png->rowbytes + 1);

    if (png->transformations) {
        fn_80155D4C(png);
    }

    if (row != 0) {
        fn_8015EFB0(png, row, 0xFF);
    }
    if (dsp_row != 0) {
        fn_8015EFB0(png, dsp_row, 0xFF);
    }
    fn_8015F9D8(png);

    if (png->read_row_fn != 0) {
        (*(png->read_row_fn))(png, png->row_number, png->pass);
    }
}

}  // extern "C"
