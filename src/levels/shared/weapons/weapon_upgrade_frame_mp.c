#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/weapons/weapon_upgrade_frame_mp.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005FF958 */
extern s32 mp_current_mode;
extern s32 card_dialog_flags_mp;
extern u8 *mp_moby_list_head;
extern u8 D_L39_0024BF6C[];
extern u8 D_L39_0024CB4D;
extern s32 particle_last_index;
extern u8 *particle_array;
extern void gfx_set_fill_color(s32, s32, s32);
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern s32 func_L02_004E49E8_005FF958(void);
extern void draw_requests_clear_mp(void);
extern void sound_update_mp(void);
extern u8 *func_L39_005ACB68(void *);
extern void moby_update_bounds(void *);
extern void moby_anim_advance(void *);
extern void camera_update_all_mp(void);
extern void map_screen_post_draw(void);
extern void particle_flame_update(void *);
extern void mp_frame_counters_update(void);

/* from `weapon_upgrade_frame` (src/levels/shared/L01_004C6618.c), the single-player levels' copy */
void weapon_upgrade_frame_mp(void) {
    struct Moby *p;
    s32 i;
    gfx_set_fill_color(0, 0, 0);
    if (mp_current_mode == 0 && (card_dialog_flags_mp & 1)) {
        if (game_mode_push_mp(4, 1, 1, 0, 0) == 0) return;
    }
    if (func_L02_004E49E8_005FF958() != 0) return;
    draw_requests_clear_mp();
    sound_update_mp();
    p = mp_moby_list_head = func_L39_005ACB68(D_L39_0024BF6C);
    while (p != 0) {
        if ((s8)p->state >= 0) {
            if (p->oclass == 0xDC1) {
                ((*(void (**)(void *))&p->update))(p);
                if (!(p->mode_flags & 4)) moby_update_bounds(p);
            } else if (p->oclass == 0xCB2 || p->oclass == 0xB02 ||
                       p->oclass == 0x259 || p->oclass == 0xA5C ||
                       p->oclass == 0x1192) {
                moby_anim_advance(p);
                moby_update_bounds(p);
            }
        }
        p = p->next;
    }
    if (D_L39_0024CB4D) camera_update_all_mp();
    map_screen_post_draw();
    for (i = 0; i <= particle_last_index; i++) {
        u8 *e = particle_array + (i << 6);
        if ((*(long *)e & 0x80FF) == 0xFF) particle_flame_update(e);
    }
    mp_frame_counters_update();
}
/* localdecomp:end func_L39_005FF958 */
