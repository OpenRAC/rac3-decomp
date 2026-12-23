#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_reload_language.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} DiscTocPreviewImages;
extern void options_reload_language(void);


typedef struct { u8 p0[0x18]; u8 *f18; } TextMemory;
typedef struct { u8 p0[0x2C]; s32 f2C; } StringTableState;
extern TextMemory memory_regions;
extern u8 current_language[];
extern StringTableState text_table_header;
extern s32 *text_table;
extern void wad_decompress();
extern s32 text_get();
extern s32 gui_element_set_text_by_id_003B6280();
extern void title_fit_by_text_id();
extern s32 gui_element_set_size_by_id_003B6280(s32, f32, f32);
extern s32 gui_model_set_frame_by_id_003B6280(s32, f32);
/* localdecomp:start func_003B6280 */
extern DiscTocPreviewImages disc_toc[];
extern void *options_preview_buffer_first;
extern void *options_preview_buffer_second;
extern void *func_003B5400(s32);
extern void *func_003B46B0(s32);
extern s32 func_003B48E0(void *, s32, s32, s32, s32);
extern void *func_003B46B0(s32);
extern u8 options_list_rows_003B5F78[];
extern u8 options_message_buffer[];
extern s32 options_selected_row_003B5F78;
extern s32 options_screen_state;
extern void func_003A5748();
extern s32 text_get_003B6280();
extern s32 libc_sprintf_003B6280();
extern s32 func_003B9AB8();
extern void *list_widget_construct();
extern s32 func_003E8780();
extern void *func_003B5388();
extern s32 func_003B5580(void);
extern s32 func_003E73B0_003B6280(void *p);
typedef struct { s32 a, b, c, d; } E_37B870_003B6280;
extern E_37B870_003B6280 options_list_rows_003B6280[];
extern s32 options_selected_row_003B6280;
extern s32 options_preview_row;
extern s32 options_preview_delay;
extern s32 *func_003B9F88(s32);
extern s32 func_003BA010(s32 *);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E7DD0(s32 arg0, s32 arg1);
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } S_3B07B8_003B6280;
extern s32 D_001D89C0_003B6280;
extern s32 D_001D89C4_003B6280;
extern s32 D_001D89C8_003B6280;
extern s32 D_001D89CC_003B6280;
extern f32 options_label_column_x;
extern f32 options_value_column_x;
extern f32 D_001D89E0_003B6280;
extern char options_value_format[];
extern void *func_003B5400(s32);
extern s32 *func_003B9F88(s32);
extern s32 func_003BA020();
extern void func_003BAF68(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void func_003BAF88(void *, f32, f32, f32, f32);
extern void func_003BA898(void *, s32, f32, f32, f32);
extern void func_003BA710();
extern s32 func_003BA1E8_003B6128(void *, s32, s32);
extern s32 text_get_003B6280();
extern s32 libc_sprintf_short_003B6280();
extern s32 game_settings_b_003B6280[];
extern void func_003877A0();
extern u8 game_settings_003B6280[];
extern s32 game_settings_b_003B6280[];

typedef struct { u8 p0[0x18]; u8 *f18; } O_3B0DA0_003B6280;
typedef struct { u8 p0[0x2C]; s32 f2C; } Z_3B0DA0_003B6280;
extern O_3B0DA0_003B6280 memory_regions_003B6280;
extern u8 current_language_003B6280[];
extern Z_3B0DA0_003B6280 text_table_header_003B6280;
extern s32 *text_table_003B6280;
extern void wad_decompress_003B6280();
extern s32 text_get_003B6280();
extern s32 gui_element_set_text_by_id_003B6280_003B6280();
extern void title_fit_by_text_id_003B6280();
extern s32 gui_element_set_size_by_id_003B6280_003B6280(s32, f32, f32);
extern s32 gui_model_set_frame_by_id_003B6280_003B6280(s32, f32);
/* Loads the text for the current language: unpacks its text bank, turns the entry offsets into
   pointers and updates the screen's title, footer texts and frame to match. */
void options_reload_language(void)
{
  u8 *banks;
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
  banks = memory_regions_003B6280.f18 + 0x400000;
  switch (current_language_003B6280[0])
  {
    case 0:

    case 1:
      source = ((s32) banks) + (*((s32 *) (banks + 0)));
      break;

    case 2:
      source = ((s32) banks) + (*((s32 *) (banks + 8)));
      break;

    case 3:
      source = ((s32) banks) + (*((s32 *) (banks + 0x10)));
      break;

    case 4:
      source = ((s32) banks) + (*((s32 *) (banks + 0x18)));
      break;

    case 5:
      source = ((s32) banks) + (*((s32 *) (banks + 0x20)));
      break;

  }

  wad_decompress_003B6280(source, memory_regions_003B6280.f18);
  table = (s32 *) memory_regions_003B6280.f18;
  text_table_header_003B6280.f2C = ((u32) table[0]) >> 4;
  text_table_003B6280 = table;
  entry = table;
  new_var2 = 0;
  for (i = 0; i < text_table_header_003B6280.f2C; i++)
  {
    entry[new_var2] = entry[new_var2] + ((s32) table);
    entry += 4;
  }

  w = 1.2f;
  z = 0.0f;
  v[0] = w;
  v[1] = z;
  gui_element_set_text_by_id_003B6280_003B6280(0xD0005, text_get_003B6280(0x107));
  gui_element_set_text_by_id_003B6280_003B6280(0xD0006, text_get_003B6280(0xFF));
  gui_element_set_text_by_id_003B6280_003B6280(0xD0007, text_get_003B6280(0xCD5));
  title_fit_by_text_id_003B6280(0x107, v, &v[1]);
  gui_element_set_size_by_id_003B6280_003B6280(0xD0005, v[0], v[0]);
  gui_model_set_frame_by_id_003B6280_003B6280(0xD0002, v[1]);
  new_var3 = v[1];
  gui_model_set_frame_by_id_003B6280_003B6280(0xD0003, new_var3);
  gui_model_set_frame_by_id_003B6280_003B6280(0xD0000, v[1]);
  gui_model_set_frame_by_id_003B6280_003B6280(0xD0001, new_var = v[1]);
}
/* localdecomp:end func_003B6280 */
