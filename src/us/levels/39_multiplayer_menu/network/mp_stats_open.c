#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006C2A28 */
typedef struct StatsScreen {
    u8 pad0[0x110];
    struct MpWidget *w[35];
    u8 pad19C[0x2AC - 0x19C];
    u8 unk_2AC;
    u8 pad2AD[0xB60 - 0x2AD];
    u8 unk_B60;
    u8 unk_B61;
    u8 padB62[0xB68 - 0xB62];
    s32 unk_B68;
    u8 padB6C[0xBA8 - 0xB6C];
    s32 unk_BA8;
    s32 unk_BAC;
    u8 unk_BB0;
    u8 padBB1[0xBB4 - 0xBB1];
    s32 unk_BB4;
    u8 padBB8[0xD48 - 0xBB8];
    s32 unk_D48;
} StatsScreen;
extern u8 D_L39_002498C8[];
extern s32 D_001DDFF8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DDFF8_sda, 8");
extern s32 D_001DDEDC_sda;
extern f32 D_001DDEE0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DDEE0_sda, 4");
extern f32 D_001DDEE4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DDEE4_sda, 4");
extern u8 D_001E1AD0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1AD0_sda, 8");
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get_us(s32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 mp_strlen_us(s32);
extern void text_to_utf8_n(u8 *, s32, s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, u8 *, u32, f32, f32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_enter(void *);
extern void mp_stats_fill_choices(void *, s32);
extern void mp_stats_fill_column(void *, s32, s32, u8 **);
extern void mp_stats_clear_column(void *, s32);
extern void mp_stats_set_layout(void *, s32, s32);
extern void mp_stats_select_row(void *, s32);
extern s32 mp_menu_select_item_us(void *, s32, s32);
extern void mp_stats_set_heading(void *);

/* Builds a multiplayer menu screen: sets its title and button texts with text_get, then configures
 * about 35 child widgets through their vtable (sizes, flags, text), and restores or resets the
 * saved selection. */
void mp_stats_open_us(StatsScreen *self)
{
    u8 buf[32];
    u8 *strs[1];
    s32 i;
    s32 a;

    mp_menu_slot_push(0x430000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(self, text_get_us(0xF68));
    mp_menu_set_footer_left(self, text_get_us(0x124));
    mp_sprintf_us(buf, D_L39_002498C8, text_get_us(0x1340));
    mp_menu_footer_centre_set(self, buf, 0x706EC8FF, 0.8f, 0.9f);
    mp_menu_set_footer_right(self, text_get_us(0xCD5));
    mp_menu_status_line_hide(self);
    mp_menu_enter(self);
    self->unk_2AC = 1;

    for (i = 0; i < 7; i++) {
        self->w[i]->vtable->set_flags(self->w[i], 0x40, 1);
        self->w[i]->vtable->set_size(self->w[i], 0.8f, 1.0f);
    }
    self->w[10]->vtable->set_flags(self->w[10], 0x40, 1);
    self->w[10]->vtable->set_size(self->w[10], 0.85f, 1.0f);
    self->w[8]->vtable->set_flags(self->w[8], 0x40, 1);
    self->w[8]->vtable->set_anchor(self->w[8], 3, 3);
    self->w[8]->vtable->set_size(self->w[8], 0.75f, 1.0f);
    self->w[8]->vtable->set_text(self->w[8], text_get_us(D_001DDFF8_sda[self->unk_BB0]));
    self->w[12]->vtable->set_flags(self->w[12], 0x40, 1);
    self->w[12]->vtable->set_anchor(self->w[12], 3, 3);
    self->w[12]->vtable->set_size(self->w[12], 0.75f, 1.0f);
    self->w[14]->vtable->set_flags(self->w[14], 0x40, 1);
    self->w[14]->vtable->set_anchor(self->w[14], 1, 3);
    self->w[14]->vtable->set_size(self->w[14], 0.8f, 1.0f);
    self->w[13]->vtable->set_flags(self->w[13], 0x40, 1);
    self->w[13]->vtable->set_anchor(self->w[13], 1, 3);
    self->w[13]->vtable->set_size(self->w[13], 0.8f, 1.0f);
    self->w[14]->vtable->set_colour(self->w[14], D_001DDEDC_sda);
    self->w[13]->vtable->set_colour(self->w[13], D_001DDEDC_sda);
    self->w[11]->vtable->set_anchor(self->w[11], 3, 3);
    self->w[11]->vtable->set_flags(self->w[11], 0x40, 1);

    for (i = 15; i < 35; i++) {
        self->w[i]->vtable->set_flags(self->w[i], 0x40, 1);
        self->w[i]->vtable->on_state_change(self->w[i], 1, 0);
        self->w[i]->vtable->set_font_mode(self->w[i], 1);
        if (i >= 25) {
            self->w[i]->vtable->set_anchor(self->w[i], 2, 3);
            self->w[i]->vtable->set_shrink_to_fit(self->w[i], 1, 0.1f, 0.0f);
        } else {
            self->w[i]->vtable->set_anchor(self->w[i], 1, 3);
            self->w[i]->vtable->set_shrink_to_fit(self->w[i], 1, 0.27f, 0.0f);
        }
    }

    strs[0] = (u8 *)text_get_us(0x1341);
    a = text_get_us(0x1341);
    text_to_utf8_n(D_001E1AD0_sda, a, mp_strlen_us(text_get_us(0x1341)));
    strs[0] = D_001E1AD0_sda;

    self->w[7]->vtable->clear_entries(self->w[7]);
    self->w[7]->vtable->set_always_active(self->w[7], 1);
    self->w[7]->vtable->set_flags(self->w[7], 0x40, 1);
    self->w[7]->vtable->set_row_pitch(self->w[7], D_001DDEE0_sda + D_001DDEE4_sda);
    self->w[7]->vtable->set_size(self->w[7], 0.53f, 0.9f);
    self->w[7]->vtable->set_text_scale(self->w[7], 0.7f);
    self->w[7]->vtable->set_font_mode(self->w[7], 1);

    mp_stats_fill_choices(self, 0);
    mp_stats_fill_column(self, 0, 1, strs);
    mp_stats_clear_column(self, 1);
    if (self->unk_B61) {
        mp_stats_set_layout(self, 1, self->unk_B60);
        mp_stats_select_row(self, self->unk_B68);
    } else {
        self->unk_D48 = 0;
        self->unk_BB4 = 0;
        mp_stats_set_layout(self, 0, 0);
        mp_menu_select_item_us(self, 0, 0);
        self->unk_BAC = 0x7FFFFFFF;
        self->unk_BA8 = 1;
        self->unk_B60 = 0;
        self->unk_BB0 = 0;
        self->unk_B68 = 0;
    }
    mp_stats_set_heading(self);
}
/* localdecomp:end func_L39_006C2A28 */
