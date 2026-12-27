#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L02_004C2D20 */
extern struct Hero hero;
extern s32 game_mode_current;
extern u8 hero_keyframe_from[];
extern u8 hero_keyframe_to[];
extern void quick_select_ring_init();
extern void quick_select_ring_update();
extern void quick_select_ring_draw();
extern void hero_joint_springs_reset(void);
extern void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern s32 hud_run_slot_callback(s32);
extern void moby_remove(s32);
extern void hero_sounds_stop(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(struct Moby *, s32, s32, void *);
extern s32 hero_change_state_florana(s32, s32);
/* Returns the hero to Ratchet's own body: restores the quick-select ring, frees the other body's
   extra moby, puts Ratchet at the hero position with his animation frames reloaded and resets
   his state. */
void hero_body_restore(void) {
    struct Hero *ratchet_data;
    struct Moby *ratchet;
    hero_joint_springs_reset();
    ratchet_data = &hero;
    ratchet_data->body_kind = 0;
    front_hud_widget_set(35, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
    hud_run_slot_callback(3);
    if (ratchet_data->body_set != 0) {
        ratchet_data->body_set->mode_flags &= ~6;
    }
    ratchet_data->body_set = 0;
    if (ratchet_data->guise_moby != 0) {
        moby_remove(ratchet_data->guise_moby);
        ratchet_data->guise_moby = 0;
    }
    hero_sounds_stop();
    ratchet_data->body_moby = ratchet_data->own_moby;
    ratchet_data->body_moby->position = ratchet_data->pos;
    ratchet_data->body_moby->ray_coll = 0;
    ratchet_data->anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    ratchet = ratchet_data->body_moby;
    if (ratchet->prev_seq != 0xFF) {
        ratchet_data->body_moby->prev_keyframe = moby_anim_frame(ratchet, ratchet->prev_seq, ratchet->prev_key, hero_keyframe_from);
    }
    ratchet = ratchet_data->body_moby;
    ratchet_data->body_moby->cur_keyframe = moby_anim_frame(ratchet, ratchet->cur_seq, ratchet->cur_key, hero_keyframe_to);
    if (ratchet_data->state != 101 || (game_mode_current != 2 && game_mode_current != 6)) {
        hero_change_state_florana(0, 1);
    }
}
/* localdecomp:end func_L02_004C2D20 */
