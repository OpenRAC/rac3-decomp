#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/widget3d_archive_parse.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AC0F0 */
extern void kprintf();
extern void *widget3d_fix_up();
extern char widget3d_parse_begin_message[];
extern char widget3d_parse_count_format[];
extern char widget3d_parse_end_message[];
extern s32 widget3d_archive_model_count;
/* Parses a loaded 3D widget archive: turns each entry's offset into a pointer, prepares that
   model and counts it in `widget3d_archive_model_count`, logging before and after. */
void widget3d_archive_parse(s32 *archive)
{
  s32 *entry;
  s32 count;
  s32 *entries;
  entries = archive + 7;
  kprintf(widget3d_parse_begin_message);
  entry = entries;
  count = archive[6];
  kprintf(widget3d_parse_count_format, entry, count);
  if (count > 0)
  {
    do
    {
      entry[1] += (s32) archive;
      widget3d_fix_up(entry[1]);
      entry += 2;
      widget3d_archive_model_count = widget3d_archive_model_count + 1;
      count--;
    }
    while (count != 0);
  }
  kprintf(widget3d_parse_end_message);
}
/* localdecomp:end func_003AC0F0 */
