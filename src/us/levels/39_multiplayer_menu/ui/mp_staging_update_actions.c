#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C0128 */
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct MpMatchSettings *D_001D5F30_sda_006C0128;
extern s32 mp_footer_centre_element_us __attribute__((section(".data")));

extern struct MpNetworkState mp_network_state_us __attribute__((section(".data")));

typedef struct StagingWidget9 StagingWidget9;
typedef struct {
    void (*fn[32])(StagingWidget9 *, ...);
} StagingWidgetMethods8;
struct StagingWidget9 {
    char pad[0x60];
    StagingWidgetMethods8 *vt;
};

extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 text_get_us(s32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, u32, s32);
s32 gui_element_set_colour(s32, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern s32 mp_staging_local_row_us(void *, s32);
extern s32 mp_staging_row_to_slot(void *, s32);


/* Updates a menu screen's widgets: shows a text with a remaining-count number and enables or
 * disables buttons depending on global state, picks the title string, and pulses a highlight colour
 * with colour_lerp. */
void mp_staging_update_actions_us(struct MpStagingScreen *obj) {
    u8 buf[64];
    s32 idx;
    s32 r;
    s32 flag;

    if (mp_match_settings_ptr_us != 0 && mp_match_settings_ptr_us->slot_states[0] >= 7) {
        s32 n;
        StagingWidget9 *o;
        o = obj->item_124;
        o->vt->fn[7](o, 0, 0);
        o = obj->item_11C;
        o->vt->fn[7](o, 2, 0);
        o = obj->item_11C;
        o->vt->fn[19](o, 0x40, 0);
        n = (mp_match_settings_ptr_us->start_time - mp_network_state_us.time) / 1000 + 1;
        mp_sprintf_us(buf, (u8 *)text_get_us(0x1876), n);
        o = obj->item_120;
        o->vt->fn[7](o, 1, 0);
        o = obj->item_120;
        o->vt->fn[16](o, 1);
        o = obj->item_120;
        o->vt->fn[19](o, 0x40, 1);
        o = obj->item_120;
        o->vt->fn[9](o, buf);
    } else if (mp_network_state_us.host != 0) {
        StagingWidget9 *o;
        if (obj->unk_2A8 != 0) {
            o = obj->item_120;
            o->vt->fn[8](o, 3, 0);
            o = obj->item_120;
            o->vt->fn[19](o, 0x40, 1);
        } else {
            o = obj->item_120;
            o->vt->fn[8](o, 2, 0);
            o = obj->item_120;
            o->vt->fn[19](o, 0x40, 0);
        }
        o = obj->item_124;
        o->vt->fn[7](o, 0, 0);
    } else {
        StagingWidget9 *o;
        o = obj->item_124;
        o->vt->fn[7](o, 3, 0);
        o = obj->item_124;
        o->vt->fn[19](o, 0x40, 1);
        o = obj->item_120;
        o->vt->fn[7](o, 0, 0);
    }

    if (mp_network_state_us.player_count < obj->unk_2F8) {
        StagingWidget9 *o;
        o = obj->item_11C;
        o->vt->fn[8](o, 3, 0);
        o = obj->item_11C;
        o->vt->fn[19](o, 0x40, 1);
    } else {
        StagingWidget9 *o;
        o = obj->item_11C;
        o->vt->fn[8](o, 2, 0);
        o = obj->item_11C;
        o->vt->fn[19](o, 0x40, 0);
    }

    idx = obj->unk_290 - 0xF;
    if ((u32)idx < 0x28) {
        struct MpMatchSettings *g;
        if (mp_network_state_us.host != 0 && (g = D_001D5F30_sda_006C0128) != 0 && g->clients[idx] == -1) {
            mp_menu_set_footer_left(obj, text_get_us(BY_VERSION(0x1669, 0x1669, 0x1FEC)));
        } else {
            mp_menu_set_footer_left(obj, text_get_us(BY_VERSION(0x1254, 0x1254, 0x1FE4)));
        }
    } else {
        mp_menu_set_footer_left(obj, text_get_us(MP_FOOTER_TEXT));
    }

    flag = 0;
    r = mp_staging_local_row_us(obj, 0);
    if (r >= 0) {
        struct MpMatchSettings *g;
        s32 t;
        r = mp_staging_row_to_slot(obj, r);
        g = (struct MpMatchSettings *)mp_match_settings_ptr_us;
        t = 0;
        if (g != 0 && r >= 0) {
            t = g->slot_states[r] == 6;
        }
        flag = t;
    }

    mp_menu_footer_centre_set(obj, flag ? text_get_us(BY_VERSION(0x16D9, 0x16D9, 0x1FEE)) : text_get_us(BY_VERSION(0x1102, 0x1102, 0x1FED)), 0x706EC8FF, 1.0f, 1.0f);

    if (obj->unk_2BC > 0xF0 && !flag) {
        f32 t = (f32)((obj->unk_2BC - 0xF0) % 45) / 45.0f;
        f32 f = fast_sin_us(t * 6.2831855f - 3.1415927f);
        s32 c = colour_lerp_us(f * 0.5f + 0.5f, 0x706EC8FF, -1);
        gui_element_set_colour(mp_footer_centre_element_us, c);
    } else if (obj->unk_2BC == 0) {
        gui_element_set_colour(mp_footer_centre_element_us, 0x706EC8FF);
    }
}
/* localdecomp:end func_L39_006C0128 */
