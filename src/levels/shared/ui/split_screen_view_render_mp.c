#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00576E48 */
extern s32 split_screen_view_index;
extern void (*split_screen_view_setup_funcs[])(void);
extern void (*split_screen_view_after_funcs[])(void);
extern s32 D_L39_0024BF94;
extern s32 tie_bounds_views[];
extern s32 tie_instances_end_by_view_mp[];
extern s32 D_L39_0024CA58[];
extern s32 D_L39_0024CA98[];
extern s32 D_L39_0024CA68[];
extern s32 D_L39_0024CA78[];
extern s32 D_L39_0024CA88[];
extern s32 tie_bounds;
extern s32 tie_instances_end_mp;
extern s32 D_L39_0024C9F4;
extern s32 D_L39_0024CA1C;
extern s32 D_L39_0024CA10;
extern s32 D_L39_0024CA14;
extern s32 D_L39_0024CA18;

extern s32 mp_player_settings[];
extern f32 render_time_fraction_mp;
extern f32 split_screen_view_times[] __attribute__((section(".sdata")));
extern void mp_heroes_visibility_update(void);
extern void view_layout_apply(s32);
extern void render_frame_mp(s32);
extern void packet_wait_flags(s32);
extern void display_list_send(void);
extern void packet_buffer_swap(void);


/* Renders one split-screen view: runs the layout's setup callback, saves the view's packet
   buffer pointers, records how long it took, and restores view 0's pointers afterwards. is_first
   and is_last mark the first and last view of a frame. */
void split_screen_view_render_mp(s32 view, s32 viewport, s32 is_first, s32 is_last)
{
    f32 start_time;
    s32 i;
    s32 j;

    split_screen_view_index = view;
    mp_heroes_visibility_update();
    if (split_screen_view_setup_funcs[view] != 0) {
        split_screen_view_setup_funcs[view]();
    }
    view_layout_apply(viewport);
    if (is_first == 0) {
        D_L39_0024BF94 = 1;
    }
    i = split_screen_view_index;
    tie_bounds = tie_bounds_views[i];
    tie_instances_end_mp = tie_instances_end_by_view_mp[i];
    D_L39_0024C9F4 = D_L39_0024CA58[i];
    D_L39_0024CA1C = D_L39_0024CA98[i];
    D_L39_0024CA10 = D_L39_0024CA68[i];
    D_L39_0024CA14 = D_L39_0024CA78[i];
    D_L39_0024CA18 = D_L39_0024CA88[i];
    start_time = (f32)*(volatile u32 *)0x10000800 / (mp_player_settings[0] != 0 ? 11520.0f : 9600.0f);
    render_frame_mp(view);
    split_screen_view_times[view] = render_time_fraction_mp - start_time;
    j = split_screen_view_index;
    D_L39_0024CA68[j] = D_L39_0024CA10;
    D_L39_0024CA78[j] = D_L39_0024CA14;
    D_L39_0024CA88[j] = D_L39_0024CA18;
    if (j != 0) {
        tie_bounds = tie_bounds_views[0];
        tie_instances_end_mp = tie_instances_end_by_view_mp[0];
        D_L39_0024C9F4 = D_L39_0024CA58[0];
        D_L39_0024CA1C = D_L39_0024CA98[0];
        D_L39_0024CA10 = D_L39_0024CA68[0];
        D_L39_0024CA14 = D_L39_0024CA78[0];
        D_L39_0024CA18 = D_L39_0024CA88[0];
    }
    if (is_last == 0) {
        packet_wait_flags(1);
        display_list_send();
        packet_buffer_swap();
    }
    if (split_screen_view_after_funcs[view] != 0) {
        split_screen_view_after_funcs[view]();
    }
}
/* localdecomp:end func_L39_00576E48 */
