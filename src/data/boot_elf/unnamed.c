#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 boot_elf_core_data_start[] = {
#include "data_inc/boot_elf_core_data_start.inc"
};

u32 libgcc_terminate_callback[] = {
#include "data_inc/D_0013F2B4.inc"
};

u32 libgcc_eh_context_getter[] = {
#include "data_inc/D_0013F2B8.inc"
};

u32 cd_callback_thread[] = {
#include "data_inc/D_0013F914.inc"
};

u32 cdvd_callback_semaphore[] = {
#include "data_inc/D_0013F920.inc"
};

u32 cd_ncmd_semaphore[] = {
#include "data_inc/D_0013F928.inc"
};

u32 cd_rcmd_semaphore[] = {
#include "data_inc/D_0013F930.inc"
};

u32 cdvd_busy[] = {
#include "data_inc/D_0013F934.inc"
};

u32 cd_completed_command[] = {
#include "data_inc/D_0013F960.inc"
};

u32 cd_callback_command[] = {
#include "data_inc/D_0013F964.inc"
};

u32 mpeg_luma_mc_kernels[] = {
#include "data_inc/D_001415E0.inc"
};

u32 mpeg_chroma_mc_kernels[] = {
#include "data_inc/D_00141600.inc"
};

u32 mpeg_default_intra_matrix_boot[] = {
#include "data_inc/D_00141640.inc"
};

u32 mpeg_default_non_intra_matrix_boot[] = {
#include "data_inc/D_00141680.inc"
};

u32 mpeg_display_field_counts[] = {
#include "data_inc/D_001416C0.inc"
};

u32 ipu_init_quant_matrices[] = {
#include "data_inc/D_001417B0.inc"
};

u32 D_00142448[] = {
#include "data_inc/D_00142448.inc"
};

u32 player_bolts[] = {
#include "data_inc/D_00142660.inc"
};

u32 hero_max_health[] = {
#include "data_inc/D_00142668.inc"
};

u32 hero_has_nanopak[] = {
#include "data_inc/D_00142CC0.inc"
};

u32 map_saved_icon_positions[] = {
#include "data_inc/D_143230.inc"
};

u8 option_widescreen[] = {
#include "data_inc/D_001439FD.inc"
};

u32 objective_log_open_category1[] = {
#include "data_inc/D_143B30_0039F3B8.inc"
};

u32 objective_log_open_other[] = {
#include "data_inc/D_143BF0_0039F3B8.inc"
};

u32 boot_elf_core_rdata_start[] = {
#include "data_inc/boot_elf_core_rdata_start.inc"
};

u32 divdi3_clz_tab[] = {
#include "data_inc/D_00150DE8.inc"
};

u32 clz_tab_moddi3[] = {
#include "data_inc/D_00150EE8.inc"
};

u32 udivdi3_clz_tab[] = {
#include "data_inc/D_00150FE8.inc"
};

u32 clz_tab_umoddi3[] = {
#include "data_inc/D_001510E8.inc"
};

u32 mpeg_frame_motion_type_message[] = {
#include "data_inc/D_00151C90.inc"
};

u32 mpeg_field_motion_type_message[] = {
#include "data_inc/D_00151CB0.inc"
};

u32 mpeg_backward_motion_type_message[] = {
#include "data_inc/D_00151CD0.inc"
};

u32 mpeg_vertical_size_message[] = {
#include "data_inc/D_00151E48.inc"
};

u8 quick_select_camera_orbit_on[] = {
#include "data_inc/D_001D5474.inc"
};

u32 D_001D55C8_0038FD40[] = {
#include "data_inc/D_001D55C8_0038FD40.inc"
};

u32 boot_elf_core_lit_start[] = {
#include "data_inc/boot_elf_core_lit_start.inc"
};

u32 snd_single_command_callback[] = {
#include "data_inc/D_001D4E04.inc"
};

u32 disc_read_spindle_mode[] = {
#include "data_inc/D_001D52E0.inc"
};

u32 save_card_dir_name[] = {
#include "data_inc/D_001D5378.inc"
};

u32 save_card_dir_pattern[] = {
#include "data_inc/D_001D5390.inc"
};

u8 save_card_icon_sys_path[] = {
#include "data_inc/D_001D53A8.inc"
};

u8 save_card_icon_sys_name[] = {
#include "data_inc/D_001D53BD.inc"
};

u8 save_card_icon_path[] = {
#include "data_inc/D_001D53C8.inc"
};

u8 save_card_icon_name[] = {
#include "data_inc/D_001D53DD.inc"
};

u8 save_card_padding_path[] = {
#include "data_inc/D_001D53E8.inc"
};

u8 save_card_padding_name[] = {
#include "data_inc/D_001D53FD.inc"
};

u8 save_card_net_path[] = {
#include "data_inc/D_001D5418.inc"
};

u8 save_card_net_name[] = {
#include "data_inc/D_001D542D.inc"
};

u32 save_card_slot_path_format[] = {
#include "data_inc/D_001D5438.inc"
};

u8 cheat_option_values[] = {
#include "data_inc/D_001D5468.inc"
};

u8 mirror_mode_active[] = {
#include "data_inc/D_001D5477.inc"
};

u16 ship_config[] = {
#include "data_inc/D_001D54D0.inc"
};

u32 item_owned_flags[] = {
#include "data_inc/D_1D5530.inc"
};

u32 vidcomic_issue_2_available[] = {
#include "data_inc/D_001D5550_s_0039F960.inc"
};

u8 level_1_visited[] = {
#include "data_inc/D_001D5571.inc"
};

u32 font_headers[] = {
#include "data_inc/D_001D55D0_0038E2B0.inc"
};

u32 font_glyph_tables[] = {
#include "data_inc/D_001D55D8_0038E530.inc"
};

u32 font_kerning_tables[] = {
#include "data_inc/D_001D55E0_0038E530.inc"
};

u32 font_current_index[] = {
#include "data_inc/D_001D55E8.inc"
};

u32 bloom_result_buffer[] = {
#include "data_inc/D_001D5608.inc"
};

u32 D_001D560C[] = {
#include "data_inc/D_001D560C.inc"
};

u32 bloom_frame_buffer[] = {
#include "data_inc/D_001D5610.inc"
};

u32 bloom_bright_buffer[] = {
#include "data_inc/D_001D5614.inc"
};

u32 bloom_blur_buffer[] = {
#include "data_inc/D_001D561C.inc"
};

u32 bloom_temp_buffer[] = {
#include "data_inc/D_001D5620.inc"
};

u32 D_001D5624[] = {
#include "data_inc/D_001D5624.inc"
};

u32 boot_elf_lit_start[] = {
#include "data_inc/boot_elf_lit_start.inc"
};

u32 D_001D59B0_00388610[] = {
#include "data_inc/D_001D59B0_00388610.inc"
};

u32 D_001D59B4_00388610[] = {
#include "data_inc/D_001D59B4_00388610.inc"
};

u32 D_001D59BC_00388610[] = {
#include "data_inc/D_001D59BC_00388610.inc"
};

u32 D_001D88F8_003B47F0[] = {
#include "data_inc/D_001D88F8_003B47F0.inc"
};

u32 D_001D9030_003C1510[] = {
#include "data_inc/D_001D9030_003C1510.inc"
};

u32 D_001D5B78[] = {
#include "data_inc/D_001D5B78.inc"
};

u32 movie_done_callback[] = {
#include "data_inc/D_001D5BD4.inc"
};

u32 D_001D5EE8[] = {
#include "data_inc/D_001D5EE8.inc"
};

u32 D_001D7FC0[] = {
#include "data_inc/D_001D7FC0.inc"
};

u32 D_001D81AC_003ABC48[] = {
#include "data_inc/D_001D81AC_003ABC48.inc"
};

u32 D_001D81B0_003ABC48[] = {
#include "data_inc/D_001D81B0_003ABC48.inc"
};

u32 D_001D8918_003B4678[] = {
#include "data_inc/D_001D8918_003B4678.inc"
};

u32 gui_frame_x[] = {
#include "data_inc/gui_frame_x.inc"
};

u32 gui_frame_y[] = {
#include "data_inc/gui_frame_y.inc"
};

u32 gui_frame_width[] = {
#include "data_inc/gui_frame_width.inc"
};

u32 gui_frame_height[] = {
#include "data_inc/gui_frame_height.inc"
};

u32 gui_frame_border_width[] = {
#include "data_inc/gui_frame_border_width.inc"
};

u32 gui_frame_border_height[] = {
#include "data_inc/gui_frame_border_height.inc"
};

u32 D_001D8E00[] = {
#include "data_inc/D_001D8E00.inc"
};

u32 D_001D8E04[] = {
#include "data_inc/D_001D8E04.inc"
};

u32 D_001D8E20[] = {
#include "data_inc/D_001D8E20.inc"
};

u32 D_001D8EF0[] = {
#include "data_inc/D_001D8EF0.inc"
};

u32 D_001D8F10[] = {
#include "data_inc/D_001D8F10.inc"
};

u32 D_001D8F50[] = {
#include "data_inc/D_001D8F50.inc"
};

u32 D_001D8F70[] = {
#include "data_inc/D_001D8F70.inc"
};

u32 D_U_0031CD50[] = {
#include "data_inc/D_U_0031CD50.inc"
};

u32 boot_elf_data_start[] = {
#include "data_inc/boot_elf_data_start.inc"
};

u32 D_00332230_00393A70[] = {
#include "data_inc/D_00332230_00393A70.inc"
};

u32 D_00332290_00393A70[] = {
#include "data_inc/D_00332290_00393A70.inc"
};

u32 D_00337480[] = {
#include "data_inc/D_00337480.inc"
};

u32 D_0037FA58_003B7748[] = {
#include "data_inc/D_0037FA58_003B7748.inc"
};

u32 D_U_0037F810[] = {
#include "data_inc/D_U_0037F810.inc"
};

u32 D_U_0037F910[] = {
#include "data_inc/D_U_0037F910.inc"
};

u32 boot_elf_lvl_vtbl_start[] = {
#include "data_inc/boot_elf_lvl_vtbl_start.inc"
};

u32 boot_elf_lvl_camvtbl_start[] = {
#include "data_inc/boot_elf_lvl_camvtbl_start.inc"
};

u32 boot_elf_lvl_sndvtbl_start[] = {
#include "data_inc/boot_elf_lvl_sndvtbl_start.inc"
};
