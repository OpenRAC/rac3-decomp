#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BABB0(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void func_003BABD0(void *, f32, f32, f32, f32);
extern void func_003BAF50();
/* --- end of declarations from other files --- */

/* declarations of 3B9BD0.c's earlier functions */
extern s32 func_003B9E50(void *, s32, s32);
extern s32 func_003B9E70(s32, s32);
extern void func_003BA6D0(void *);
extern void func_003BA790(void *);
extern void func_003BA920(void *, s32);
extern void func_003BACD8(void *);
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003B9E30(void *p, s32 x, s32 y);
extern s32 func_003B9E50(void *p, s32 x, s32 y);
extern s32 func_003B9E70(s32 a0, s32 a1);

/* localdecomp:start func_003BA6D0 */
/* Once the scroll offset exceeds one row height, moves the first visible row by one in the
   scroll's direction, keeps it within the rows and ends the scroll. */
void func_003BA6D0(void *list)
{
  f32 row_height;
  f32 offset;
  s32 temp_2_2;
  s32 temp_2;
  s32 scroll_state;
  s32 row_count;
  s32 clamped_top;
  s32 top;
  offset = *((f32 *) (((u8 *) list) + 0x58));
  row_height = *((f32 *) (((u8 *) list) + 0x54));
  if ((row_height < offset) || (offset < (-row_height)))
  {
    scroll_state = *((s32 *) (((u8 *) list) + 0x1C));
    switch (scroll_state)
    {
      case 3:

      case 1:
        temp_2 = (*((s32 *) (((u8 *) list) + 4))) + 1;
        *((s32 *) (((u8 *) list) + 4)) = temp_2;
        top = temp_2;
        break;

      default:
        temp_2_2 = (*((s32 *) (((u8 *) list) + 4))) - 1;
        *((s32 *) (((u8 *) list) + 4)) = temp_2_2;
        top = temp_2_2;
        break;

    }

    row_count = *((s32 *) (((u8 *) list) + 0xC));
    clamped_top = (top > (-1)) ? (top) : (0);
    *((f32 *) (((u8 *) list) + 0x58)) = 0.0f;
    *((s32 *) (((u8 *) list) + 0x1C)) = 0;
    *((s32 *) (((u8 *) list) + 4)) = (s32) ((clamped_top < row_count) ? (clamped_top) : (row_count - 1));
  }
}
/* localdecomp:end func_003BA6D0 */

/* localdecomp:start func_003BA770 */
/* Keeps the first visible row (+4) below the row count (+0xC). */
void func_003BA770(s32 *list) {
    s32 row_count = list[3];
    if (list[1] >= row_count) {
        list[1] = row_count - 1;
    }
}
/* localdecomp:end func_003BA770 */

/* localdecomp:start func_003BA790 */
typedef struct {
    u8 p0[0x10]; s32 f10; s32 f14; u8 p18[8]; f32 f20[12];
    f32 f50; f32 f54; f32 f58; f32 f5C; u8 p60[0x10]; f32 f70; u8 p74[4]; f32 f78; u8 p7C[0x20]; u32 f9C;
} S_3B52B0;
/* Positions every text element from the column positions, top, row height and scroll offset, and
   the row panels along with the first column. */
void func_003BA790(void *list) {
    S_3B52B0 *o = list;
    s32 column;
    s32 row;
    u32 k;
    f32 y;
    for (column = 0; column < o->f14; column++) {
        y = o->f50 + o->f58 - o->f54;
        for (row = 0; row < o->f10 + 2; row++) {
            func_003E73B8(func_003B9E50(o, column, row), o->f20[column], y + o->f54 * row - o->f78);
        }
        if (column == 0) {
            for (k = 0; k < o->f9C; k++) {
                func_003E73B8(func_003B9E70((s32)o, k), o->f5C, y + (f32)(k - 1) * o->f54 + o->f70);
            }
        }
    }
}
/* localdecomp:end func_003BA790 */

/* localdecomp:start func_003BA920 */
extern void func_003A5348(s32, s32, s32);
extern void func_003BB590(s32);
typedef struct {
    u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[8]; s32 f1C; u8 p20[0x30];
    f32 f50; f32 f54; u8 p58[4]; f32 f5C; u8 p60[8]; f32 f68; u8 p6C[0xC]; f32 f78;
} S_3B5440;
typedef struct { u8 p[0x40]; s32 f40; } E_3B5440;
/* Moves the list cursor on up (0x1000) or down (0x4000), skipping rows whose cell state is 4 and
   scrolling when the cursor leaves the visible rows, then places the highlight on the cursor. */
void func_003BA920(void *list, s32 pressed) {
    S_3B5440 *o = list;
    f32 top_y = o->f50;
    f32 row_height = o->f54;
    f32 y;
    if (pressed & 0x1000) {
        s32 n, j, d;
        n = o->f4 + o->f8;
        j = n - 1;
        if (n > 0) {
            while (j > 0 && ((E_3B5440 *)func_003B9E30(o, 0, j))->f40 == 4) j--;
            if (((E_3B5440 *)func_003B9E30(o, 0, j))->f40 != 4) {
                d = n - j;
                if (d <= o->f8 + 1) {
                    o->f8 = j - o->f4;
                } else {
                    s32 t;
                    t = o->f4 + 1;
                    o->f4 = t - (d - o->f8);
                    o->f8 = -1;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))func_003A5348)(3, 0, 0);
        if (o->f8 < 0) {
            o->f8 = 0;
            if (o->f4 - 1 >= 0) o->f1C = 2;
        }
    } else if (pressed & 0x4000) {
        s32 n, j, d;
        n = o->f4 + o->f8;
        j = n + 1;
        if (n < o->fC - 1) {
            while (j < o->fC - 1 && ((E_3B5440 *)func_003B9E30(o, 0, j))->f40 == 4) j++;
            if (((E_3B5440 *)func_003B9E30(o, 0, j))->f40 != 4) {
                d = j - n;
                if (d <= o->f10 - o->f8) {
                    o->f8 = j - o->f4;
                } else {
                    o->f8 = o->f10;
                    o->f4 = j - o->f10;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))func_003A5348)(3, 0, 0);
        if (o->f10 - 1 < o->f8) {
            o->f8 = o->f10 - 1;
            {
                s32 t = o->f4 + 1;
                if (!(o->fC - o->f10 < t)) o->f1C = 1;
            }
        }
    }
    y = top_y + (f32)o->f8 * row_height;
    func_003E73B8(0x4F00B0, o->f5C, y - o->f68);
    func_003E73B8(0x4F00AF, o->f5C, y - o->f78);
    func_003E73B8(0x4F00B1, o->f5C, y + o->f68);
    func_003BB590(0x4F00AF);
}
/* localdecomp:end func_003BA920 */

LINKER_REMNANT("asm/remnants", func_003BABA8);

/* localdecomp:start func_003BABB0 */
/* Stores the highlight's layout: center x, width, height, end image offset and end image angle,
   and resets its vertical offset to 0. */
void func_003BABB0(s32 *list, float x, float width, float height, float end_offset, float end_angle) {
    float *values = (float *)list;
    
    values[24] = width; // $f13 -> 0x60
    values[25] = height; // $f14 -> 0x64
    values[26] = end_offset; // $f15 -> 0x68
    values[27] = end_angle; // $f16 -> 0x6c
    values[23] = x; // $f12 -> 0x5c
    
    list[30] = 0;          // $zero -> 0x78
}
/* localdecomp:end func_003BABB0 */

/* localdecomp:start func_003BABD0 */
/* Stores the list rectangle: position (+0x7C, +0x80) and size (+0x84, +0x88). */
void func_003BABD0(void *list, f32 x, f32 y, f32 width, f32 height) {
    __asm__ volatile (
        "swc1 $15, 0x88($4)\n"
        "swc1 $12, 0x7c($4)\n"
        "swc1 $13, 0x80($4)\n"
        :: "r"(list)
    );
    *(f32 *)((u8 *)list + 0x84) = width;
}
/* localdecomp:end func_003BABD0 */

typedef struct { u8 p0[0x40]; s32 f40; } Q_3B5708;
typedef struct { u8 p0[0x8C]; s32 f8C; s32 f90; s32 f94; s32 f98; } R_3B5708;
extern s32 func_003E7D70();
/* localdecomp:start func_003BABE8 */
extern s32 func_003B9E50();
/* Colors a text element according to its cell's state: 0 to 3 pick the matching list color, 4
   uses color 1. */
void func_003BABE8(R_3B5708 *list, s32 column, s32 visible_row, s32 row) {
    s32 element;
    switch (((Q_3B5708 *)func_003B9E30(list, column, row))->f40) {
    case 0:
        element = func_003B9E50(list, column, visible_row);
        func_003E7D70(element, list->f8C);
        break;
    case 1:
        element = func_003B9E50(list, column, visible_row);
        func_003E7D70(element, list->f90);
        break;
    case 2:
        element = func_003B9E50(list, column, visible_row);
        func_003E7D70(element, list->f94);
        break;
    case 3:
        element = func_003B9E50(list, column, visible_row);
        func_003E7D70(element, list->f98);
        break;
    case 4:
        element = func_003B9E50(list, column, visible_row);
        func_003E7D70(element, list->f90);
        break;
    }
}
/* localdecomp:end func_003BABE8 */

/* localdecomp:start func_003BACD8 */
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; s32 f10; s32 f14; } O_3B57F8;
extern s32 func_003E7838();
extern s32 func_003E7C90();
extern void func_003BA770(s32 *);
/* Refreshes the text and color of each column's elements from the cells, starting one row above
   the first visible row so scrolling has something to show. Elements with no row are hidden. */
void func_003BACD8(void *list) {
    O_3B57F8 *w = (O_3B57F8 *)list;
    s32 i;
    s32 row;
    s32 rows_left;
    s32 element;
    s32 value;
    func_003BA770((s32 *)w);
    for (i = 0; i < w->f14; i++) {
        {
            row = w->f4;
            value = row - 1;
            rows_left = w->f10;
            if (value <= -1) value = 0;
            element = func_003B9E50(w, i, 0);
            func_003E7C90(element, func_003B9E30(w, i, value));
            func_003BABE8(w, i, 0, value);
            if (row != 0) {
                func_003E7838(func_003B9E50(w, i, 0), 1, 1);
            } else {
                func_003E7838(func_003B9E50(w, i, 0), 1, 0);
            }
            element = 1;
            if (rows_left > 0) {
                do {
                    if (row >= 0 && row < w->fC) {
                        func_003E7838(func_003B9E50(w, i, element), 1, 1);
                        value = func_003B9E50(w, i, element);
                        func_003E7C90(value, func_003B9E30(w, i, row));
                        func_003BABE8(w, i, element, row);
                    } else {
                        func_003E7838(func_003B9E50(w, i, element), 1, 0);
                    }
                    element++;
                    rows_left--;
                    row++;
                } while (rows_left > 0);
            }
            if (row != w->fC) {
                func_003E7838(func_003B9E50(w, i, element), 1, 1);
                if (row >= w->fC) row--;
                value = func_003B9E50(w, i, element);
                func_003E7C90(value, func_003B9E30(w, i, row));
                func_003BABE8(w, i, element, row);
            } else {
                func_003E7838(func_003B9E50(w, i, element), 1, 0);
            }
        }
    }
}
/* localdecomp:end func_003BACD8 */

/* localdecomp:start func_003BAF50 */
extern s32 func_00381FF0(s32);
extern void func_003BAF90(s32, s32, s32);
/* Like func_003BAF90, with the title given as a text id. */
void func_003BAF50(s32 text_id, s32 scale_out, s32 angle_out) {
    func_003BAF90(func_00381FF0(text_id), scale_out, angle_out);
}
/* localdecomp:end func_003BAF50 */
