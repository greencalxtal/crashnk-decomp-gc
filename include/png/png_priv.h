// libpng 1.0.8 as bundled in main.dol (png_libpng_ver at 0x80221888): private
// structs, field names from the public png.h, offsets checked against the asm.
#ifndef PNG_PNG_PRIV_H
#define PNG_PNG_PRIV_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef long s32;

struct png_struct;
struct png_info;
typedef png_struct* png_structp;
typedef png_info* png_infop;

typedef void (*png_error_ptr)(png_structp, const char*);
typedef void (*png_rw_ptr)(png_structp, u8*, u32);
typedef void (*png_read_status_ptr)(png_structp, u32, int);
typedef void* (*png_malloc_ptr)(png_structp, u32);
typedef void (*png_free_ptr)(png_structp, void*);

struct png_color {
    u8 red, green, blue;
};

struct png_color_16 {
    u8 index;
    u16 red, green, blue, gray;
};

struct png_color_8 {
    u8 red, green, blue, gray, alpha;
};

struct png_text {
    int compression;
    char* key;
    char* text;
    u32 text_length;
};

struct png_sPLT_t {
    char* name;
    u8 depth;
    void* entries;
    s32 nentries;
};

struct png_unknown_chunk {
    u8 name[5];
    u8* data;
    u32 size;
    u8 location;
};

struct png_row_info {
    u32 width;
    u32 rowbytes;
    u8 color_type;
    u8 bit_depth;
    u8 channels;
    u8 pixel_depth;
};

struct png_zstream {
    u8* next_in;
    u32 avail_in;
    u32 total_in;
    u8* next_out;
    u32 avail_out;
    u32 total_out;
    char* msg;
    void* state;
    void* (*zalloc)(void*, u32, u32);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    u32 adler;
    u32 reserved;
};

struct png_info {
    u32 width;                      // 0x00
    u32 height;                     // 0x04
    u32 valid;                      // 0x08
    u32 rowbytes;                   // 0x0C
    png_color* palette;             // 0x10
    u16 num_palette;                // 0x14
    u16 num_trans;                  // 0x16
    u8 bit_depth;                   // 0x18
    u8 color_type;                  // 0x19
    u8 compression_type;            // 0x1A
    u8 filter_type;                 // 0x1B
    u8 interlace_type;              // 0x1C
    u8 channels;                    // 0x1D
    u8 pixel_depth;                 // 0x1E
    u8 spare_byte;                  // 0x1F
    u8 signature[8];                // 0x20
    float gamma;                    // 0x28
    u8 srgb_intent;                 // 0x2C
    int num_text;                   // 0x30
    int max_text;                   // 0x34
    png_text* text;                 // 0x38
    u8 mod_time[8];                 // 0x3C
    png_color_8 sig_bit;            // 0x44
    u8* trans;                      // 0x4C
    png_color_16 trans_values;      // 0x50
    png_color_16 background;        // 0x5A
    u8 pad_64[0x7C - 0x64];
    u16* hist;                      // 0x7C
    u8 pad_80[0xA0 - 0x80];
    char* pcal_purpose;             // 0xA0
    s32 pcal_X0;                    // 0xA4
    s32 pcal_X1;                    // 0xA8
    char* pcal_units;               // 0xAC
    char** pcal_params;             // 0xB0
    u8 pcal_type;                   // 0xB4
    u8 pcal_nparams;                // 0xB5
    u32 free_me;                    // 0xB8
    png_unknown_chunk* unknown_chunks;  // 0xBC
    u32 unknown_chunks_num;         // 0xC0
    png_sPLT_t* splt_palettes;      // 0xC4
    u32 splt_palettes_num;          // 0xC8
    u8 pad_cc[0xE8 - 0xCC];
    u8** row_pointers;              // 0xE8
    s32 int_gamma;                  // 0xEC
    u8 pad_f0[0x110 - 0xF0];
};

struct png_struct {
    png_error_ptr error_fn;         // 0x00
    png_error_ptr warning_fn;       // 0x04
    void* error_ptr;                // 0x08
    png_rw_ptr write_data_fn;       // 0x0C
    png_rw_ptr read_data_fn;        // 0x10
    void* io_ptr;                   // 0x14
    void* read_user_transform_fn;   // 0x18
    void* write_user_transform_fn;  // 0x1C
    void* user_transform_ptr;       // 0x20
    u8 user_transform_depth;        // 0x24
    u8 user_transform_channels;     // 0x25
    u32 mode;                       // 0x28
    u32 flags;                      // 0x2C
    u32 transformations;            // 0x30
    png_zstream zstream;            // 0x34
    u8* zbuf;                       // 0x6C
    u32 zbuf_size;                  // 0x70
    u8 pad_74[0x98 - 0x74];
    u32 rowbytes;                   // 0x98
    u32 irowbytes;                  // 0x9C
    u32 iwidth;                     // 0xA0
    u32 row_number;                 // 0xA4
    u8* prev_row;                   // 0xA8
    u8* row_buf;                    // 0xAC
    u8 pad_b0[0xC0 - 0xB0];
    png_row_info row_info;          // 0xC0
    u32 idat_size;                  // 0xCC
    u32 crc;                        // 0xD0
    png_color* palette;             // 0xD4
    u16 num_palette;                // 0xD8
    u16 num_trans;                  // 0xDA
    u8 chunk_name[5];               // 0xDC
    u8 compression;                 // 0xE1
    u8 filter;                      // 0xE2
    u8 interlaced;                  // 0xE3
    u8 pass;                        // 0xE4
    u8 do_filter;                   // 0xE5
    u8 color_type;                  // 0xE6
    u8 bit_depth;                   // 0xE7
    u8 usr_bit_depth;               // 0xE8
    u8 pixel_depth;                 // 0xE9
    u8 channels;                    // 0xEA
    u8 usr_channels;                // 0xEB
    u8 sig_bytes;                   // 0xEC
    u8 pad_ed[0xF8 - 0xED];
    png_color_16 background;        // 0xF8
    u8 pad_102[0x11C - 0x102];
    float gamma;                    // 0x11C
    u8 pad_120[0x158 - 0x120];
    png_read_status_ptr read_row_fn;  // 0x158
    void* write_row_fn;             // 0x15C
    u8* palette_lookup;             // 0x160
    u8 pad_164[0x188 - 0x164];
    void* mem_ptr;                  // 0x188
    png_malloc_ptr malloc_fn;       // 0x18C
    png_free_ptr free_fn;           // 0x190
    u32 free_me;                    // 0x194
    void* user_chunk_ptr;           // 0x198
    void* read_user_chunk_fn;       // 0x19C
    int num_chunk_list;             // 0x1A0
    u8* chunk_list;                 // 0x1A4
    u8 pad_1a8[0x1B4 - 0x1A8];
    s32 int_gamma;                  // 0x1B4
};

#ifndef PORT
typedef char png_struct_size_check[sizeof(png_struct) == 0x1B8 ? 1 : -1];
typedef char png_info_size_check[sizeof(png_info) == 0x110 ? 1 : -1];
#endif

// info->valid and png_get_valid bits
#define PNG_INFO_gAMA 0x0001
#define PNG_INFO_sBIT 0x0002
#define PNG_INFO_PLTE 0x0008
#define PNG_INFO_tRNS 0x0010
#define PNG_INFO_hIST 0x0040
#define PNG_INFO_pCAL 0x0400
#define PNG_INFO_sPLT 0x2000
#define PNG_INFO_sCAL 0x4000
#define PNG_INFO_IDAT 0x8000

// info->free_me bits
#define PNG_FREE_HIST 0x0008
#define PNG_FREE_SPLT 0x0020
#define PNG_FREE_ROWS 0x0040
#define PNG_FREE_PCAL 0x0080
#define PNG_FREE_SCAL 0x0100
#define PNG_FREE_UNKN 0x0200
#define PNG_FREE_PLTE 0x1000
#define PNG_FREE_TRNS 0x2000
#define PNG_FREE_TEXT 0x4000
#define PNG_FREE_ALL 0x7FFF
#define PNG_FREE_MUL 0x4220

// png->mode bits
#define PNG_HAVE_IHDR 0x01
#define PNG_HAVE_PLTE 0x02
#define PNG_HAVE_IDAT 0x04
#define PNG_AFTER_IDAT 0x08

// png->flags bits
#define PNG_FLAG_ZLIB_FINISHED 0x0020
#define PNG_FLAG_ROW_INIT 0x0040
#define PNG_FLAG_CRC_ANCILLARY_MASK 0x0300
#define PNG_FLAG_CRC_CRITICAL_IGNORE 0x0800
#define PNG_FLAG_LIBRARY_MISMATCH 0x20000

// png->transformations bits
#define PNG_PACK 0x0004
#define PNG_DITHER 0x0040
#define PNG_BACKGROUND 0x0080
#define PNG_16_TO_8 0x0400
#define PNG_EXPAND 0x1000
#define PNG_GAMMA 0x2000
#define PNG_GRAY_TO_RGB 0x4000
#define PNG_FILLER 0x8000
#define PNG_STRIP_ALPHA 0x40000
#define PNG_USER_TRANSFORM 0x100000
#define PNG_RGB_TO_GRAY 0x600000

#define PNG_COLOR_MASK_COLOR 2
#define PNG_COLOR_MASK_ALPHA 4
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_PALETTE 3
#define PNG_COLOR_TYPE_RGB_ALPHA 6

#define PNG_STRUCT_PNG 1
#define PNG_STRUCT_INFO 2

extern "C" {
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
int memcmp(const void*, const void*, unsigned long);

// png.c
extern const char lbl_80221888[12];                      // png_libpng_ver
extern const u8 lbl_80298068[5];                         // png_IHDR
extern const u8 lbl_80298070[5];                         // png_IDAT
extern const u8 lbl_80298078[5];                         // png_IEND
extern const u8 lbl_80298080[5];                         // png_PLTE
extern const u8 lbl_80298088[5];                         // png_bKGD
extern const u8 lbl_80298090[5];                         // png_cHRM
extern const u8 lbl_80298098[5];                         // png_gAMA
extern const u8 lbl_802980A0[5];                         // png_hIST
extern const u8 lbl_802980A8[5];                         // png_oFFs
extern const u8 lbl_802980B0[5];                         // png_pCAL
extern const u8 lbl_802980B8[5];                         // png_sCAL
extern const u8 lbl_802980C0[5];                         // png_pHYs
extern const u8 lbl_802980C8[5];                         // png_sBIT
extern const u8 lbl_802980D0[5];                         // png_sPLT
extern const u8 lbl_802980D8[5];                         // png_sRGB
extern const u8 lbl_802980E0[5];                         // png_tEXt
extern const u8 lbl_802980E8[5];                         // png_tIME
extern const u8 lbl_802980F0[5];                         // png_tRNS
extern const u8 lbl_802980F8[5];                         // png_zTXt
int fn_8015262C(const u8* sig, u32 start, u32 num);      // png_sig_cmp
void* fn_801526AC(void* png, u32 items, u32 size);       // png_zalloc
void fn_80152728(void* png, void* ptr);                  // png_zfree
void fn_80152748(png_structp png);                       // png_reset_crc
void fn_80152784(png_structp png, u8* ptr, u32 length);  // png_calculate_crc
png_infop fn_801527F8(png_structp png);                  // png_create_info_struct
void fn_80152848(png_structp png, png_infop* info_ptr);  // png_destroy_info_struct
void fn_801528B8(png_infop info);                        // png_info_init
void fn_801528E0(png_structp png, png_infop info, u32 mask, int num);  // png_free_data
void fn_80152D08(png_structp png, png_infop info);       // png_info_destroy
int fn_80152D7C(png_structp png, u8* chunk_name);        // png_handle_as_unknown

// pngerror.c
void png_error(png_structp png, const char* message);
void png_warning(png_structp png, const char* message);
void png_chunk_error(png_structp png, const char* message);
void png_chunk_warning(png_structp png, const char* message);
void png_set_error_fn(png_structp png, void* error_ptr, png_error_ptr error_fn, png_error_ptr warning_fn);

// pngmem.c
void* fn_80153338(int type, png_malloc_ptr malloc_fn);   // png_create_struct_2
void fn_801533E4(void* struct_ptr, png_free_ptr free_fn);  // png_destroy_struct_2
void* fn_8015342C(png_structp png, u32 size);            // png_malloc
void* png_malloc_default(png_structp png, u32 size);
void fn_801534D0(png_structp png, void* ptr);            // png_free
void fn_8015351C(png_structp png, void* ptr);            // png_free_default
void* png_memcpy_check(png_structp png, void* dst, const void* src, u32 length);
void* png_memset_check(png_structp png, void* dst, int value, u32 length);
void fn_8015361C(png_structp png, void* mem_ptr, png_malloc_ptr malloc_fn, png_free_ptr free_fn);  // png_set_mem_fn

// pngrio.c, pngrtran.c, pngrutil.c
void png_read_data(png_structp png, u8* data, u32 length);
void png_set_read_fn(png_structp png, void* io_ptr, png_rw_ptr read_data_fn);
void fn_80155ADC(png_structp png, png_infop info);       // png_read_transform_info
void fn_80155D4C(png_structp png);                       // png_do_read_transformations
void fn_8015C510(png_structp png, u8* buf, u32 length);  // png_crc_read
int png_crc_finish(png_structp png, u32 skip);
void fn_8015C9E4(png_structp, png_infop, u32);           // png_handle_IHDR
void fn_8015CC50(png_structp, png_infop, u32);           // png_handle_PLTE
void png_handle_IEND(png_structp, png_infop, u32);
void fn_8015CEEC(png_structp, png_infop, u32);           // png_handle_gAMA
void fn_8015D0A8(png_structp, png_infop, u32);           // png_handle_sBIT
void fn_8015D248(png_structp, png_infop, u32);           // png_handle_cHRM
void fn_8015D7E4(png_structp, png_infop, u32);           // png_handle_sRGB
void fn_8015DA7C(png_structp, png_infop, u32);           // png_handle_sPLT
void fn_8015DCA8(png_structp, png_infop, u32);           // png_handle_tRNS
void fn_8015DF1C(png_structp, png_infop, u32);           // png_handle_bKGD
void fn_8015E140(png_structp, png_infop, u32);           // png_handle_hIST
void fn_8015E2C8(png_structp, png_infop, u32);           // png_handle_pHYs
void fn_8015E3DC(png_structp, png_infop, u32);           // png_handle_oFFs
void fn_8015E4F0(png_structp, png_infop, u32);           // png_handle_pCAL
void fn_8015E7A0(png_structp, png_infop, u32);           // png_handle_sCAL
void fn_8015E980(png_structp, png_infop, u32);           // png_handle_tIME
void png_handle_tEXt(png_structp, png_infop, u32);
void png_handle_zTXt(png_structp, png_infop, u32);
void png_handle_unknown(png_structp, png_infop, u32);
void fn_8015EFB0(png_structp png, u8* row, int mask);    // png_combine_row
void png_read_filter_row(png_structp png, png_row_info* row_info, u8* row, u8* prev_row, int filter);
void fn_8015F9D8(png_structp png);                       // png_read_finish_row
void png_read_start_row(png_structp png);

// zlib
u32 fn_80162180(u32 crc, const u8* buf, u32 len);        // crc32
int fn_80164620(png_zstream* strm, const char* version, int stream_size);  // inflateInit_
int inflate(png_zstream* strm, int flush);
}

// png_get_uint_32: PNG_READ_BIG_ENDIAN_SUPPORTED on the GameCube.
#ifdef PORT
inline u32 png_get_uint_32(const u8* buf) {
    return ((u32)buf[0] << 24) | ((u32)buf[1] << 16) | ((u32)buf[2] << 8) | (u32)buf[3];
}
#else
#define png_get_uint_32(buf) (*(u32*)(buf))
#endif

#endif
