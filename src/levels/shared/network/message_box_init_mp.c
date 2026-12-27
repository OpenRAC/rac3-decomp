#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/message_box_init_mp.h"
#include "structs/shared_network_records.h"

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
void message_box_init_mp(struct MessageBoxRecord *box, void *pool) {
    char *top;
    char *bracket;

    box->unk_88 = 0;
    box->half_height = 0;
    box->half_width = 0;
    box->unk_1A8 = 0;
    box->unk_1AC = 0;
    box->text_width = 0x28;
    box->line_count = 1;
    box->unk_190 = 1;
    mp_memset(box->unk_1B8, 0, 0x78);
    if (pool != 0) {
        struct MessageBoxBgColor *position;
        struct MessageBoxBgColor *bg_color;
        struct MessageBoxSize *size;
        struct MessageBoxSize *text_color;

        position = placement_new(0x10, pool_l39_alloc(pool));
        position->unk_00 = 255.0f;
        position->unk_04 = 108.0f;
        position->unk_08 = 0;
        position->unk_0C = 0;
        box->position = position;
        bg_color = placement_new(0x10, pool_l39_alloc(pool));
        bg_color->unk_00 = 0.0f;
        bg_color->unk_04 = 0.0f;
        *(s32 *)bg_color = 0x600E5092;
        bg_color->unk_08 = 0;
        bg_color->unk_0C = 0;
        box->bg_color = bg_color;
        size = placement_new(0x10, pool_l39_alloc(pool));
        box->size = size;
        size->unk_04 = 0;
        size->unk_08 = 0;
        size->unk_0C = 0;
        size->unk_00 = 0;
        text_color = placement_new(0x10, pool_l39_alloc(pool));
        box->text_color = text_color;
        text_color->unk_04 = 0;
        text_color->unk_08 = 0;
        text_color->unk_0C = 0;
        text_color->unk_00 = 0;
    }
    bracket = box->bracket;
    top = &box->bracket[60];
    widget3d_init(bracket, mp_message_box_bracket_name, pool);
    widget3d_set_model(bracket, mp_hud_gui + 0x7090, 0xC);
    widget3d_set_anim_time(bracket, 0.02f);
    widget_set_visible(bracket, 1);
    *widget_get_color_mp(bracket) = 0x332299DE;
    widget3d_init(top, mp_message_box_top_name, pool);
    widget3d_set_model(top, mp_hud_gui + 0x7090, 0xD);
    widget_set_visible(top, 1);
    *widget_get_color_mp(top) = 0x332299DE;
    *(s32 *)box->text_color = 0x8066CCFF;
    box->show_frames = 0;
    *(s32 *)box->size = 0;
}
/* localdecomp:end func_L39_006023D8 */
