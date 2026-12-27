#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_reload_language.h"
#include "structs/frontbin_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void options_reload_language(void);


/* localdecomp:start func_003B6280 */
extern s32 text_get();

extern TextMemory memory_regions;
extern u8 current_language[];
extern struct TextTableHeader text_table_header;
extern s32 *text_table;
extern void wad_decompress();
extern s32 gui_element_set_text_by_id();
extern void title_fit_by_text_id();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_model_set_frame_by_id(s32, f32);
/* Loads the text for the current language: unpacks its text bank, turns the entry offsets into
   pointers and updates the screen's title, footer texts and frame to match. */
void options_reload_language(void)
{
  struct OptionsReloadLanguageBanks *banks;
  s32 source;
  s32 *table;
  s32 *entry;
  s32 i;
  f32 v[2];
  int new_var2;
  f32 z;
  f32 new_var;
  f32 new_var3;
  f32 w;
  source = 0;
  banks = memory_regions.table + 0x400000;
  switch (current_language[0])
  {
    case 0:

    case 1:
      source = ((s32) banks) + (banks->unk_00);
      break;

    case 2:
      source = ((s32) banks) + (banks->unk_08);
      break;

    case 3:
      source = ((s32) banks) + (banks->unk_10);
      break;

    case 4:
      source = ((s32) banks) + (banks->unk_18);
      break;

    case 5:
      source = ((s32) banks) + (banks->unk_20);
      break;

  }

  wad_decompress(source, memory_regions.table);
  table = (s32 *) memory_regions.table;
  text_table_header.unk_2C = ((u32) table[0]) >> 4;
  text_table = table;
  entry = table;
  new_var2 = 0;
  for (i = 0; i < text_table_header.unk_2C; i++)
  {
    entry[new_var2] = entry[new_var2] + ((s32) table);
    entry += 4;
  }

  w = 1.2f;
  z = 0.0f;
  v[0] = w;
  v[1] = z;
  gui_element_set_text_by_id(0xD0005, text_get(0x107));
  gui_element_set_text_by_id(0xD0006, text_get(0xFF));
  gui_element_set_text_by_id(0xD0007, text_get(0xCD5));
  title_fit_by_text_id(0x107, v, &v[1]);
  gui_element_set_size_by_id(0xD0005, v[0], v[0]);
  gui_model_set_frame_by_id(0xD0002, v[1]);
  new_var3 = v[1];
  gui_model_set_frame_by_id(0xD0003, new_var3);
  gui_model_set_frame_by_id(0xD0000, v[1]);
  gui_model_set_frame_by_id(0xD0001, new_var = v[1]);
}
/* localdecomp:end func_003B6280 */
