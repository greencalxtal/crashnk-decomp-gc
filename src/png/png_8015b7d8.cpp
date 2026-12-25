// DOL unit .text 0x8015B7D8: libpng 1.0.8 pngrtran.c, png_do_dither.
#include "png/png_priv.h"

#define NULL 0

extern "C" void fn_8015B7D8(png_row_info* row_info, u8* row, u8* palette_lookup, u8* dither_lookup)
{
   u8 *sp, *dp;
   u32 i;
   u32 row_width=row_info->width;

   {
      if (row_info->color_type == PNG_COLOR_TYPE_RGB &&
         palette_lookup && row_info->bit_depth == 8)
      {
         int r, g, b, p;
         sp = row;
         dp = row;
         for (i = 0; i < row_width; i++)
         {
            r = *sp++;
            g = *sp++;
            b = *sp++;

            /* this looks real messy, but the compiler will reduce
               it down to a reasonable formula.  For example, with
               5 bits per color, we get:
               p = (((r >> 3) & 0x1f) << 10) |
                  (((g >> 3) & 0x1f) << 5) |
                  ((b >> 3) & 0x1f);
               */
            p = (((r >> (8 - 5)) &
               ((1 << 5) - 1)) <<
               (5 + 5)) |
               (((g >> (8 - 5)) &
               ((1 << 5) - 1)) <<
               (5)) |
               ((b >> (8 - 5)) &
               ((1 << 5) - 1));

            *dp++ = palette_lookup[p];
         }
         row_info->color_type = PNG_COLOR_TYPE_PALETTE;
         row_info->channels = 1;
         row_info->pixel_depth = row_info->bit_depth;
         row_info->rowbytes =
             ((row_width * row_info->pixel_depth + 7) >> 3);
      }
      else if (row_info->color_type == PNG_COLOR_TYPE_RGB_ALPHA &&
         palette_lookup != NULL && row_info->bit_depth == 8)
      {
         int r, g, b, p;
         sp = row;
         dp = row;
         for (i = 0; i < row_width; i++)
         {
            r = *sp++;
            g = *sp++;
            b = *sp++;
            sp++;

            p = (((r >> (8 - 5)) &
               ((1 << 5) - 1)) <<
               (5 + 5)) |
               (((g >> (8 - 5)) &
               ((1 << 5) - 1)) <<
               (5)) |
               ((b >> (8 - 5)) &
               ((1 << 5) - 1));

            *dp++ = palette_lookup[p];
         }
         row_info->color_type = PNG_COLOR_TYPE_PALETTE;
         row_info->channels = 1;
         row_info->pixel_depth = row_info->bit_depth;
         row_info->rowbytes =
            ((row_width * row_info->pixel_depth + 7) >> 3);
      }
      else if (row_info->color_type == PNG_COLOR_TYPE_PALETTE &&
         dither_lookup && row_info->bit_depth == 8)
      {
         sp = row;
         for (i = 0; i < row_width; i++, sp++)
         {
            *sp = dither_lookup[*sp];
         }
      }
   }
}
