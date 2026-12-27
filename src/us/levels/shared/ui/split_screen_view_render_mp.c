#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `split_screen_view_render_mp`: the resident table `hero_attach_mats` is
 * `mp_player_settings_us` on NTSC-U; level data moved.
 */
/* localdecomp:start func_L39_00576108 */
extern s32 split_screen_view_index_us;
extern void (*split_screen_view_setup_funcs_us[])(void);
extern void (*split_screen_view_after_funcs_us[])(void);
extern s32 D_L39_0024C094;
extern s32 tie_instances_by_view_mp_us[];
extern s32 tie_instances_end_by_view_mp_us[];
extern s32 D_L39_0024CB58[];
extern s32 D_L39_0024CB98[];
extern s32 D_L39_0024CB68[];
extern s32 D_L39_0024CB78_00576108[];
extern s32 D_L39_0024CB88[];
extern s32 tie_instances_mp_us;
extern s32 D_L39_0024CAE8_00576108;
extern s32 D_L39_0024CAF4;
extern s32 D_L39_0024CB1C;
extern s32 D_L39_0024CB10;
extern s32 D_L39_0024CB14;
extern s32 D_L39_0024CB18;

extern s32 mp_player_settings_us[];
extern f32 render_time_fraction_mp_us;
extern f32 split_screen_view_times_us[] __attribute__((section(".sdata")));
extern void mp_heroes_visibility_update_us(void);
extern void view_layout_apply(s32);
extern void render_frame_mp_us(s32);
extern void packet_wait_flags_us(s32);
extern void display_list_send(void);
extern void packet_buffer_swap_us(void);


/* Renders one split-screen view: runs the layout's setup callback, saves the view's packet buffer
   pointers, records how long it took, and restores view 0's pointers afterwards. is_first and
   is_last mark the first and last view of a frame. */
void split_screen_view_render_mp_us(s32 a, s32 b, s32 c, s32 d)
{
    f32 t;
    s32 i;
    s32 j;

    split_screen_view_index_us = a;
    mp_heroes_visibility_update_us();
    if (split_screen_view_setup_funcs_us[a] != 0) {
        split_screen_view_setup_funcs_us[a]();
    }
    view_layout_apply(b);
    if (c == 0) {
        D_L39_0024C094 = 1;
    }
    i = split_screen_view_index_us;
    tie_instances_mp_us = tie_instances_by_view_mp_us[i];
    D_L39_0024CAE8_00576108 = tie_instances_end_by_view_mp_us[i];
    D_L39_0024CAF4 = D_L39_0024CB58[i];
    D_L39_0024CB1C = D_L39_0024CB98[i];
    D_L39_0024CB10 = D_L39_0024CB68[i];
    D_L39_0024CB14 = D_L39_0024CB78_00576108[i];
    D_L39_0024CB18 = D_L39_0024CB88[i];
    t = (f32)*(volatile u32 *)0x10000800 / (mp_player_settings_us[0] != 0 ? 11520.0f : 9600.0f);
    render_frame_mp_us(a);
    split_screen_view_times_us[a] = render_time_fraction_mp_us - t;
    j = split_screen_view_index_us;
    D_L39_0024CB68[j] = D_L39_0024CB10;
    D_L39_0024CB78_00576108[j] = D_L39_0024CB14;
    D_L39_0024CB88[j] = D_L39_0024CB18;
    if (j != 0) {
        tie_instances_mp_us = tie_instances_by_view_mp_us[0];
        D_L39_0024CAE8_00576108 = tie_instances_end_by_view_mp_us[0];
        D_L39_0024CAF4 = D_L39_0024CB58[0];
        D_L39_0024CB1C = D_L39_0024CB98[0];
        D_L39_0024CB10 = D_L39_0024CB68[0];
        D_L39_0024CB14 = D_L39_0024CB78_00576108[0];
        D_L39_0024CB18 = D_L39_0024CB88[0];
    }
    if (d == 0) {
        packet_wait_flags_us(1);
        display_list_send();
        packet_buffer_swap_us();
    }
    if (split_screen_view_after_funcs_us[a] != 0) {
        split_screen_view_after_funcs_us[a]();
    }
}
/* localdecomp:end func_L39_00576108 */
