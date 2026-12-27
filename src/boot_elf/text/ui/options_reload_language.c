#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/options_reload_language.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern s32 text_get();

/* localdecomp:start func_003B6638 */
extern TextMemory packet_buffer_info;
extern u8 movie_language[];
extern struct TextTableInfo text_table_info;
extern s32 *text_table;
extern void wad_decompress();
extern s32 gui_element_set_text_by_id();
extern void title_fit_by_text_id();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_model_set_frame_by_id(s32, f32);
/* Unpacks the string table of the current language, turns its offsets into pointers, then
   refreshes the screen's title and footer texts and refits the title to its width. */
void options_reload_language(void)
{
  struct OptionsReloadLanguageTextBundle *text_bundle;
  s32 packed_strings;
  s32 *table;
  s32 *entry;
  s32 i;
  f32 fit_scale[2];
  int zero;
  f32 z;
  f32 new_var;
  f32 new_var3;
  f32 w;
  packed_strings = 0;
  text_bundle = packet_buffer_info.table + 0x400000;
  switch (movie_language[0])
  {
    case 0:

    case 1:
      packed_strings = ((s32) text_bundle) + (text_bundle->unk_00);
      break;

    case 2:
      packed_strings = ((s32) text_bundle) + (text_bundle->unk_08);
      break;

    case 3:
      packed_strings = ((s32) text_bundle) + (text_bundle->unk_10);
      break;

    case 4:
      packed_strings = ((s32) text_bundle) + (text_bundle->unk_18);
      break;

    case 5:
      packed_strings = ((s32) text_bundle) + (text_bundle->unk_20);
      break;

  }

  wad_decompress(packed_strings, packet_buffer_info.table);
  table = (s32 *) packet_buffer_info.table;
  text_table_info.unk_2C = ((u32) table[0]) >> 4;
  text_table = table;
  entry = table;
  zero = 0;
  for (i = 0; i < text_table_info.unk_2C; i++)
  {
    entry[zero] = entry[zero] + ((s32) table);
    entry += 4;
  }

  w = 1.2f;
  z = 0.0f;
  fit_scale[0] = w;
  fit_scale[1] = z;
  gui_element_set_text_by_id(0xD0005, text_get(0x107));
  gui_element_set_text_by_id(0xD0006, text_get(0xFF));
  gui_element_set_text_by_id(0xD0007, text_get(0xCD5));
  title_fit_by_text_id(0x107, fit_scale, &fit_scale[1]);
  gui_element_set_size_by_id(0xD0005, fit_scale[0], fit_scale[0]);
  gui_model_set_frame_by_id(0xD0002, fit_scale[1]);
  new_var3 = fit_scale[1];
  gui_model_set_frame_by_id(0xD0003, new_var3);
  gui_model_set_frame_by_id(0xD0000, fit_scale[1]);
  gui_model_set_frame_by_id(0xD0001, new_var = fit_scale[1]);
}
/* localdecomp:end func_003B6638 */
