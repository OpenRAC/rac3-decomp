#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/message_box_init_mp.h"

/* localdecomp:start func_L39_006023D8 */
extern void mp_memset(void *, s32, s32);
extern s32 pool_l39_alloc(void *);
extern void *placement_new(s32, s32);
extern void widget3d_init();
extern void widget3d_set_model(void *, s32, s32);
extern void widget3d_set_anim_time(void *, f32);
extern void widget_set_visible(void *, s32);
extern s32 *widget_get_color_mp(void *);
extern u8 mp_message_box_bracket_name[];
extern u8 mp_message_box_top_name[];
extern s32 mp_hud_gui;

/* Initializes a message box: allocates its position, size and color blocks from the pool, sets
   up its two corner models and clears its text. */
void message_box_init_mp(char *box, void *pool) {
    char *top;
    char *bracket;

    box[0x88] = 0;
    *(s32 *)(box + 0x18C) = 0;
    *(s32 *)(box + 0x188) = 0;
    *(s32 *)(box + 0x1A8) = 0;
    *(s32 *)(box + 0x1AC) = 0;
    *(s32 *)(box + 0x1B4) = 0x28;
    *(s32 *)(box + 0x1A4) = 1;
    *(s32 *)(box + 0x190) = 1;
    mp_memset(box + 0x1B8, 0, 0x78);
    if (pool != 0) {
        f32 *position;
        f32 *bg_color;
        s32 *size;
        s32 *text_color;

        position = placement_new(0x10, pool_l39_alloc(pool));
        position[0] = 255.0f;
        position[1] = 108.0f;
        ((s32 *)position)[2] = 0;
        ((s32 *)position)[3] = 0;
        *(f32 **)(box + 0) = position;
        bg_color = placement_new(0x10, pool_l39_alloc(pool));
        bg_color[0] = 0.0f;
        bg_color[1] = 0.0f;
        *(s32 *)bg_color = 0x600E5092;
        ((s32 *)bg_color)[2] = 0;
        ((s32 *)bg_color)[3] = 0;
        *(f32 **)(box + 8) = bg_color;
        size = placement_new(0x10, pool_l39_alloc(pool));
        *(s32 **)(box + 4) = size;
        size[1] = 0;
        size[2] = 0;
        size[3] = 0;
        size[0] = 0;
        text_color = placement_new(0x10, pool_l39_alloc(pool));
        *(s32 **)(box + 12) = text_color;
        text_color[1] = 0;
        text_color[2] = 0;
        text_color[3] = 0;
        text_color[0] = 0;
    }
    bracket = box + 0x10;
    top = box + 0x4C;
    widget3d_init(bracket, mp_message_box_bracket_name, pool);
    widget3d_set_model(bracket, mp_hud_gui + 0x7090, 0xC);
    widget3d_set_anim_time(bracket, 0.02f);
    widget_set_visible(bracket, 1);
    *widget_get_color_mp(bracket) = 0x332299DE;
    widget3d_init(top, mp_message_box_top_name, pool);
    widget3d_set_model(top, mp_hud_gui + 0x7090, 0xD);
    widget_set_visible(top, 1);
    *widget_get_color_mp(top) = 0x332299DE;
    **(s32 **)(box + 12) = 0x8066CCFF;
    *(s32 *)(box + 0x198) = 0;
    **(s32 **)(box + 4) = 0;
}
/* localdecomp:end func_L39_006023D8 */
